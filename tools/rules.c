/* rules: the decomp-code-rules checker for this tree.
 *
 * Reports, per C function, the [match] rules its source breaks. Every C
 * definition the matching build compiles has matching bytes (the retail
 * checksum, and tools/production_report.py per function, prove it). One that
 * also breaks no [match] rule is "matched under the rules", the headline
 * number. One that breaks one is MATCH-PENDING: its source stays, it is open
 * work, and it is not counted.
 * AGENTS.md ("Code rules") defines the rules and the profile this implements.
 *
 *   cc -O2 -std=c99 -o build/rules tools/rules.c
 *   build/rules [options] PATH...        PATH: a .c file or a directory
 *
 *   --headers DIR       headers for the type and global passes (repeatable)
 *   --asm-macros FILE   header whose #defines emit instructions (ps2asm.h)
 *   --helpers FILE      macros the evidence shows the original had (R18)
 *   --helper-prefix P   prefix for the names of the --helpers that follow
 *   --pad-evidence FILE "<type>\t<member>" padding the original named (R17)
 *   --exclude PREFIX    skip paths that start with PREFIX (repeatable)
 *   --pending FILE      write "<unit>\t<function>\t<rules>" for MATCH-PENDING
 *   --findings          print one line per [match] finding
 *   --advisory          also print advisory findings (R7, R25, R37)
 *   --self-test         run the built-in fixtures and exit
 *
 * The rows are the "Making [match] mechanical" table of decomp-code-rules,
 * narrowed so genuine original code passes: hardware volatile casts, original
 * VU0 helpers, empty loop bodies, "case X: ;". The checker reads source only;
 * it never decides whether bytes match. Exit status is 0 unless it fails to
 * run, so it reports rather than blocks. */

#include <ctype.h>
#include <dirent.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* ------------------------------------------------------------------ util */

static void *xmalloc(size_t n)
{
    void *p = malloc(n ? n : 1);
    if (p == NULL) {
        fprintf(stderr, "rules: out of memory\n");
        exit(2);
    }
    return p;
}

static void *xrealloc(void *p, size_t n)
{
    p = realloc(p, n ? n : 1);
    if (p == NULL) {
        fprintf(stderr, "rules: out of memory\n");
        exit(2);
    }
    return p;
}

static char *xstrndup(const char *s, size_t n)
{
    char *d = xmalloc(n + 1);
    memcpy(d, s, n);
    d[n] = '\0';
    return d;
}

static char *xstrdup(const char *s)
{
    return xstrndup(s, strlen(s));
}

/* Growable string list. */
typedef struct {
    char **v;
    int n, cap;
} strlist_t;

static void sl_add(strlist_t *l, const char *s)
{
    if (l->n == l->cap) {
        l->cap = l->cap ? l->cap * 2 : 16;
        l->v = xrealloc(l->v, l->cap * sizeof(char *));
    }
    l->v[l->n++] = xstrdup(s);
}

/* Open-addressing string map to an int, for name sets and name -> id. */
typedef struct {
    char **keys;
    int *vals;
    int cap, n;
} map_t;

static unsigned hash_str(const char *s)
{
    unsigned h = 2166136261u;
    while (*s) {
        h = (h ^ (unsigned char)*s++) * 16777619u;
    }
    return h;
}

static void map_put(map_t *m, const char *k, int v);

static void map_grow(map_t *m)
{
    map_t old = *m;
    int i;

    m->cap = old.cap ? old.cap * 2 : 256;
    m->n = 0;
    m->keys = xmalloc(m->cap * sizeof(char *));
    m->vals = xmalloc(m->cap * sizeof(int));
    memset(m->keys, 0, m->cap * sizeof(char *));
    for (i = 0; i < old.cap; i++) {
        if (old.keys[i] != NULL) {
            map_put(m, old.keys[i], old.vals[i]);
            free(old.keys[i]);
        }
    }
    free(old.keys);
    free(old.vals);
}

static int *map_slot(map_t *m, const char *k, int create)
{
    unsigned i;

    if (m->cap == 0) {
        if (!create) {
            return NULL;
        }
        map_grow(m);
    }
    if (create && (m->n + 1) * 2 > m->cap) {
        map_grow(m);
    }
    i = hash_str(k) & (m->cap - 1);
    while (m->keys[i] != NULL) {
        if (strcmp(m->keys[i], k) == 0) {
            return &m->vals[i];
        }
        i = (i + 1) & (m->cap - 1);
    }
    if (!create) {
        return NULL;
    }
    m->keys[i] = xstrdup(k);
    m->vals[i] = 0;
    m->n++;
    return &m->vals[i];
}

static void map_put(map_t *m, const char *k, int v)
{
    *map_slot(m, k, 1) = v;
}

static int map_has(map_t *m, const char *k)
{
    return map_slot(m, k, 0) != NULL;
}

static char *read_file(const char *path, long *len)
{
    FILE *f = fopen(path, "rb");
    char *buf;
    long n;

    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = xmalloc(n + 1);
    if (fread(buf, 1, n, f) != (size_t)n) {
        fclose(f);
        free(buf);
        return NULL;
    }
    buf[n] = '\0';
    fclose(f);
    *len = n;
    return buf;
}

/* ------------------------------------------------------------- findings */

enum { R1, R2, R4, R17, R18, NRULES };
static const char *rule_name[NRULES] = { "R1", "R2", "R4", "R17", "R18" };

typedef struct {
    const char *unit;
    char *name;
    int line;
    unsigned rules;     /* bit per [match] rule broken */
    int placeholder;    /* advisory R7 */
} func_t;

static func_t *g_funcs;
static int g_nfuncs, g_capfuncs;
static int g_print_findings, g_print_advisory;
static int g_asm_fallbacks, g_fix_bugs, g_type_pads, g_local_fn_externs;
static int g_self_test_findings;
static strlist_t g_self_test_log;

static void finding(const char *unit, int line, const char *func, int rule,
                    const char *fmt, ...)
{
    char msg[512];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    if (g_print_findings) {
        printf("%s:%d: %s: %s: %s\n", unit, line, func ? func : "-",
               rule_name[rule], msg);
    }
    if (g_self_test_log.cap >= 0) {
        char line_buf[600];
        snprintf(line_buf, sizeof line_buf, "%s %s %s", func ? func : "-",
                 rule_name[rule], msg);
        sl_add(&g_self_test_log, line_buf);
    }
    g_self_test_findings++;
}

