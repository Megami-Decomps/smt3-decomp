/* hd_metadata: evidence lists from the SMT3HD PC build's il2cpp metadata.
 *
 * SMT3HD (Steam app 1413480, Unity 2019.4.10f1, il2cpp metadata v24.2) is
 * this game's C translated to C#, one class per source file and one
 * "<header>_H" class per header. The translation kept facts the PS2 binary
 * has lost, and this tool writes four of them as config lists:
 *
 *   hd_static_locals.txt  "<function>\t<local>\t<C# type>\t<class>": a C
 *                         function-scope static became a static field
 *                         "<function>_<local>" of the function's class.
 *   hd_sdf_vu0.txt        the original libsdf.h VU0 macro set, kept as the
 *                         methods of libsdf_H.SDF_VU0.
 *   hd_padding.txt        "<type>\t<member>": padding members the original
 *                         structs named themselves.
 *   hd_protected.txt      "<class>\t<method>": methods whose body the PC
 *                         build's protector moved out of reach; HD bodies of
 *                         these are not readable from the binary.
 *
 * GameAssembly.dll is packed on disk, so the input is the unpacked image
 * read from the running game by tools/hd_memdump.c: a PE whose file offsets
 * equal RVAs and whose ImageBase is the runtime base.
 *
 *   cc -O2 -std=c99 -o build/hd_metadata tools/hd_metadata.c
 *   build/hd_metadata IMAGE global-metadata.dat OUTDIR
 *       [--code-reg VA --meta-reg VA]     skip the registration search
 *
 * Read-only on both inputs. See docs/hd-port-evidence.md. */

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t u8;
typedef uint32_t u32;
typedef int32_t s32;
typedef uint64_t u64;

static u8 *g_img;       /* the RVA-flat image */
static u64 g_img_len;
static u64 g_base;      /* runtime image base */
static u8 *g_meta;
static u64 g_meta_len;

static void die(const char *msg)
{
    fprintf(stderr, "hd_metadata: %s\n", msg);
    exit(1);
}

