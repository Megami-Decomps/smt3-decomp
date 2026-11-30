# Cleanup plan: from bytes matched to clean matches

A function is matched today when its bytes match. The goal is that every
matched function is also clean source: no fake-match constructs, each global
declared once in a header, and VU0 code written with the original `libsdf.h`
helpers. This page sets the order of that work and the checks that hold each
stage once it is done.

Counts were measured on `d6071dd0` (2026-11-30). Re-measure before starting a
stage.

## Progress reports two numbers

- **Bytes matched**: as today, from `tools/progress.py`.
- **Clean matched**: bytes matched, and no finding in any category below.

The report prints the count per category next to the headline, so a large
category (declarations) does not hide progress in a small one (fake matches).
The categories:

| category | finding | today |
|---|---|---|
| fake match | a `FAKEMATCH_ASM_*` use in the function | 202 functions, 365 uses |
| ABI view | a file-scope `FAKEMATCH_ASM_NAME` declaration the function uses | 34 declarations |
| steering VU0 | a `ps2asm.h` variant that differs from an original helper only in clobbers, barriers or memory operands | 74 macros, 708 uses in 60 units |
| declaration | a global declared `extern` in the unit and not in a header | 5683 globals in 406 units |
| type conflict | a global declared with two different types across units | about 134 names (includes `[]` and `[N]` pairs) |
| offset cast | `*(T *)((u8 *)p + N)` in place of a member access | at least 66 |
| steering C | `volatile` on ordinary data, `do { } while (0)` outside a macro, dummy locals | about 231 `volatile`, 19 `while (0)` |

The report is a Python tool, `tools/check_source_rules.py`, in the style of
`tools/check_inline_asm.py`. It reads source only, prints both numbers and
per-category counts, and writes a per-function TSV. It fails when a category's
count grows against a checked-in baseline, so each stage below holds once
finished. PR #5's `tools/rules.c` covers some of the same ground and is a
reference for the patterns, not a dependency.

## Stage 0: stop growth (now)

1. Done: the `FAKEMATCH_ASM_*` default budget is 0. The 202 functions
   that use them today go into `config/fakematch_budget.txt` at their current
   count. A new function may not use them at all; a listed one may only go
   down.
2. Add the baseline for the other categories when `check_source_rules.py`
   lands, so none of them grows while the stages below run.

## Stage 1: declarations into headers

This goes first because a correct declaration removes reasons for later fake
matches: several of them exist only because a unit has its own view of a
global.

Facts that shape it:

- 5683 distinct globals are declared `extern` in game `.c` files. Only 11 of
  them also have a header declaration. 788 are declared in two or more units.
  1682 are `D_` placeholders.
- The default cc1 flags use `-G 8`. A global of known size up to 8 bytes is
  addressed through `$gp`, and an incomplete array (`[]`) is not. A header
  that changes a declared size or type can change the emitted code, so a move
  is not byte-neutral by default.
- A header change recompiles every unit that includes it, up to 169 units for
  `newbattle.h`.

Steps:

1. **Type conflicts first.** List every global with more than one declared
   type. Drop the `[]` against `[N]` pairs where both compile the same, and
   resolve the rest to one real type from the defining unit and the HD
   reconstruction (`datDevilTable` has three struct types, `sdfModelOtTable`
   three, `dds3ScreenParam` is a struct in one unit and `f32[]` in another).
   A unit that matches only through its private view is a fake match: fix it,
   or move the function to `NON_MATCHING`.
2. **Owner and header per global.** The owner is the unit that defines it in
   C, else the HD unit that holds it as a file-scope variable (about 600 of
   them). The header is the owner's module header, `include/<module>.h`. The
   HD headers give the original header for 70 names. A global with no known
   owner goes in the module header of the units that use it, and the list of
   those placements is kept so a later owner can move them. Modules without a
   header get one (`sdf` takes the HD name `libsdf.h`; `pb`, `mc`, `movie`,
   `result`, `script`, `sound`, `staff`, `file`). One-global headers such as
   `dds3PadButtonState.h` fold into their module header.