static void advisory(const char *unit, int line, const char *func,
                     const char *rule, const char *fmt, ...)
{
    char msg[512];
    va_list ap;

    if (!g_print_advisory) {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    printf("%s:%d: %s: %s (advisory): %s\n", unit, line, func ? func : "-",
           rule, msg);
}

/* --------------------------------------------------------------- lexing */

typedef enum { T_IDENT, T_NUM, T_PUNCT } tokkind_t;

typedef struct {
    tokkind_t kind;
    int line;
    int len;
    const char *s;      /* points into the cleaned buffer */
} tok_t;

typedef struct {
    const char *path;
    char *clean;        /* comments, strings and inactive lines blanked */
    char **comments;    /* comment text per line (1-based), or NULL */
    int nlines;
    tok_t *toks;
    int ntoks;
} unit_t;

static int tok_is(const tok_t *t, const char *s)
{
    return (int)strlen(s) == t->len && memcmp(t->s, s, t->len) == 0;
}

static char *tok_str(const tok_t *t)
{
    return xstrndup(t->s, t->len);
}

/* Blank comments and literals (keeping newlines), collecting comment text. */
static void strip(unit_t *u, char *src)
{
    char *p = src;
    int line = 1;
    int nlines = 1;
    char *q;

    for (q = src; *q; q++) {
        if (*q == '\n') {
            nlines++;
        }
    }
    u->nlines = nlines;
    u->comments = xmalloc((nlines + 2) * sizeof(char *));
    memset(u->comments, 0, (nlines + 2) * sizeof(char *));

    while (*p) {
        if (p[0] == '/' && p[1] == '*') {
            char *start = p;
            int l0 = line;
            p += 2;
            while (*p && !(p[0] == '*' && p[1] == '/')) {
                if (*p == '\n') {
                    line++;
                }
                p++;
            }
            if (*p) {
                p += 2;
            }
            if (u->comments[l0] == NULL) {
                u->comments[l0] = xstrndup(start, p - start);
            }
            for (q = start; q < p; q++) {
                if (*q != '\n') {
                    *q = ' ';
                }
            }
        } else if (p[0] == '/' && p[1] == '/') {
            char *start = p;
            while (*p && *p != '\n') {
                p++;
            }
            if (u->comments[line] == NULL) {
                u->comments[line] = xstrndup(start, p - start);
            }
            for (q = start; q < p; q++) {
                *q = ' ';
            }
        } else if (*p == '"' || *p == '\'') {
            char quote = *p++;
            while (*p && *p != quote && *p != '\n') {
                if (*p == '\\' && p[1]) {
                    *p++ = ' ';
                }
                *p++ = ' ';
            }
            if (*p == quote) {
                p++;
            }
        } else {
            if (*p == '\n') {
                line++;
            }
            p++;
        }
    }
}

/* Evaluate a conditional for the matching build: NON_MATCHING, FIX_BUGS,
 * SKIP_ASM and NATIVE_FPU are undefined; "0" is false; anything else is
 * taken as true, the configured build's usual answer. */
static int cond_value(const char *dir, const char *expr)
{
    static const char *undef[] = { "NON_MATCHING", "FIX_BUGS", "SKIP_ASM",
                                   "NATIVE_FPU", NULL };
    int neg = 0;
    int i;

    while (*expr == ' ' || *expr == '\t') {
        expr++;
    }
    if (strcmp(dir, "ifndef") == 0) {
        neg = 1;
    }
    if (*expr == '!') {
        neg = !neg;
        expr++;
        while (*expr == ' ' || *expr == '\t') {
            expr++;
        }
    }
    for (i = 0; undef[i]; i++) {
        if (strstr(expr, undef[i]) != NULL) {
            return neg;
        }
    }
    if (expr[0] == '0' && !isalnum((unsigned char)expr[1])) {
        return neg;
    }
    return !neg;
}

/* Blank preprocessor lines and the lines of inactive conditional branches. */
static void preprocess(unit_t *u)
{
    enum { MAXDEPTH = 64 };
    int active[MAXDEPTH], taken[MAXDEPTH];
    int depth = 0;
    char *p = u->clean;

    active[0] = 1;
    taken[0] = 1;
    while (*p) {
        char *ls = p;
        char *le;
        char *s = p;
        int on = active[depth];

        while (*s == ' ' || *s == '\t') {
            s++;
        }
        /* a directive runs to the first newline not escaped */
        if (*s == '#') {
            char dir[16];
            int n = 0;
            char *d = s + 1;
            char *e;

            while (*d == ' ' || *d == '\t') {
                d++;
            }
            while (isalpha((unsigned char)*d) && n < 15) {
                dir[n++] = *d++;
            }
            dir[n] = '\0';
            le = d;
            while (*le && !(*le == '\n' && le[-1] != '\\')) {
                le++;
            }
            {
                char expr[256];
                size_t m = (size_t)(le - d) < sizeof expr - 1
                               ? (size_t)(le - d) : sizeof expr - 1;
                memcpy(expr, d, m);
                expr[m] = '\0';
                if (strcmp(dir, "if") == 0 || strcmp(dir, "ifdef") == 0 ||
                    strcmp(dir, "ifndef") == 0) {
                    int v = cond_value(dir, expr);
                    if (strstr(expr, "FIX_BUGS") && on) {
                        g_fix_bugs++;
                        advisory(u->path, 0, NULL, "R37",
                                 "FIX_BUGS block models no retail build");
                    }
                    if (depth < MAXDEPTH - 1) {
                        depth++;
                        active[depth] = active[depth - 1] && v;
                        taken[depth] = v;
                    }
                } else if (strcmp(dir, "elif") == 0) {
                    int v = cond_value("if", expr);
                    active[depth] = active[depth - 1] && !taken[depth] && v;
                    taken[depth] = taken[depth] || v;
                } else if (strcmp(dir, "else") == 0) {
                    active[depth] = active[depth - 1] && !taken[depth];
                    taken[depth] = 1;
                } else if (strcmp(dir, "endif") == 0) {
                    if (depth > 0) {
                        depth--;
                    }
                }
            }
            for (e = ls; e < le; e++) {
                if (*e != '\n') {
                    *e = ' ';
                }
            }
            p = *le ? le + 1 : le;
            continue;
        }
        le = p;
        while (*le && *le != '\n') {
            le++;
        }
        if (!on) {
            char *e;
            for (e = ls; e < le; e++) {
                *e = ' ';
            }
        }
        p = *le ? le + 1 : le;
    }
}

static void tokenize(unit_t *u)
{
    static const char *multi[] = { "->", "++", "--", "<<=", ">>=", "<<", ">>",
                                   "<=", ">=", "==", "!=", "&&", "||", "+=",
                                   "-=", "*=", "/=", "%=", "&=", "|=", "^=",
                                   "...", "##", NULL };
    const char *p = u->clean;
    int line = 1;
    int cap = 1024;

    u->toks = xmalloc(cap * sizeof(tok_t));
    u->ntoks = 0;
    while (*p) {
        tok_t t;
        int i;

        if (*p == '\n') {
            line++;
            p++;
            continue;
        }
        if (isspace((unsigned char)*p)) {
            p++;
            continue;
        }
        t.line = line;
        t.s = p;
        if (isalpha((unsigned char)*p) || *p == '_') {
            while (isalnum((unsigned char)*p) || *p == '_') {
                p++;
            }
            t.kind = T_IDENT;
        } else if (isdigit((unsigned char)*p) ||
                   (*p == '.' && isdigit((unsigned char)p[1]))) {
            while (isalnum((unsigned char)*p) || *p == '.' || *p == '_' ||
                   ((*p == '+' || *p == '-') &&
                    (p[-1] == 'e' || p[-1] == 'E') && p[-2] != 'x')) {
                p++;
            }
            t.kind = T_NUM;
        } else {
            int len = 1;
            for (i = 0; multi[i]; i++) {
                int l = (int)strlen(multi[i]);
                if (strncmp(p, multi[i], l) == 0 && l > len) {
                    len = l;
                }
            }
            p += len;
            t.kind = T_PUNCT;
        }
        t.len = (int)(p - t.s);
        if (u->ntoks == cap) {
            cap *= 2;
            u->toks = xrealloc(u->toks, cap * sizeof(tok_t));
        }
        u->toks[u->ntoks++] = t;
    }
}

static int load_unit(unit_t *u, const char *path, const char *text)
{
    long len;
    char *src = text ? xstrdup(text) : read_file(path, &len);

    if (src == NULL) {
        fprintf(stderr, "rules: cannot read %s\n", path);
        return 0;
    }
    u->path = path;
    u->clean = src;
    strip(u, src);
    preprocess(u);
    tokenize(u);
    return 1;
}

/* Index of the token closing the bracket opened at i, or ntoks. */
static int match_close(const unit_t *u, int i)
{
    char open = u->toks[i].s[0];
    char close = open == '{' ? '}' : open == '(' ? ')' : ']';
    int depth = 0;

    for (; i < u->ntoks; i++) {
        if (u->toks[i].kind != T_PUNCT || u->toks[i].len != 1) {
            continue;
        }
        if (u->toks[i].s[0] == open) {
            depth++;
        } else if (u->toks[i].s[0] == close) {
            if (--depth == 0) {
                return i;
            }
        }
    }
    return u->ntoks;
}

/* ------------------------------------------------------ project inputs */

static map_t g_asm_macros;      /* instruction-emitting macros */
static map_t g_helpers;         /* macros the original had */
static map_t g_pad_evidence;    /* "type.member" the original named */
static strlist_t g_excludes;

/* Global type and extern registries, filled by the declaration pass. */
static map_t g_type_body;       /* type name -> body id */
static map_t g_type_conflict;   /* type names defined with two bodies */
static strlist_t g_bodies;
static map_t g_extern_type;     /* global -> normalised type id */
static map_t g_extern_conflict; /* globals declared with two types */
static strlist_t g_ext_types;

/* Prefix for the names of the next --helpers list: HD's SDF_VU0 class drops
 * the "SDF_VU0_" that the macros carry in C. */
static const char *g_helper_prefix = "";

static void load_name_list(map_t *m, const char *path)
{
    long len;
    char *buf = read_file(path, &len);
    char *line;
    int prefixed = m == &g_helpers;

    if (buf == NULL) {
        fprintf(stderr, "rules: cannot read %s\n", path);
        exit(2);
    }
    for (line = strtok(buf, "\r\n"); line; line = strtok(NULL, "\r\n")) {
        char *tab;
        while (*line == ' ' || *line == '\t') {
            line++;
        }
        if (*line == '#' || *line == '\0') {
            continue;
        }
        tab = strchr(line, '\t');
        if (tab) {
            /* "type<TAB>member" becomes "type.member" */
            char *end;
            *tab = '.';
            end = strchr(tab + 1, '\t');
            if (end) {
                *end = '\0';
            }
        } else {
            char *sp = strpbrk(line, " \t");
            if (sp) {
                *sp = '\0';
            }
        }
        if (prefixed && g_helper_prefix[0]) {
            char full[256];
            snprintf(full, sizeof full, "%s%s", g_helper_prefix, line);
            map_put(m, full, 1);
        } else {
            map_put(m, line, 1);
        }
    }
    free(buf);
}

/* Does body mention identifier w as a whole word? */
static int has_word(const char *body, const char *w)
{
    size_t n = strlen(w);
    const char *p = body;

    while ((p = strstr(p, w)) != NULL) {
        int before = p == body || !(isalnum((unsigned char)p[-1]) || p[-1] == '_');
        int after = !(isalnum((unsigned char)p[n]) || p[n] == '_');
        if (before && after) {
            return 1;
        }
        p += n;
    }
    return 0;
}

/* The macros of the header whose expansion reaches inline assembly, directly
 * or through another such macro: the instruction emitters R18 is about. */
static void load_asm_macros(const char *path)
{
    long len;
    char *buf = read_file(path, &len);
    strlist_t names = { 0 }, bodies = { 0 };
    char *emit;
    char *p;
    int i, changed;

    if (buf == NULL) {
        fprintf(stderr, "rules: cannot read %s\n", path);
        exit(2);
    }
    for (p = buf; (p = strstr(p, "#define")) != NULL; p += 7) {
        char *s = p + 7;
        char *e, *end;
        if (p != buf && p[-1] != '\n' && p[-1] != ' ' && p[-1] != '\t') {
            continue;
        }
        while (*s == ' ' || *s == '\t') {
            s++;
        }
        e = s;
        while (isalnum((unsigned char)*e) || *e == '_') {
            e++;
        }
        if (e == s) {
            continue;
        }
        end = e;
        while (*end && !(*end == '\n' && end[-1] != '\\')) {
            end++;
        }
        {
            char *name = xstrndup(s, e - s);
            char *body = xstrndup(e, end - e);
            sl_add(&names, name);
            sl_add(&bodies, body);
            free(name);
            free(body);
        }
    }
    emit = xmalloc(names.n + 1);
    for (i = 0; i < names.n; i++) {
        emit[i] = has_word(bodies.v[i], "__asm__") ||
                  has_word(bodies.v[i], "asm") ||
                  has_word(bodies.v[i], "__asm");
    }
    do {
        changed = 0;
        for (i = 0; i < names.n; i++) {
            int j;
            if (emit[i]) {
                continue;
            }
            for (j = 0; j < names.n; j++) {
                if (emit[j] && j != i && has_word(bodies.v[i], names.v[j])) {
                    emit[i] = 1;
                    changed = 1;
                    break;
                }
            }
        }
    } while (changed);
    for (i = 0; i < names.n; i++) {
        if (emit[i]) {
            map_put(&g_asm_macros, names.v[i], 1);
        }
    }
    free(emit);
    free(buf);
}

static int is_excluded(const char *path)
{
    int i;
    for (i = 0; i < g_excludes.n; i++) {
        if (strncmp(path, g_excludes.v[i], strlen(g_excludes.v[i])) == 0) {
            return 1;
        }
    }
    return 0;
}

/* ------------------------------------------------- declaration helpers */

static int is_pad_name(const char *s)
{
    const char *p = s;
    if (*p == '_') {
        p++;
    }
    if (strncmp(p, "pad", 3) == 0 || strncmp(p, "PAD", 3) == 0) {
        p += 3;
    } else if (strncmp(p, "padding", 7) == 0) {
        p += 7;
    } else {
        return 0;
    }
    if (*p == '_') {
        p++;
    }
    while (isdigit((unsigned char)*p) || (*p >= 'A' && *p <= 'F')) {
        p++;
    }
    return *p == '\0';
}

/* Join tokens [a, b) with single spaces. */
static char *join(const unit_t *u, int a, int b)
{
    size_t n = 1;
    int i;
    char *s, *q;

    for (i = a; i < b; i++) {
        n += u->toks[i].len + 1;
    }
    s = q = xmalloc(n);
    for (i = a; i < b; i++) {
        memcpy(q, u->toks[i].s, u->toks[i].len);
        q += u->toks[i].len;
        if (i + 1 < b) {
            *q++ = ' ';
        }
    }
    *q = '\0';
    return s;
}

static void note_type(const char *name, const char *body)
{
    int id;
    int *slot = map_slot(&g_type_body, name, 0);

    for (id = 0; id < g_bodies.n; id++) {
        if (strcmp(g_bodies.v[id], body) == 0) {
            break;
        }
    }
    if (id == g_bodies.n) {
        sl_add(&g_bodies, body);
    }
    if (slot == NULL) {
        map_put(&g_type_body, name, id);
    } else if (*slot != id) {
        map_put(&g_type_conflict, name, 1);
    }
}

static void note_extern_type(const char *name, const char *type)
{
    int id;
    int *slot = map_slot(&g_extern_type, name, 0);

    for (id = 0; id < g_ext_types.n; id++) {
        if (strcmp(g_ext_types.v[id], type) == 0) {
            break;
        }
    }
    if (id == g_ext_types.n) {
        sl_add(&g_ext_types, type);
    }
    if (slot == NULL) {
        map_put(&g_extern_type, name, id);
    } else if (*slot != id) {
        map_put(&g_extern_conflict, name, 1);
    }
}

/* A file-scope declaration [a, b) (excluding ';'). Records struct/union/enum
 * bodies and extern data. local_types/local_data collect what a .c unit
 * declares for itself; NULL for headers. */
static void scan_decl(const unit_t *u, int a, int b, map_t *local_types,
                      map_t *local_data, map_t *local_alias, int is_header)
{
    int i;
    int is_extern = 0, is_typedef = 0;

    for (i = a; i < b; i++) {
        if (u->toks[i].kind != T_IDENT) {
            continue;
        }
        if (tok_is(&u->toks[i], "extern")) {
            is_extern = 1;
        }
        if (tok_is(&u->toks[i], "typedef")) {
            is_typedef = 1;
        }
    }

    /* struct/union/enum bodies, with their tag and typedef names */
    for (i = a; i < b; i++) {
        if (tok_is(&u->toks[i], "{")) {
            int close = match_close(u, i);
            char *body;
            int k;
            const char *tag = NULL;
            char *tagname = NULL;

            if (i > a && u->toks[i - 1].kind == T_IDENT &&
                !tok_is(&u->toks[i - 1], "struct") &&
                !tok_is(&u->toks[i - 1], "union") &&
                !tok_is(&u->toks[i - 1], "enum")) {
                tagname = tok_str(&u->toks[i - 1]);
                tag = tagname;
            }
            if (close >= b) {
                close = b - 1;
            }
            body = join(u, i, close + 1);
            if (tag) {
                note_type(tag, body);
                if (local_types) {
                    map_put(local_types, tag, 1);
                }
            }
            if (is_typedef) {
                /* names after the body, up to ';', at paren depth 0 */
                for (k = close + 1; k < b; k++) {
                    if (u->toks[k].kind == T_IDENT &&
                        (k + 1 == b || tok_is(&u->toks[k + 1], ",") ||
                         tok_is(&u->toks[k + 1], "["))) {
                        char *nm = tok_str(&u->toks[k]);
                        note_type(nm, body);
                        if (local_types) {
                            map_put(local_types, nm, 1);
                        }
                        free(nm);
                    }
                }
            }
            /* padding members: an identifier directly before ';' or '[' */
            for (k = i + 1; k < close; k++) {
                if (u->toks[k].kind == T_IDENT && k + 1 < close &&
                    (tok_is(&u->toks[k + 1], ";") ||
                     tok_is(&u->toks[k + 1], "[") ||
                     tok_is(&u->toks[k + 1], ":"))) {
                    char *m = tok_str(&u->toks[k]);
                    if (is_pad_name(m)) {
                        char key[512];
                        char *owner = NULL;
                        int j;
                        /* the typedef name follows the body */
                        for (j = close + 1; j < b; j++) {
                            if (u->toks[j].kind == T_IDENT) {
                                owner = tok_str(&u->toks[j]);
                                break;
                            }
                        }
                        snprintf(key, sizeof key, "%s.%s",
                                 owner ? owner : (tag ? tag : "?"), m);
                        if (!map_has(&g_pad_evidence, key)) {
                            g_type_pads++;
                            if (g_print_findings) {
                                printf("%s:%d: %s: R17 (type): padding member "
                                       "'%s' that no evidence names\n",
                                       u->path, u->toks[k].line,
                                       owner ? owner : (tag ? tag : "?"), m);
                            }
                        }
                        free(owner);
                    }
                    free(m);
                }
            }
            free(body);
            free(tagname);
            i = close;
        }
    }

    if (!is_extern || is_typedef) {
        return;
    }
    /* extern declarations: split by ',' at depth 0 */
    {
        int start = a;
        int depth = 0;
        int asm_name = 0;
        for (i = a; i <= b; i++) {
            if (i < b && u->toks[i].kind == T_PUNCT) {
                if (tok_is(&u->toks[i], "(") || tok_is(&u->toks[i], "[")) {
                    depth++;
                } else if (tok_is(&u->toks[i], ")") ||
                           tok_is(&u->toks[i], "]")) {
                    depth--;
                }
            }
            if (i < b && tok_is(&u->toks[i], "FAKEMATCH_ASM_NAME")) {
                asm_name = 1;
            }
            if (i == b || (depth == 0 && tok_is(&u->toks[i], ","))) {
                /* The declarator's name. "(*name" (with any further '*')
                 * declares a pointer object, so data; otherwise the first
                 * identifier followed by '(' is a function; otherwise the
                 * first identifier followed by '[', the end, the asm-name
                 * clause or an attribute is a data object. */
                int k, name = -1, is_func = 0, pd = 0;
                for (k = start; k + 1 < i; k++) {
                    int j = k + 1;
                    /* only a '(' at the declaration's own level: a "(*cb"
                     * inside a parameter list is a parameter */
                    if (tok_is(&u->toks[k], ")")) {
                        pd--;
                        continue;
                    }
                    if (!tok_is(&u->toks[k], "(")) {
                        continue;
                    }
                    if (pd++ != 0 || !tok_is(&u->toks[j], "*")) {
                        continue;
                    }
                    while (j < i && (tok_is(&u->toks[j], "*") ||
                                     tok_is(&u->toks[j], "const"))) {
                        j++;
                    }
                    if (j < i && u->toks[j].kind == T_IDENT) {
                        name = j;
                    }
                    break;
                }
                for (k = start; name < 0 && k < i; k++) {
                    const tok_t *t = &u->toks[k];
                    int nx = k + 1;
                    if (tok_is(t, "__attribute__")) {
                        if (k + 1 < i && tok_is(&u->toks[k + 1], "(")) {
                            k = match_close(u, k + 1);
                        }
                        continue;
                    }
                    /* the token after this one, past attribute groups */
                    while (nx + 1 < i && tok_is(&u->toks[nx], "__attribute__") &&
                           tok_is(&u->toks[nx + 1], "(")) {
                        nx = match_close(u, nx + 1) + 1;
                    }
                    if (t->kind != T_IDENT ||
                        tok_is(t, "extern") || tok_is(t, "const") ||
                        tok_is(t, "volatile") || tok_is(t, "struct") ||
                        tok_is(t, "union") || tok_is(t, "enum") ||
                        tok_is(t, "unsigned") || tok_is(t, "signed") ||
                        tok_is(t, "FAKEMATCH_ASM_NAME")) {
                        continue;
                    }
                    if (nx < i && tok_is(&u->toks[nx], "(")) {
                        name = k;
                        is_func = 1;
                    } else if (nx >= i || tok_is(&u->toks[nx], "[") ||
                               tok_is(&u->toks[nx], "FAKEMATCH_ASM_NAME")) {
                        name = k;
                    }
                }
                if (name >= 0) {
                    char *nm = tok_str(&u->toks[name]);
                    if (!is_func) {
                        /* normalised type: tokens without the name, array
                         * bounds, 'extern' and the asm-name clause */
                        size_t cap = 256, len = 0;
                        char *ty = xmalloc(cap);
                        int bound = 0;
                        ty[0] = '\0';
                        for (k = start; k < i; k++) {
                            const tok_t *t = &u->toks[k];
                            if (k == name || tok_is(t, "extern")) {
                                continue;
                            }
                            if (tok_is(t, "FAKEMATCH_ASM_NAME")) {
                                break;
                            }
                            if (tok_is(t, "[")) {
                                bound = 1;
                            } else if (tok_is(t, "]")) {
                                bound = 0;
                            } else if (bound) {
                                continue;
                            }
                            if (len + t->len + 2 > cap) {
                                cap = (len + t->len + 2) * 2;
                                ty = xrealloc(ty, cap);
                            }
                            memcpy(ty + len, t->s, t->len);
                            len += t->len;
                            ty[len++] = ' ';
                            ty[len] = '\0';
                        }
                        note_extern_type(nm, ty);
                        free(ty);
                        if (local_data && !is_header) {
                            map_put(local_data, nm, u->toks[name].line);
                        }
                    }
                    if (asm_name && local_alias) {
                        map_put(local_alias, nm, u->toks[name].line);
                    }
                    free(nm);
                }
                start = i + 1;
                asm_name = 0;
            }
        }
    }
}

/* Walk the file scope. on_func is called for each function body. */
typedef void (*func_cb)(unit_t *u, int name_tok, int open, int close,
                        void *ctx);

static void walk(unit_t *u, map_t *local_types, map_t *local_data,
                 map_t *local_alias, int is_header, func_cb on_func,
                 void *ctx)
{
    int i = 0;
    int start = 0;

    while (i < u->ntoks) {
        const tok_t *t = &u->toks[i];

        if (tok_is(t, "INCLUDE_ASM") || tok_is(t, "INCLUDE_RODATA") ||
            tok_is(t, "INCLUDE_SDATA")) {
            if (tok_is(t, "INCLUDE_ASM") && on_func) {
                g_asm_fallbacks++;
            }
            if (i + 1 < u->ntoks && tok_is(&u->toks[i + 1], "(")) {
                i = match_close(u, i + 1) + 1;
                if (i < u->ntoks && tok_is(&u->toks[i], ";")) {
                    i++;
                }
                start = i;
                continue;
            }
        }
        if (tok_is(t, ";")) {
            scan_decl(u, start, i, local_types, local_data, local_alias,
                      is_header);
            start = ++i;
            continue;
        }
        if (tok_is(t, "(") || tok_is(t, "[")) {
            i = match_close(u, i) + 1;
            continue;
        }
        if (tok_is(t, "{")) {
            int close = match_close(u, i);
            int k, eq = 0, first_paren = -1;
            int prev = i - 1;

            for (k = start; k < i; k++) {
                if (tok_is(&u->toks[k], "=")) {
                    eq = 1;
                }
                if (first_paren < 0 && tok_is(&u->toks[k], "(")) {
                    first_paren = k;
                }
            }
            /* skip a trailing __attribute__((...)) before the body */
            if (prev >= start && tok_is(&u->toks[prev], ")")) {
                int k2;
                for (k2 = prev; k2 > start; k2--) {
                    if (tok_is(&u->toks[k2], "__attribute__")) {
                        prev = k2 - 1;
                        break;
                    }
                    if (tok_is(&u->toks[k2], ";")) {
                        break;
                    }
                }
            }
            if (!eq && first_paren > start && prev >= start &&
                tok_is(&u->toks[prev], ")") &&
                u->toks[first_paren - 1].kind == T_IDENT) {
                if (on_func) {
                    on_func(u, first_paren - 1, i, close, ctx);
                }
                i = close + 1;
                start = i;
                continue;
            }
            /* a type body or an initializer: part of this declaration */
            i = close + 1;
            continue;
        }
        i++;
    }
}

/* -------------------------------------------------------- body checks */

typedef struct {
    map_t local_types, local_data, local_alias;
} unitctx_t;

static int is_placeholder(const tok_t *t)
{
    static const char *prefixes[] = { "func_", "FUN_", "sub_", "D_", "B_",
                                      "unk_", "Unk", "UNK_", "code_",
                                      "field_0x", "local_", "param_",
                                      "temp_", "var", "arg", "sp", NULL };
    char buf[128];
    const char *p;
    int i, len = t->len < 127 ? t->len : 127;
    int digits = 0, hex = 0, run = 0;

    memcpy(buf, t->s, len);
    buf[len] = '\0';
    for (i = 0; prefixes[i]; i++) {
        size_t n = strlen(prefixes[i]);
        if (strncmp(buf, prefixes[i], n) == 0) {
            const char *rest = buf + n;
            if (*rest == '\0') {
                break;
            }
            /* var12, arg3, sp10, unk_1C: the prefix then a number */
            p = rest;
            while (isxdigit((unsigned char)*p)) {
                p++;
            }
            if (*p == '\0' && p != rest &&
                (n > 3 || isdigit((unsigned char)rest[0]))) {
                return 1;
            }
            if (strcmp(prefixes[i], "unk_") == 0 ||
                strcmp(prefixes[i], "UNK_") == 0) {
                return 1;
            }
        }
    }
    /* address-like: a whole-word hex run of 6-8 characters with a digit,
     * alone or after a prefix and an optional underscore */
    p = buf + len;
    while (p > buf && isxdigit((unsigned char)p[-1])) {
        p--;
        run++;
        if (isdigit((unsigned char)*p)) {
            digits = 1;
        }
    }
    hex = run;
    if (hex >= 6 && hex <= 8 && digits &&
        (p == buf || p[-1] == '_' || !isxdigit((unsigned char)p[-1]))) {
        /* the run must start at a word boundary of the identifier */
        if (p == buf || p[-1] == '_' || isupper((unsigned char)p[-1]) ||
            islower((unsigned char)p[-1])) {
            /* a lowercase letter directly before would make it a word:
             * require the boundary to be '_' or the identifier start */
            if (p == buf || p[-1] == '_') {
                return 1;
            }
        }
    }
    return 0;
}

static void check_body(unit_t *u, int name_tok, int open, int close,
                       void *vctx)
{
    unitctx_t *ctx = vctx;
    func_t f;
    int i;
    char *fname = tok_str(&u->toks[name_tok]);
    map_t seen_fake = { 0 };

    f.unit = u->path;
    f.name = fname;
    f.line = u->toks[name_tok].line;
    f.rules = 0;
    f.placeholder = is_placeholder(&u->toks[name_tok]);

#define HIT(rule, line, ...)                                          \
    do {                                                              \
        f.rules |= 1u << (rule);                                      \
        finding(u->path, (line), fname, (rule), __VA_ARGS__);         \
    } while (0)

    for (i = open + 1; i < close; i++) {
        const tok_t *t = &u->toks[i];
        const tok_t *prev = &u->toks[i - 1];
        char *s;

        if (t->kind == T_IDENT) {
            if (is_placeholder(t)) {
                f.placeholder = 1;
            }
            if (tok_is(t, "asm") || tok_is(t, "__asm__") ||
                tok_is(t, "__asm")) {
                HIT(R18, t->line, "inline assembly in the body");
                continue;
            }
            if (t->len > 14 && memcmp(t->s, "FAKEMATCH_ASM_", 14) == 0) {
                s = tok_str(t);
                if (!map_has(&seen_fake, s)) {
                    map_put(&seen_fake, s, 1);
                    HIT(R17, t->line,
                        "%s steers the compiler (a localized constraint)", s);
                }
                free(s);
                continue;
            }
            if (tok_is(t, "volatile")) {
                const char *note = u->comments[t->line];
                int k, in_cast = 0, hw = 0;
                if (note && strstr(note, "volatile:")) {
                    continue;
                }
                /* inside parentheses that close before the statement ends:
                 * a cast; a hardware cast applies to an address constant */
                for (k = i - 1; k > open; k--) {
                    if (tok_is(&u->toks[k], ";") || tok_is(&u->toks[k], "{") ||
                        tok_is(&u->toks[k], "}")) {
                        break;
                    }
                    if (tok_is(&u->toks[k], "(")) {
                        int c = match_close(u, k);
                        if (c > i) {
                            in_cast = 1;
                            if (c + 1 < close) {
                                const tok_t *n = &u->toks[c + 1];
                                if (n->kind == T_NUM) {
                                    hw = 1;
                                } else if (n->kind == T_IDENT) {
                                    int j, upper = 1;
                                    for (j = 0; j < n->len; j++) {
                                        if (islower((unsigned char)n->s[j])) {
                                            upper = 0;
                                        }
                                    }
                                    hw = upper;
                                }
                            }
                            break;
                        }
                    }
                }
                if (!in_cast) {
                    HIT(R17, t->line, "volatile local");
                } else if (!hw) {
                    HIT(R17, t->line, "volatile cast on ordinary data");
                }
                continue;
            }
            if (tok_is(t, "extern")) {
                /* a block-scope extern: data is R2, a function R25 */
                int k, isfn = 0;
                for (k = i + 1; k < close && !tok_is(&u->toks[k], ";"); k++) {
                    if (tok_is(&u->toks[k], "(") &&
                        u->toks[k - 1].kind == T_IDENT &&
                        !tok_is(&u->toks[k + 1], "*")) {
                        isfn = 1;
                    }
                }
                if (isfn) {
                    g_local_fn_externs++;
                    advisory(u->path, t->line, fname, "R25",
                             "block-scope function declaration");
                } else {
                    HIT(R2, t->line, "block-scope extern of a global");
                }
                i = k;
                continue;
            }
            s = tok_str(t);
            /* a following '(' makes it a call or macro use */
            if (map_has(&g_asm_macros, s) && !map_has(&g_helpers, s)) {
                if (!map_has(&seen_fake, s)) {
                    map_put(&seen_fake, s, 1);
                    HIT(R18, t->line,
                        "%s emits instructions and is not an original helper",
                        s);
                }
            }
            if (!tok_is(prev, ".") && !tok_is(prev, "->")) {
                if (map_has(&ctx->local_alias, s)) {
                    if (!map_has(&seen_fake, s)) {
                        map_put(&seen_fake, s, 1);
                        HIT(R17, t->line,
                            "'%s' is a second view of a retail symbol "
                            "(FAKEMATCH_ASM_NAME)", s);
                    }
                } else if (map_has(&ctx->local_data, s)) {
                    if (!map_has(&seen_fake, s)) {
                        map_put(&seen_fake, s, 1);
                        HIT(R2, t->line,
                            "global '%s' is declared extern in the unit, "
                            "not in a header", s);
                    }
                } else if (map_has(&g_extern_conflict, s)) {
                    if (!map_has(&seen_fake, s)) {
                        map_put(&seen_fake, s, 1);
                        HIT(R2, t->line,
                            "global '%s' is declared with different types", s);
                    }
                }
                if (map_has(&ctx->local_types, s) &&
                    map_has(&g_type_conflict, s)) {
                    if (!map_has(&seen_fake, s)) {
                        map_put(&seen_fake, s, 1);
                        HIT(R1, t->line,
                            "type '%s' has a unit-local definition that "
                            "differs from another", s);
                    }
                }
            }
            free(s);
            continue;
        }
        if (t->kind != T_PUNCT) {
            continue;
        }
        /* R4: (u8 *) / (s8 *) / (char *) cast, an operand, '+' a constant */
        if (tok_is(t, "(") && i + 3 < close) {
            int k = i + 1;
            int bytecast = 0;
            if (tok_is(&u->toks[k], "unsigned") || tok_is(&u->toks[k], "signed")) {
                k++;
            }
            if (tok_is(&u->toks[k], "u8") || tok_is(&u->toks[k], "s8") ||
                tok_is(&u->toks[k], "char") || tok_is(&u->toks[k], "BYTE")) {
                k++;
                if (tok_is(&u->toks[k], "*") && tok_is(&u->toks[k + 1], ")")) {
                    bytecast = 1;
                    k += 2;
                }
            }
            if (bytecast && k < close) {
                /* operand: identifier chain, or a parenthesized expression */
                if (tok_is(&u->toks[k], "(")) {
                    k = match_close(u, k) + 1;
                } else {
                    if (tok_is(&u->toks[k], "&")) {
                        k++;
                    }
                    while (k < close && (u->toks[k].kind == T_IDENT ||
                                         tok_is(&u->toks[k], "->") ||
                                         tok_is(&u->toks[k], "."))) {
                        k++;
                    }
                }
                if (k + 1 < close && (tok_is(&u->toks[k], "+") ||
                                      tok_is(&u->toks[k], "-")) &&
                    u->toks[k + 1].kind == T_NUM) {
                    /* followed by a dereference cast: '*(T *)' before us */
                    int j = i - 1, deref = 0;
                    if (tok_is(&u->toks[j], "(")) {
                        j--;
                    }
                    if (tok_is(&u->toks[j], ")")) {
                        deref = 1;
                    }
                    if (deref) {
                        HIT(R4, t->line, "fixed offset through a byte cast");
                    }
                }
            }
            continue;
        }
        /* R17: do { ... } while (0) in a body */
        if (tok_is(t, "}") && i + 4 < close + 1 &&
            tok_is(&u->toks[i + 1], "while") && tok_is(&u->toks[i + 2], "(") &&
            tok_is(&u->toks[i + 3], "0") && tok_is(&u->toks[i + 4], ")")) {
            HIT(R17, t->line, "do { } while (0) outside a macro");
            continue;
        }
        /* R17: an empty if/else block */
        if (tok_is(t, "{") && tok_is(&u->toks[i + 1], "}")) {
            int k = i - 1;
            if (tok_is(&u->toks[k], "else")) {
                HIT(R17, t->line, "empty else block");
            } else if (tok_is(&u->toks[k], ")")) {
                int depth = 0;
                for (; k > open; k--) {
                    if (tok_is(&u->toks[k], ")")) {
                        depth++;
                    } else if (tok_is(&u->toks[k], "(") && --depth == 0) {
                        break;
                    }
                }
                if (k > open && tok_is(&u->toks[k - 1], "if")) {
                    HIT(R17, t->line, "empty if block");
                }
            }
            continue;
        }
        /* R17: a bare ';' statement */
        if (tok_is(t, ";") && (tok_is(prev, ";") || tok_is(prev, "{"))) {
            int k, depth = 0, in_for = 0;
            for (k = i - 1; k > open; k--) {
                if (tok_is(&u->toks[k], ")")) {
                    depth++;
                } else if (tok_is(&u->toks[k], "(")) {
                    if (depth == 0) {
                        in_for = 1;
                        break;
                    }
                    depth--;
                } else if (tok_is(&u->toks[k], "{") ||
                           tok_is(&u->toks[k], "}")) {
                    break;
                }
            }
            if (!in_for) {
                HIT(R17, t->line, "bare ';' statement");
            }
            continue;
        }
        /* R17: self-assignment 'x = x;' at statement start */
        if (tok_is(t, "=") && i >= open + 2 &&
            u->toks[i - 1].kind == T_IDENT && i + 2 < close &&
            u->toks[i + 1].kind == T_IDENT && tok_is(&u->toks[i + 2], ";") &&
            u->toks[i - 1].len == u->toks[i + 1].len &&
            memcmp(u->toks[i - 1].s, u->toks[i + 1].s, u->toks[i - 1].len) == 0 &&
            (tok_is(&u->toks[i - 2], ";") || tok_is(&u->toks[i - 2], "{") ||
             tok_is(&u->toks[i - 2], "}"))) {
            HIT(R17, t->line, "self-assignment");
            continue;
        }
        /* R17: the token-bounded literals '+ 0' and '* 1' */
        if ((tok_is(t, "+") && tok_is(&u->toks[i + 1], "0")) ||
            (tok_is(t, "*") && tok_is(&u->toks[i + 1], "1") &&
             (prev->kind == T_IDENT || prev->kind == T_NUM ||
              tok_is(prev, ")") || tok_is(prev, "]")))) {
            const tok_t *n = &u->toks[i + 2];
            if (!(tok_is(n, "[") || tok_is(n, "(") || tok_is(n, "."))) {
                HIT(R17, t->line, "identity arithmetic '%.*s %.*s'", t->len,
                    t->s, u->toks[i + 1].len, u->toks[i + 1].s);
            }
            continue;
        }
    }
#undef HIT

    if (f.placeholder) {
        advisory(u->path, f.line, fname, "R7", "placeholder name in use");
    }
    for (i = 0; i < seen_fake.cap; i++) {
        free(seen_fake.keys ? seen_fake.keys[i] : NULL);
    }
    free(seen_fake.keys);
    free(seen_fake.vals);

    if (g_nfuncs == g_capfuncs) {
        g_capfuncs = g_capfuncs ? g_capfuncs * 2 : 1024;
        g_funcs = xrealloc(g_funcs, g_capfuncs * sizeof(func_t));
    }
    g_funcs[g_nfuncs++] = f;
}

/* ------------------------------------------------------------- driver */

static void collect(const char *path, strlist_t *out, const char *ext)
{
    struct stat st;

    if (stat(path, &st) != 0) {
        fprintf(stderr, "rules: no such path %s\n", path);
        exit(2);
    }
    if (S_ISDIR(st.st_mode)) {
        DIR *d = opendir(path);
        struct dirent *e;
        strlist_t names = { 0 };
        int i;
        if (d == NULL) {
            return;
        }
        while ((e = readdir(d)) != NULL) {
            if (e->d_name[0] != '.') {
                sl_add(&names, e->d_name);
            }
        }
        closedir(d);
        /* sorted, so output order does not depend on the filesystem */
        for (i = 1; i < names.n; i++) {
            int j = i;
            char *k = names.v[i];
            while (j > 0 && strcmp(names.v[j - 1], k) > 0) {
                names.v[j] = names.v[j - 1];
                j--;
            }
            names.v[j] = k;
        }
        for (i = 0; i < names.n; i++) {
            char *sub = xmalloc(strlen(path) + strlen(names.v[i]) + 2);
            sprintf(sub, "%s/%s", path, names.v[i]);
            collect(sub, out, ext);
            free(sub);
        }
    } else {
        size_t n = strlen(path);
        if (n > 2 && strcmp(path + n - 2, ext) == 0 && !is_excluded(path)) {
            sl_add(out, path);
        }
    }
}

static void run(strlist_t *headers, strlist_t *units, const char **texts)
{
    unit_t *hu = xmalloc((headers->n + 1) * sizeof(unit_t));
    unit_t *cu = xmalloc((units->n + 1) * sizeof(unit_t));
    unitctx_t *ctx = xmalloc((units->n + 1) * sizeof(unitctx_t));
    int i;
    int print = g_print_findings;

    /* pass 1: every declaration, for the cross-file R1/R2 registries */
    g_print_findings = print;
    for (i = 0; i < headers->n; i++) {
        if (load_unit(&hu[i], headers->v[i], NULL)) {
            walk(&hu[i], NULL, NULL, NULL, 1, NULL, NULL);
        }
    }
    for (i = 0; i < units->n; i++) {
        memset(&ctx[i], 0, sizeof ctx[i]);
        if (load_unit(&cu[i], units->v[i], texts ? texts[i] : NULL)) {
            walk(&cu[i], &ctx[i].local_types, &ctx[i].local_data,
                 &ctx[i].local_alias, 0, NULL, NULL);
        }
    }
    /* pass 2: the function bodies */
    for (i = 0; i < units->n; i++) {
        if (cu[i].toks) {
            walk(&cu[i], NULL, NULL, NULL, 0, check_body, &ctx[i]);
        }
    }
}

static int report(FILE *pending)
{
    int i, r, matched = 0, placeholders = 0;
    int per_rule[NRULES] = { 0 };

    for (i = 0; i < g_nfuncs; i++) {
        func_t *f = &g_funcs[i];
        if (f->rules == 0) {
            matched++;
        }
        if (f->placeholder) {
            placeholders++;
        }
        for (r = 0; r < NRULES; r++) {
            if (f->rules & (1u << r)) {
                per_rule[r]++;
            }
        }
        if (pending && f->rules) {
            int first = 1;
            fprintf(pending, "%s\t%s\t", f->unit, f->name);
            for (r = 0; r < NRULES; r++) {
                if (f->rules & (1u << r)) {
                    fprintf(pending, "%s%s", first ? "" : ",", rule_name[r]);
                    first = 0;
                }
            }
            fputc('\n', pending);
        }
    }
    printf("C functions compiled:          %d (bytes matched; the reconciled "
           "report is the proof)\n", g_nfuncs);
    printf("matched under the rules:       %d (%.2f%% of them)\n", matched,
           g_nfuncs ? 100.0 * matched / g_nfuncs : 0.0);
    printf("MATCH-PENDING:                 %d\n", g_nfuncs - matched);
    for (r = 0; r < NRULES; r++) {
        printf("  %-4s                         %d\n", rule_name[r],
               per_rule[r]);
    }
    printf("assembly fallbacks:            %d\n", g_asm_fallbacks);
    printf("padding members, no evidence:  %d (R17, type level)\n",
           g_type_pads);
    printf("open naming (R7, advisory):    %d functions\n", placeholders);
    printf("FIX_BUGS blocks (R37, advisory): %d\n", g_fix_bugs);
    printf("block-scope function externs (R25, advisory): %d\n",
           g_local_fn_externs);
    return 0;
}

/* -------------------------------------------------------- self-test */

typedef struct {
    const char *src;
    const char *expect;     /* substring of the joined findings, or "" */
} fixture_t;

static int self_test(void)
{
    static const fixture_t fx[] = {
        { "int ok(int a)\n{\n    int b = a + 1;\n    return b;\n}\n", "" },
        { "void f(void)\n{\n    volatile int x = 0;\n}\n", "f R17 volatile local" },
        { "void hw(void)\n{\n    *(volatile int *)0x10003000 = 1;\n}\n", "" },
        { "void hw2(void)\n{\n    *(volatile u32 *)D_REG = 1;\n}\n", "" },
        { "void carrier(int *p)\n{\n    *(volatile int *)p = 1;\n}\n",
          "carrier R17 volatile cast" },
        { "void g(int a)\n{\n    FAKEMATCH_ASM_LIVE(a);\n}\n",
          "g R17 FAKEMATCH_ASM_LIVE" },
        { "void h(void)\n{\n    do { x(); } while (0);\n}\n",
          "h R17 do { } while (0)" },
        { "#define M() do { x(); } while (0)\nvoid h2(void)\n{\n    M();\n}\n", "" },
        { "void e(int a)\n{\n    if (a) {\n    }\n}\n", "e R17 empty if" },
        { "void loop(char *s)\n{\n    while (*s++) ;\n    for (;;) { break; }\n}\n", "" },
        { "void bare(void)\n{\n    x();;\n}\n", "bare R17 bare" },
        { "void self(int a)\n{\n    a = a;\n}\n", "self R17 self-assignment" },
        { "int plus(int a)\n{\n    return a + 0;\n}\n", "plus R17 identity" },
        { "int off(void *p)\n{\n    return *(int *)((u8 *)p + 0x10);\n}\n",
          "off R4 fixed offset" },
        { "extern int gCount;\nint use(void)\n{\n    return gCount;\n}\n",
          "use R2 global 'gCount'" },
        { "extern int fn(int);\nint call(void)\n{\n    return fn(1);\n}\n", "" },
        { "extern void *mk(int *work);\nextern s32 (*tbl[])(int *basic);\n"
          "void *param(int *work, int *basic)\n{\n    return mk(work + basic[0]);\n}\n",
          "" },
        { "extern s32 (*tbl[])(int *basic);\nint fp(void)\n{\n    return tbl[0](0);\n}\n",
          "fp R2 global 'tbl'" },
        { "extern s32 __attribute__((pure)) pf(void);\nextern int s32x;\n"
          "int attr(s32 v)\n{\n    return pf() + v;\n}\n", "" },
        { "extern void reg(void (*callback)(int));\n"
          "void cbp(void (*callback)(int))\n{\n    reg(callback);\n}\n", "" },
        { "extern int gA __attribute__((section(\".sdata\")));\n"
          "int attr2(void)\n{\n    return gA;\n}\n", "attr2 R2 global 'gA'" },
        { "int inner(void)\n{\n    extern int gX;\n    return gX;\n}\n",
          "inner R2 block-scope" },
        { "extern int tbl[] FAKEMATCH_ASM_NAME(\"retail\");\n"
          "int alias(void)\n{\n    return tbl[0];\n}\n",
          "alias R17 'tbl' is a second view" },
        { "void a(void)\n{\n    __asm__(\"nop\");\n}\n", "a R18 inline assembly" },
        { "#ifdef NON_MATCHING\nvoid draft(void)\n{\n    volatile int x;\n}\n"
          "#else\nINCLUDE_ASM(const s32, \"u\", draft);\n#endif\n", "" },
        { "struct s { int a; };\nint mem(struct s *p)\n{\n    return p->a;\n}\n", "" },
        { "/* volatile: shared with the VBlank handler */\nvoid isr(void)\n{\n"
          "    volatile int x; /* volatile: interrupt flag */\n}\n", "" },
        { NULL, NULL }
    };
    int i, failed = 0;

    g_print_findings = 0;
    for (i = 0; fx[i].src; i++) {
        strlist_t units = { 0 }, headers = { 0 };
        const char *texts[1];
        char joined[4096];
        int j;
        size_t len = 0;

        g_nfuncs = 0;
        g_self_test_log.n = 0;
        g_self_test_log.cap = g_self_test_log.cap ? g_self_test_log.cap : 0;
        memset(&g_extern_type, 0, sizeof g_extern_type);
        memset(&g_extern_conflict, 0, sizeof g_extern_conflict);
        sl_add(&units, "fixture.c");
        texts[0] = fx[i].src;
        run(&headers, &units, texts);
        joined[0] = '\0';
        for (j = 0; j < g_self_test_log.n; j++) {
            size_t n = strlen(g_self_test_log.v[j]);
            if (len + n + 2 < sizeof joined) {
                memcpy(joined + len, g_self_test_log.v[j], n);
                len += n;
                joined[len++] = '\n';
                joined[len] = '\0';
            }
        }
        if (fx[i].expect[0] == '\0' ? len != 0
                                     : strstr(joined, fx[i].expect) == NULL) {
            failed++;
            fprintf(stderr, "fixture %d failed\n  source:\n%s  expected: %s\n"
                    "  got:\n%s\n", i, fx[i].src,
                    fx[i].expect[0] ? fx[i].expect : "(no findings)", joined);
        }
    }
    printf("rules self-test: %d fixtures, %d failed\n", i, failed);
    return failed ? 1 : 0;
}

int main(int argc, char **argv)
{
    strlist_t header_dirs = { 0 }, headers = { 0 }, units = { 0 };
    const char *pending_path = NULL;
    FILE *pending = NULL;
    int i;

    g_self_test_log.cap = -1;
    for (i = 1; i < argc; i++) {
        const char *a = argv[i];
        if (strcmp(a, "--self-test") == 0) {
            g_self_test_log.cap = 0;
            g_self_test_log.v = NULL;
            return self_test();
        } else if (strcmp(a, "--headers") == 0 && i + 1 < argc) {
            sl_add(&header_dirs, argv[++i]);
        } else if (strcmp(a, "--asm-macros") == 0 && i + 1 < argc) {
            load_asm_macros(argv[++i]);
        } else if (strcmp(a, "--helper-prefix") == 0 && i + 1 < argc) {
            g_helper_prefix = argv[++i];
        } else if (strcmp(a, "--helpers") == 0 && i + 1 < argc) {
            load_name_list(&g_helpers, argv[++i]);
        } else if (strcmp(a, "--pad-evidence") == 0 && i + 1 < argc) {
            load_name_list(&g_pad_evidence, argv[++i]);
        } else if (strcmp(a, "--exclude") == 0 && i + 1 < argc) {
            sl_add(&g_excludes, argv[++i]);
        } else if (strcmp(a, "--pending") == 0 && i + 1 < argc) {
            pending_path = argv[++i];
        } else if (strcmp(a, "--findings") == 0) {
            g_print_findings = 1;
        } else if (strcmp(a, "--advisory") == 0) {
            g_print_advisory = 1;
        } else if (a[0] == '-') {
            fprintf(stderr, "rules: unknown option %s\n", a);
            return 2;
        } else {
            collect(a, &units, ".c");
        }
    }
    for (i = 0; i < header_dirs.n; i++) {
        collect(header_dirs.v[i], &headers, ".h");
    }
    if (units.n == 0) {
        fprintf(stderr, "usage: rules [options] PATH...  (see the source)\n");
        return 2;
    }
    run(&headers, &units, NULL);
    if (pending_path) {
        pending = fopen(pending_path, "w");
        if (pending == NULL) {
            fprintf(stderr, "rules: cannot write %s\n", pending_path);
            return 2;
        }
    }
    report(pending);
    if (pending) {
        fclose(pending);
    }
    return 0;
}
