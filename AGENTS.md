# smt3-decomp project notes

Matching decompilation of Shin Megami Tensei III: Nocturne (USA), `SLUS_209.11`,
SHA-1 `5facfbf7916836613449c922e26a4ec412207b32`, 4551696 bytes. One version key:
`smt3`.

## Provenance

The build system, tool set and documentation structure are vendored from
[dds-decomp](https://github.com/Megami-Decomps/dds-decomp) (redthing1) and adapted
for one version. DDS1/2 are built on this engine, so its findings about ee-gcc 2.96,
ee-as and the sdf engine usually transfer. When a doc states something that was
measured on DDS and not on this ELF, it says so; keep that distinction when editing.

## Matching policy

Follow `docs/CONTRIBUTING.md`, which adopts dds-decomp's current matching rules
as the canonical default, with the SMT3-only localized compiler-constraint and
conservative same-symbol ABI-view allowances documented there.
A `.c` unit never spells `asm` itself: emitted instructions belong in an
`include/ps2asm.h` macro, a compiler constraint or a retail symbol name in a
`FAKEMATCH_ASM_*` macro from `include/common.h`, and `tools/check_inline_asm.py`
fails the unit's compile if it does.
Ordinary C need not reproduce the original source spelling. Compiler traces,
live scalar reuse, one-pass blocks and the narrow frame/dead-code exceptions
are admissible to the build under that policy's conditions; exact
complete-unit and retail checksum checks remain required. What *counts* as
matched is decided by the code rules below: a function that needs one of
those allowances is `MATCH-PENDING`.

## Code rules

Accepted source follows the decomp code rules (R1 to R37; the numbers are
stable identifiers that tools and reviews cite), with the profile below. Two
laws apply always:

1. **The bytes win.** A change made for style must not change what the
   compiler emits. When a rule and the bytes disagree, keep the bytes and
   write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code. An
   exception bends a style rule; it never licenses fake code.
2. **Identical bytes alone are not a match.** A function counts as matched
   only when its bytes match *and* it passes every [match] rule:
   - R1: each type declared once, in a shared header;
   - R2: each global declared once, as `extern` in a header, and defined in
     its owning unit;
   - R4: no fixed-offset casts;
   - R17: no fake code (steering constructs, `volatile` carriers, dummy
     locals, padding no evidence names);
   - R18: no assembly bodies.

   A function that fails is `MATCH-PENDING`: its source stays as the
   best-known state and it is open work, not progress. A function the
   evidence shows was assembly in the original is `ORIGINAL-ASM`, listed
   apart. Naming (R7) is not required for a match.

Progress reports two numbers, every time: **matched under the rules** (the
headline) and **bytes matched** (the C functions the matching build compiles,
proved per function by the reconciled report). `tools/rules.sh` reports both
from source; see [docs/progress.md](docs/progress.md).

A [match] rule blocks a match exactly where its checker row fires. The rows
are narrow on purpose, so genuine original code passes:

| rule | `tools/rules.c` flags, inside a compiled function |
|---|---|
| R1 | a type the unit defines for itself whose body differs from another definition of the same name |
| R2 | a global declared `extern` in the unit or in the body instead of in a header; a global declared with two different types |
| R4 | `*(T *)((u8 *)p + N)`: a constant offset through a byte cast, then dereferenced |
| R17 | `FAKEMATCH_ASM_*` constraints and name views; `volatile` locals and `volatile` casts on ordinary data (a cast on an address constant or register macro, or a line noted `volatile: <evidence>`, passes); `do { } while (0)` outside a macro; empty `if`/`else` blocks; bare `;` statements (empty loop bodies and `for (;;)` pass); `x = x;`; `+ 0` and `* 1` |
| R18 | `asm`/`__asm__`; a `ps2asm.h` macro that emits instructions and is not an original helper |

Type-level findings (padding members no evidence names) and the advisory
ones (R7 placeholder names, R25 block-scope function declarations, R37
`FIX_BUGS` blocks) are reported but do not change the counts.

### Rulings

- **The SMT3 allowances count as `MATCH-PENDING`.** The localized compiler
  constraints (`FAKEMATCH_ASM_REG`, `FAKEMATCH_ASM_LIVE*`,
  `FAKEMATCH_ASM_READ*`), the same-symbol ABI views (`FAKEMATCH_ASM_NAME`),
  and the canonical permissions for volatile VU0 scratch, one-pass
  `do { } while (0)` blocks and unused frame aggregates all remain admissible
  to the byte-identical build, so no match is thrown away. A function that
  uses one fails R17 and is open helper-recovery or structural work. The
  macros' own names already say what they are.
- **R18's original helpers are the `libsdf.h` VU0 macros.** The SMT3HD port
  keeps that header's macro set as the methods of `libsdf_H.SDF_VU0`
  (`config/smt3/hd_sdf_vu0.txt`, 84 names). An `include/ps2asm.h` macro named
  `SDF_VU0_<one of those>` is an original helper and a function using it
  counts. Every other emitter in `ps2asm.h` (register-level `VU0_*`, `MMI_*`,
  `PS2_*`, and variants such as `_MEMOPS`, `_NOMEM`, `_BARRIER`, `_BITS`) is
  this tree's reconstruction aid, so a function using it fails R18 until the
  original helper is found or the evidence list grows.
- **Padding needs evidence.** A struct member named `pad*` is genuine where
  the HD struct names it too (`config/smt3/hd_padding.txt`). Otherwise it
  stands for unknown members and is renamed as a placeholder by offset
  (`unk_0C`, R27). This is a type-level finding; it does not change function
  counts.
- **R2 is not relaxed.** A unit-local `extern` of a global is the largest
  `MATCH-PENDING` category, and its fix is mechanical: move the declaration
  to the owning header. A lane that moves declarations into a header owns
  that header while it runs: no other lane edits it, because every unit that
  includes it recompiles.
- **`FIX_BUGS` blocks** are reported (R37, advisory). They model no retail
  build; there is no ruling yet on whether the project keeps them as a
  native-port build variant.

### Project profile

| item | this project |
|---|---|
| compiler dialect (R22) | ee-gcc 2.96 `2.96-ee-001003-1`, `-O2 -G8`, GNU C (see [docs/toolchain.md](docs/toolchain.md)); SDK/runtime units ee-gcc 2.9. Accepts `//` comments and GNU extensions (`__attribute__`, `long long`); has no `_Static_assert` (hence `tools/header_layout.c`'s array trick). A `.c` unit never spells `asm` (`tools/check_inline_asm.py`). |
| naming style (R8) | the smt-ret conventions in [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md#naming-and-type-conventions): `_t` typedefs, `MODULE_` enum prefixes, lowercase 3-4 letter module prefix plus CamelCase for public functions, TitleCase statics, camelCase locals. Names from SMT3HD win over invented ones. |
| layout style (R23, R32, R33) | 4-space indent, no tabs; a function's opening brace on its own line (the majority form), `if (x) {` on the statement line; `/* */` comments. No line limit is enforced today. Function header comments (R33) are not yet a convention. |
| placeholder patterns (R7) | `func_XXXXXXXX`, `D_XXXXXXXX`, `unk_XX`/`unkXX`, `temp_*`, `code_XXXXXXXX` units, `jtbl_*`, m2c `sp`/`var`/`arg` names, and address-like identifiers |
| evidence sources (R7) | SMT3HD (Steam, il2cpp): names, signatures, struct members, function-scope statics, header and unit names ([docs/hd-port-evidence.md](docs/hd-port-evidence.md), [docs/hd-alignment.md](docs/hd-alignment.md)); the IDB's HD symbol recovery; dds-decomp; the Japanese builds ([docs/maniax-build.md](docs/maniax-build.md)); retail strings |
| line information (R23) | none: the ELF is stripped and no unit uses `__LINE__`, so layout changes are [free] (still gated by `ninja`) |
| parking mechanism (R37 exempt) | `#ifdef NON_MATCHING` C, `#else` `INCLUDE_ASM`, `#endif` ([docs/CONTRIBUTING.md](docs/CONTRIBUTING.md#non-matching-c)) |
| rule checker | `tools/rules.sh` (`tools/rules.c`); `--findings` lists each finding, `--pending FILE` writes the `MATCH-PENDING` list for a gate to diff |

### Project adapter

| verb | this project's command |
|---|---|
| `build` | `python configure.py && ninja` (fails unless the ELF is byte-identical) |
| `match <unit>` | `python tools/check_unit.py src/smt3/<dir>/<unit>.c [--func NAME]` |
| `diff <function>` | `python tools/check_unit.py <unit> -v --func NAME`, or asm-differ with `diff_settings.py` |
| `report` | `python tools/progress.py`, then `tools/rules.sh` for the second number |
| `gate` | `ninja`, the `tools/test_*.py` suite, `tools/check_nonmatching.py`, `tools/check_generated_sources.py` |
| `disasm` / `xref` | `asm/smt3/nonmatchings/...`, the IDB (`instance=SLUS_209.11`) |
| `permute <function>` | `python tools/perm_unit.py import ...` ([docs/CONTRIBUTING.md](docs/CONTRIBUTING.md#permuter-optional)) |
| `rules [<unit>]` | `tools/rules.sh [--findings] [src/smt3/<dir>/<unit>.c]` |

### Tooling

Write new tools in C where the job allows it (`tools/rules.c`,
`tools/hd_metadata.c`, `tools/hd_memdump.c`, `tools/header_layout.c`):
C99, no dependencies beyond the C library (and the platform API where the job
is platform-specific, as reading a Windows process is), built with `cc` into
`build/`, and tested by a `--self-test` mode or a compile. Python stays for the existing
pipeline (splat, m2c, `configure.py`) and for tools that drive Python
libraries; avoid adding new Python where C would do.

## The ELF is reproduced as a flat image

Every file-backed section has the same vram minus file offset delta, `0xff000`, so
the build links an ELF and `objcopy -O binary` turns it into a byte-identical copy of
the retail file. That only holds while the splat config covers all of
`[0x0, 0x457410)`: the ELF header, the loaded sections, and the trailer after
`0x452b55` (`.DVP.*` overlay tables, `.shstrtab`, the section headers). A segment
added without keeping that coverage breaks the checksum in a way the per-unit diff
will not show.

`.vutext` contains VU microcode together with VIF packets and data; `.vudata`
is VU data. They must never be disassembled as MIPS. The VU instructions are
assembled from `src/smt3/sdf/vu/` by `tools/vuas.py`; preserve the surrounding
data and full-image coverage. See `docs/vu/README.md`.

## Names come from the IDB, boundaries do not

`config/smt3/symbol_addrs.txt` is generated by `tools/ida_symbols.py` from the open
IDA database, which carries SMT3HD symbol recovery (9470 of 9571 functions named).
Regenerate it rather than editing the generated block; hand-curated symbols go above
`// BEGIN ida` and win.

Every `mcp__ida__*` call and `ida.py` invocation needs `instance=SLUS_209.11`.
Ports are assigned in open order and move between sessions, so address the IDB by
module name, never by number. Omitting it, or reusing a port from an earlier
session, silently targets a different game's database.

Three other Nocturne builds are often open: `SLPM_652.42` (Dec 2002 JP debug),
`SLPM_654.62` (Maniax) and `SLPM_666.81` (Maniax Chronicle). The last two now carry
the USA names, carried over by `tools/pair_build.py`, so a call that lands on the
wrong one answers with plausible names at the wrong addresses. Name the build you
mean. What those builds are good for: `docs/maniax-build.md`.

The IDB is read-only for ordinary work: never patch, define or save through it. The
one exception is correcting a name or type the retail code proves wrong, which is
expected rather than optional, because `symbol_addrs.txt` is generated from the IDB
and a correction made only in the generated file is lost on the next export. Correct
it in the IDB, re-run `tools/ida_symbols.py`, and verify the build still matches.
Rename only what the code proves: an allocation site, an init function, a stride, a
caller. Confirmed cases so far are recorded in `docs/idb-corrections.md`.

`.text` is split into named units and `code_<vram>` placeholders in
`config/smt3/SLUS_209.11.yaml`. Sony SDK and C runtime units under `src/smt3/sdk/`
are built by `config/smt3/compilers.txt` with ee-gcc 2.9 rather than 2.96; see
`docs/sdk-matching.md`. Moving a boundary or naming a unit needs evidence from
`tools/find_tus.py`, the IDB or an HD source run, not a guess, and the relinked image
must stay byte-identical afterwards: see `docs/tu-recovery.md`.

## Remote

`origin` is <https://github.com/Megami-Decomps/smt3-decomp>, public. Push `main` there;
nothing from the retail game is tracked, so check that before adding anything under
`orig/` or a new build directory.