static u8 *slurp(const char *path, u64 *len)
{
    FILE *f = fopen(path, "rb");
    u8 *buf;
    long n;

    if (f == NULL) {
        fprintf(stderr, "hd_metadata: cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = malloc(n + 1);
    if (buf == NULL || fread(buf, 1, n, f) != (size_t)n) {
        die("read failed");
    }
    fclose(f);
    buf[n] = 0;
    *len = (u64)n;
    return buf;
}

static int is_ptr(u64 va)
{
    return va >= g_base && va < g_base + g_img_len;
}

static u64 q_off(u64 off)
{
    u64 v;
    if (off + 8 > g_img_len) {
        return 0;
    }
    memcpy(&v, g_img + off, 8);
    return v;
}

static u64 q(u64 va)
{
    return is_ptr(va) ? q_off(va - g_base) : 0;
}

static u32 d(u64 va)
{
    u32 v = 0;
    if (is_ptr(va) && va - g_base + 4 <= g_img_len) {
        memcpy(&v, g_img + (va - g_base), 4);
    }
    return v;
}

static const char *cstr(u64 va)
{
    return is_ptr(va) ? (const char *)g_img + (va - g_base) : "";
}

static s32 mi(u64 off)
{
    s32 v;
    memcpy(&v, g_meta + off, 4);
    return v;
}

static u32 mu16(u64 off)
{
    return (u32)g_meta[off] | ((u32)g_meta[off + 1] << 8);
}

/* ------------------------------------------------------------ metadata */

/* v24.2 header: sanity, version, then (offset, size) pairs */
#define HDR(i) mi(8 + 4 * (u64)((i) - 2))

static u64 g_str_off;
static u64 g_meth_off, g_nmeth;
static u64 g_field_off;
static u64 g_tdef_off, g_ntdef;

static const char *S(s32 idx)
{
    return (const char *)g_meta + g_str_off + idx;
}

enum {
    TD_NAME = 0, TD_NAMESPACE = 1, TD_BYVAL = 2, TD_DECLARING = 4,
    TD_PARENT = 5, TD_FIELD_START = 9, TD_METHOD_START = 10,
    TD_SIZE = 92
};

static s32 td(u64 ti, int field)
{
    return mi(g_tdef_off + TD_SIZE * ti + 4 * (u64)field);
}

static u32 td_method_count(u64 ti)
{
    return mu16(g_tdef_off + TD_SIZE * ti + 68);
}

static u32 td_field_count(u64 ti)
{
    return mu16(g_tdef_off + TD_SIZE * ti + 72);
}

typedef struct {
    char *name;
    s32 type_start, type_count;
    u32 nmeth;      /* code gen module's method pointer count */
    u64 meth_ptrs;  /* its method pointer array */
} image_t;

static image_t *g_images;
static int g_nimages;
static s32 *g_type_image;   /* typedef index -> image index */

static u64 g_types_ptr;     /* MetadataRegistration.types */

static void load_images(void)
{
    int i;

    /* the image table is the header pair whose 40-byte records all name a
     * .dll: its position among the pairs moved between versions */
    for (i = 42; i < 64; i += 2) {
        s32 off = HDR(i), size = HDR(i + 1);
        int n, k, ok = 1;
        if (size <= 0 || size % 40 != 0 || off <= 0 || (u64)off >= g_meta_len) {
            continue;
        }
        n = size / 40;
        for (k = 0; k < n && ok; k++) {
            s32 nm = mi(off + 40 * (u64)k);
            const char *s;
            size_t l;
            if (nm < 0 || g_str_off + nm >= g_meta_len) {
                ok = 0;
                break;
            }
            s = S(nm);
            l = strlen(s);
            ok = l > 4 && strcmp(s + l - 4, ".dll") == 0;
        }
        if (!ok) {
            continue;
        }
        g_nimages = n;
        g_images = calloc(n, sizeof(image_t));
        for (k = 0; k < n; k++) {
            u64 r = off + 40 * (u64)k;
            const char *nm = S(mi(r));
            g_images[k].name = malloc(strlen(nm) + 1);
            strcpy(g_images[k].name, nm);
            g_images[k].type_start = mi(r + 8);
            g_images[k].type_count = mi(r + 12);
        }
        return;
    }
    die("no image table in the metadata header");
}

/* ------------------------------------------------- registration search */

static u64 find_u64(u64 from, u64 value)
{
    u64 off;
    for (off = from; off + 8 <= g_img_len; off += 8) {
        if (q_off(off) == value) {
            return off;
        }
    }
    return (u64)-1;
}

static u64 find_meta_reg(void)
{
    /* fieldOffsetsCount and typeDefinitionsSizesCount (+80, +96) both equal
     * the typedef count, each followed by a pointer into the image */
    u64 off = 0;
    while ((off = find_u64(off, g_ntdef)) != (u64)-1) {
        if (off >= 80 && q_off(off + 16) == g_ntdef &&
            is_ptr(q_off(off + 8)) && is_ptr(q_off(off + 24))) {
            u64 start = off - 80;
            if (is_ptr(q_off(start + 56)) && q_off(start + 48) > 0 &&
                q_off(start + 48) < 10000000) {
                return g_base + start;
            }
        }
        off += 8;
    }
    return 0;
}

static int module_entry(u64 off)
{
    /* an entry of the codeGenModules array: a pointer to a module whose
     * first field names a .dll */
    u64 mod = q_off(off);
    const char *nm;
    size_t l;
    if (!is_ptr(mod) || !is_ptr(q(mod))) {
        return 0;
    }
    nm = cstr(q(mod));
    for (l = 0; l < 128 && nm[l]; l++) {
    }
    return l > 4 && l < 128 && strcmp(nm + l - 4, ".dll") == 0;
}

static u64 find_code_reg(void)
{
    static const char want[] = "mscorlib.dll";
    u64 off;

    for (off = 0; off + sizeof want <= g_img_len; off++) {
        u64 name_va, m, e;
        if (memcmp(g_img + off, want, sizeof want) != 0) {
            continue;
        }
        name_va = g_base + off;
        /* the module struct naming it, then the array entry naming that */
        for (m = 0; (m = find_u64(m, name_va)) != (u64)-1; m += 8) {
            u64 mod_va = g_base + m;
            for (e = 0; (e = find_u64(e, mod_va)) != (u64)-1; e += 8) {
                u64 first = e, last = e, pair;
                u64 count;
                while (first >= 8 && module_entry(first - 8)) {
                    first -= 8;
                }
                while (module_entry(last)) {
                    last += 8;
                }
                count = (last - first) / 8;
                /* CodeRegistration: codeGenModulesCount, codeGenModules at
                 * +128/+136 */
                for (pair = 0; (pair = find_u64(pair, count)) != (u64)-1;
                     pair += 8) {
                    if (q_off(pair + 8) == g_base + first && pair >= 128) {
                        return g_base + pair - 128;
                    }
                }
            }
        }
    }
    return 0;
}

static void load_modules(u64 code_reg)
{
    u64 n = q(code_reg + 128), arr = q(code_reg + 136), i;
    int k;

    for (i = 0; i < n; i++) {
        u64 mod = q(arr + 8 * i);
        const char *nm = cstr(q(mod));
        for (k = 0; k < g_nimages; k++) {
            if (strcmp(g_images[k].name, nm) == 0) {
                g_images[k].nmeth = d(mod + 8);
                g_images[k].meth_ptrs = q(mod + 16);
            }
        }
    }
}

/* ------------------------------------------------------------ names */

/* out = a b c, truncated to cap; snprintf's %s cannot say that it may
 * truncate on purpose, so names are built with this instead */
static void cat3(char *out, size_t cap, const char *a, const char *b,
                 const char *c)
{
    size_t n = 0;
    const char *parts[3];
    int i;

    parts[0] = a;
    parts[1] = b;
    parts[2] = c;
    for (i = 0; i < 3; i++) {
        const char *p = parts[i];
        while (*p && n + 1 < cap) {
            out[n++] = *p++;
        }
    }
    out[n] = 0;
}

static void type_name(u64 ti, char *out, size_t cap)
{
    s32 decl = td(ti, TD_DECLARING);
    const char *ns = S(td(ti, TD_NAMESPACE));
    const char *nm = S(td(ti, TD_NAME));

    if (decl >= 0) {
        char outer[512];
        u64 dt = q(g_types_ptr + 8 * (u64)decl);
        type_name(q(dt) & 0xFFFFFFFFu, outer, sizeof outer);
        cat3(out, cap, outer, "/", nm);
    } else if (ns[0]) {
        cat3(out, cap, ns, ".", nm);
    } else {
        cat3(out, cap, nm, "", "");
    }
}

/* C# spelling of an Il2CppType, enough for field types. */
static void il2cpp_type(u64 tp, char *out, size_t cap, int depth)
{
    static const char *prim[] = {
        "?", "void", "bool", "char", "sbyte", "byte", "short", "ushort", "int",
        "uint", "long", "ulong", "float", "double", "string"
    };
    u64 data = q(tp), bits = q(tp + 8);
    u32 ty = (u32)(bits >> 16) & 0xFF;
    char inner[512];

    if (depth > 6) {
        snprintf(out, cap, "?");
        return;
    }
    if (ty >= 1 && ty <= 0x0E) {
        snprintf(out, cap, "%s", prim[ty]);
    } else if (ty == 0x11 || ty == 0x12) {
        type_name(data & 0xFFFFFFFFu, out, cap);
    } else if (ty == 0x0F) {
        il2cpp_type(data, inner, sizeof inner, depth + 1);
        cat3(out, cap, inner, "*", "");
    } else if (ty == 0x1D) {
        il2cpp_type(data, inner, sizeof inner, depth + 1);
        cat3(out, cap, inner, "[]", "");
    } else if (ty == 0x14) {
        il2cpp_type(q(data), inner, sizeof inner, depth + 1);
        cat3(out, cap, inner, "[,]", "");
    } else if (ty == 0x15) {
        char base[512], *tick;
        u64 inst = q(data + 8);
        type_name(q(data) & 0xFFFFFFFFu, base, sizeof base);
        tick = strchr(base, '`');
        if (tick) {
            *tick = '\0';
        }
        if (inst && q(inst) > 0) {
            char head[1024];
            il2cpp_type(q(q(inst + 8)), inner, sizeof inner, depth + 1);
            cat3(head, sizeof head, base, "<", inner);
            cat3(out, cap, head, q(inst) > 1 ? ", ..." : "", ">");
        } else {
            cat3(out, cap, base, "<>", "");
        }
    } else if (ty == 0x18) {
        snprintf(out, cap, "IntPtr");
    } else if (ty == 0x1C) {
        snprintf(out, cap, "object");
    } else {
        snprintf(out, cap, "type%#x", ty);
    }
}

/* The C name of an HD type: drop the "<header>_H." namespace class and any
 * enclosing class, which C does not have. */
static const char *c_name(const char *hd)
{
    const char *p = strrchr(hd, '/');
    const char *dot = strrchr(hd, '.');
    if (p == NULL || (dot && dot > p)) {
        p = dot;
    }
    return p ? p + 1 : hd;
}

static int is_pad_name(const char *s)
{
    const char *p = s;
    if (*p == '_') {
        p++;
    }
    if (strncmp(p, "padding", 7) == 0) {
        p += 7;
    } else if (strncmp(p, "pad", 3) == 0 || strncmp(p, "PAD", 3) == 0) {
        p += 3;
    } else {
        return 0;
    }
    if (*p == '_') {
        p++;
    }
    while (isxdigit((unsigned char)*p)) {
        p++;
    }
    return *p == '\0';
}

/* ------------------------------------------------------------ sections */

typedef struct {
    u32 va, vsize, flags;
} section_t;

static section_t g_secs[96];
static int g_nsecs;

static void load_sections(void)
{
    u32 lfanew, i;
    u32 nsec, optsz, so;

    memcpy(&lfanew, g_img + 0x3C, 4);
    if (lfanew + 0x108 > g_img_len || memcmp(g_img + lfanew, "PE\0\0", 4) != 0) {
        die("image has no PE header");
    }
    nsec = (u32)g_img[lfanew + 6] | ((u32)g_img[lfanew + 7] << 8);
    optsz = (u32)g_img[lfanew + 20] | ((u32)g_img[lfanew + 21] << 8);
    memcpy(&g_base, g_img + lfanew + 24 + 24, 8);
    so = lfanew + 24 + optsz;
    for (i = 0; i < nsec && i < 96; i++) {
        memcpy(&g_secs[i].vsize, g_img + so + 40 * i + 8, 4);
        memcpy(&g_secs[i].va, g_img + so + 40 * i + 12, 4);
        memcpy(&g_secs[i].flags, g_img + so + 40 * i + 36, 4);
    }
    g_nsecs = (int)i;
}

static int section_of(u64 rva)
{
    int i;
    for (i = 0; i < g_nsecs; i++) {
        if (rva >= g_secs[i].va && rva < (u64)g_secs[i].va + g_secs[i].vsize) {
            return i;
        }
    }
    return -1;
}

/* A protected method's entry is "jmp rel32" into a writable executable
 * section other than its own: the protector's stub region. */
static int is_protected(u64 va)
{
    u64 rva = va - g_base;
    s32 rel;
    u64 target;
    int from, to;

    if (rva + 5 > g_img_len || g_img[rva] != 0xE9) {
        return 0;
    }
    memcpy(&rel, g_img + rva + 1, 4);
    target = rva + 5 + (int64_t)rel;
    from = section_of(rva);
    to = section_of(target);
    return to >= 0 && to != from && (g_secs[to].flags & 0x20000000u) &&
           (g_secs[to].flags & 0x80000000u);
}

/* ------------------------------------------------------------- output */

static FILE *open_out(const char *dir, const char *name, const char *what)
{
    char path[1024];
    FILE *f;

    snprintf(path, sizeof path, "%s/%s", dir, name);
    f = fopen(path, "w");
    if (f == NULL) {
        fprintf(stderr, "hd_metadata: cannot write %s\n", path);
        exit(1);
    }
    fprintf(f, "# generated by tools/hd_metadata.c from the SMT3HD PC build; "
               "do not edit\n# %s\n", what);
    return f;
}

int main(int argc, char **argv)
{
    u64 code_reg = 0, meta_reg = 0;
    const char *outdir;
    u64 ti;
    int i, game = -1;
    int n_static = 0, n_vu0 = 0, n_pad = 0, n_prot = 0, n_meth = 0;
    FILE *f_static, *f_vu0, *f_pad, *f_prot;

    if (argc < 4) {
        fprintf(stderr, "usage: hd_metadata IMAGE global-metadata.dat OUTDIR "
                        "[--code-reg VA --meta-reg VA]\n");
        return 2;
    }
    for (i = 4; i + 1 < argc; i += 2) {
        if (strcmp(argv[i], "--code-reg") == 0) {
            code_reg = strtoull(argv[i + 1], NULL, 16);
        } else if (strcmp(argv[i], "--meta-reg") == 0) {
            meta_reg = strtoull(argv[i + 1], NULL, 16);
        }
    }
    outdir = argv[3];
    g_img = slurp(argv[1], &g_img_len);
    g_meta = slurp(argv[2], &g_meta_len);
    if (mi(0) != (s32)0xFAB11BAF || mi(4) != 24) {
        die("not il2cpp metadata version 24");
    }
    load_sections();

    g_str_off = HDR(6);
    g_meth_off = HDR(12);
    g_nmeth = HDR(13) / 32;
    g_field_off = HDR(24);
    g_tdef_off = HDR(40);
    g_ntdef = HDR(41) / TD_SIZE;
    if (HDR(41) % TD_SIZE != 0 || HDR(13) % 32 != 0) {
        die("record sizes are not v24.2's");
    }
    load_images();

    if (meta_reg == 0) {
        meta_reg = find_meta_reg();
    }
    if (code_reg == 0) {
        code_reg = find_code_reg();
    }
    if (meta_reg == 0 || code_reg == 0) {
        die("registration tables not found; pass --code-reg and --meta-reg");
    }
    fprintf(stderr, "image base %#llx, CodeRegistration %#llx, "
                    "MetadataRegistration %#llx\n",
            (unsigned long long)g_base, (unsigned long long)code_reg,
            (unsigned long long)meta_reg);
    g_types_ptr = q(meta_reg + 56);
    load_modules(code_reg);

    g_type_image = malloc(g_ntdef * sizeof(s32));
    for (ti = 0; ti < g_ntdef; ti++) {
        g_type_image[ti] = -1;
    }
    for (i = 0; i < g_nimages; i++) {
        s32 k;
        if (strcmp(g_images[i].name, "Assembly-CSharp.dll") == 0) {
            game = i;
        }
        for (k = 0; k < g_images[i].type_count; k++) {
            u64 t = (u64)(g_images[i].type_start + k);
            if (t < g_ntdef) {
                g_type_image[t] = i;
            }
        }
    }
    if (game < 0) {
        die("no Assembly-CSharp.dll image");
    }

    f_static = open_out(outdir, "hd_static_locals.txt",
                        "<function>\\t<local>\\t<C# type>\\t<HD class>: a "
                        "function-scope static of <function>");
    f_vu0 = open_out(outdir, "hd_sdf_vu0.txt",
                     "the libsdf.h VU0 macros: methods of libsdf_H.SDF_VU0");
    f_pad = open_out(outdir, "hd_padding.txt",
                     "<type>\\t<member>: padding the original struct named");
    f_prot = open_out(outdir, "hd_protected.txt",
                      "<HD class>\\t<method>: body moved into the PC build's "
                      "protector");

    for (ti = 0; ti < g_ntdef; ti++) {
        char cls[512];
        u32 nm = td_method_count(ti), nf = td_field_count(ti), k;
        s32 ms = td(ti, TD_METHOD_START), fs = td(ti, TD_FIELD_START);
        image_t *img;

        if (g_type_image[ti] != game) {
            continue;
        }
        img = &g_images[game];
        type_name(ti, cls, sizeof cls);

        for (k = 0; k < nm; k++) {
            u64 r = g_meth_off + 32 * (u64)(ms + (s32)k);
            const char *mname = S(mi(r));
            u32 token = (u32)mi(r + 20);
            u32 rid = (token & 0xFFFFFFu) - 1;
            u64 va = rid < img->nmeth ? q(img->meth_ptrs + 8 * (u64)rid) : 0;
            n_meth++;
            if (va && is_protected(va)) {
                fprintf(f_prot, "%s\t%s\n", cls, mname);
                n_prot++;
            }
            if (strcmp(cls, "libsdf_H.SDF_VU0") == 0 && mname[0] != '.') {
                fprintf(f_vu0, "%s\n", mname);
                n_vu0++;
            }
        }

        for (k = 0; k < nf; k++) {
            u64 r = g_field_off + 12 * (u64)(fs + (s32)k);
            const char *fname = S(mi(r));
            s32 ftype = mi(r + 4);
            u64 tp = q(g_types_ptr + 8 * (u64)ftype);
            u32 attrs = (u32)q(tp + 8) & 0xFFFF;
            char tstr[512];

            if (is_pad_name(fname) && !(attrs & 0x10)) {
                fprintf(f_pad, "%s\t%s\n", c_name(cls), fname);
                n_pad++;
            }
            if (attrs & 0x10) {
                /* static field "<method>_<local>": the longest method of
                 * this class that prefixes it names the owning function */
                const char *best = NULL;
                size_t best_len = 0;
                u32 j;
                for (j = 0; j < nm; j++) {
                    const char *mname =
                        S(mi(g_meth_off + 32 * (u64)(ms + (s32)j)));
                    size_t l = strlen(mname);
                    if (l > best_len && strncmp(fname, mname, l) == 0 &&
                        fname[l] == '_' && fname[l + 1] != '\0') {
                        best = mname;
                        best_len = l;
                    }
                }
                if (best) {
                    il2cpp_type(tp, tstr, sizeof tstr, 0);
                    fprintf(f_static, "%s\t%s\t%s\t%s\n", best,
                            fname + best_len + 1, tstr, cls);
                    n_static++;
                }
            }
        }
    }
    fclose(f_static);
    fclose(f_vu0);
    fclose(f_pad);
    fclose(f_prot);
    fprintf(stderr, "game methods %d: protected %d; static locals %d; "
                    "SDF_VU0 macros %d; padding members %d\n",
            n_meth, n_prot, n_static, n_vu0, n_pad);
    return 0;
}