3. **One lane per header.** A lane owns its header while it runs and no other
   lane edits it. It moves the declarations, deletes the unit copies, and
   runs `ninja` and `tools/check_unit.py` on every unit that includes the
   header. Smaller headers go first, to tune the tooling before
   `newbattle.h`, `effect.h` and `facility.h`.
4. **Hold it.** After a lane, the declaration count for that module is zero
   in the baseline and may not grow.

Function prototypes declared in units are the same pattern. They do not change
the clean count and follow once the data globals are done.

## Stage 2: VU0 helpers

No C code emits VU0 instructions, so a function that uses them needs a macro,
and that is not a fake match in itself. What makes it clean is which macro.

- `ps2asm.h` has 168 `SDF_VU0_*` macros. 94 have a name the HD
  reconstruction proves (`SDF_VU0__NAME` there). 74 exist only in this tree:
  `_BARRIER`, `_MEMOPS`, `_NOMEM`, `_BITS`, `_V0`/`_V1`, `_CLOBBER`,
  `_EXTENDED`, `_F32` and similar variants, used 708 times in 60 units.
- 37 HD helpers are missing from the tree (`FTOI*`/`ITOF*`, `GET_ROW*`,
  `LOADVECTOR_XYZ`, `TRANSLATE_XYZ` and others).
- 166 macros outside the `SDF_VU0_` set carry their own opcodes (`VU0_*`,
  `MMI_*`, `PS2_*`, `EE_*`), used 473 times in 49 units.

Ports replace the `SDF_VU0_*` set with native code, so everything above it
must be built from that set.

Steps:

1. Add the 37 missing helpers, with bodies checked where they are used.
2. Classify each tree-only `SDF_VU0_` variant: the same as an original under
   another name (rename to the original), a composition of originals (rewrite
   the body as that composition), or a steering variant that only changes
   clobbers, barriers or memory operands. A steering variant is the VU0 form
   of a fake match: replace its uses with the original and move a function
   that no longer matches to `NON_MATCHING`.
3. Rewrite the high-level `VU0_*` macros as compositions of `SDF_VU0_*`.
4. `MMI_*`, `PS2_*` and `EE_*` are 128-bit and system operations that C cannot
   emit either. They stay, one macro per operation, with no steering
   variants.
5. Hold it: the checker carries the list of macros allowed to contain
   opcodes. Adding one needs the maintainer's approval, as a budget increase
   does.

## Stage 3: steering C and offset casts

1. Offset casts become member accesses on the real type. When the member is
   missing, the type is wrong; fix the type (Stage 1 tooling, HD member
   names, `tools/header_layout.c` for sizes).
2. `volatile` stays on hardware registers and on data the evidence shows was
   `volatile`; elsewhere it is removed. `do { } while (0)` outside a macro and
   dummy locals are removed. A function that no longer matches moves to
   `NON_MATCHING`.
3. Padding members that no evidence names are renamed by offset (`unk_0C`).
   This is a type finding and does not change function counts.

## Stage 4: no fake matches

With headers, types and helpers corrected, retry each function still in
`config/fakematch_budget.txt` and each `FAKEMATCH_ASM_NAME` view:

1. Write it in ordinary C. `tools/cc1probe.sh` and
   [the matching levers](matching-levers.md) are the tools.
2. If it does not match, move it to `NON_MATCHING`, without the macros in the
   draft.

When the budget file is empty and no ABI view remains, delete the
`FAKEMATCH_ASM_*` macros from `include/common.h`, make
`tools/check_inline_asm.py` reject the names outright, and remove the
localized-constraint and ABI-view allowances from `docs/CONTRIBUTING.md`.

## Running the lanes

- Each lane runs in its own worktree and merges to `main`, and claims its
  header or units in the claims thread before it starts.
- Every lane finishes with `ninja` byte-identical, `check_unit.py` clean on
  each touched unit, `tools/check_nonmatching.py` and the `tools/test_*.py`
  suite. A function moved to `NON_MATCHING` lowers bytes matched; that is
  expected and is reported in the lane's summary.
