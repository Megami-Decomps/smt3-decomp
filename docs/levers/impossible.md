# Functions that cannot be written in C


`fldSetTerminalState` branches into `fldSetTerminalIndex` across the symbol
boundary and computes a value in the delay slot that the second function uses
without setting. The second has a register live on entry, so no per-function
compile can produce either. They are one cross-jumping routine the IDB has
split into two symbols; see [TU recovery](tu-recovery.md).

Four other recorded compiler or source-contract blockers:

- `nbInitPlayer` needs three separate symbols at `test_skilllist`, `+0xF0`
  and `+0x100`. gcc 2.96 folds anything derived from one symbol into a base
  plus adds, so this is a data split, not a source change.
- `nbLoadMotionByIndex` in `newbattle/nbSound.c` loses its duplicated arithmetic
  tail between stock `25.sched2` and `27.jump2`; neither the ordinary draft nor
  the tested live-id constraint matches. See
  [the qualified owner findings](../matching/newbattle/nbSound.md).
- A call with no argument to a function the unit defines with a prototype,
  as `Hatudo` and `nbE915_Test` do to `nbGetEventForm`. **There is a way out
  when the definition precedes the bare call**: define the callee old-style,
  `s32 f(id) s32 id; { ... }`, which accepts any arity and matched both the
  caller and the callee in `code_001FAE80`'s `shpItemIsUnlocked`. An
  unprototyped `extern T f();` works instead when the callers sit above the
  definition, and also when the definition is parked behind
  `#ifdef NON_MATCHING`: `code_0022C578` declares
  `extern cmpPanelEff_t *cmpAllocPanelEffWork();` so the bare call in
  `cmpStartProcessPanelEff` keeps matching whichever side of the guard is
  compiled, with the draft written old-style. An ANSI `(s32 value)` prototype
  there makes the caller set up `$4` and breaks it. Try both before treating
  this as impossible.
- `nbMakaDispOn` needs `GetMakaProcessData` to take an argument, as the HD
  reconstruction shows, but it is defined `(void)` in this unit. This is
  *not* in general a blocker: adding the parameter to the definition costs
  nothing, since an unused parameter emits no instructions.
  `interface/frFont`'s `frGetYShiftLev` is defined `s32 frGetYShiftLev(void)`
  and matches, and giving it the two parameters `frSetFont` passes and it
  ignores left it byte-exact while letting `frSetFont` compile at all. Check
  that the callee still matches with the parameters added before concluding
  anything.

Two in `code_001FAE80` are blocked by the machine and the split rather than
by C:

- `func_00213DF0` uses `mult1`, the EE's second multiply pipe, in a way no C
  expression reaches. `mult1` on its own is not a reason to skip a function:
  ee-gcc 2.96's scheduler puts independent multiplies on the second pipe from
  ordinary C, and the `fldSkyDrawFilter` draft reproduces sixteen interleaved
  `mult`/`mult1` pairs from plain `v * gFilterAlpha / 128` expressions.
- `fclDrawSpriteEx`'s split assembly holds two symbols, so writing C for one
  would drop the other's bytes. That is a boundary problem, not a matching
  one.

`sdf/sdfDev9`'s `sdfZeroMem` is a hand-written quadword clear. Its body carries
`neg $2, $3`, `add $2, $2, $3` and `addi $3, $3, -0x8`, and cc1 only ever emits
`subu`, `addu` and `addiu`. It also jumps into the middle of an eight-`sq`
unrolled block through `jr $2` on a computed label address, which no C
construct reaches.

### Recovered: press camera initialization

The generated PS2 analysis split `nbCameraPressProcessInit` at the
`nbCameraPressStart` label. Retail's only transfer to that label is the
conditional branch at `0x1BA7DC`. No caller or address reference identifies a
separate entry, and the [pinned HD body witness](https://github.com/smt-ret/smt3-reconstructed-sources/blob/a03e0353e335f94a74985477d87df4b24aa331cd/src/nbCameraPress.c#L28-L49)
has both arms in its single initialization routine. The PS2 extent is
`[0x1BA7D8, 0x1BA808)`, including the alignment word between the two arms.
The former entry is retained in the split metadata as a local branch label.

The ordinary-C early return reproduces all twelve words. A nonzero through
flag clears Run and Through and sets the frame to 100; otherwise the frame is
cleared before Run is set. This recovers one contiguous routine, not two
matches. The following function remains at `0x1BA808`.

Two more are epilogue-only symbols, which makes the function above each of them
unwritable too until the split is corrected:

- `sdf/sdfPrint`'s `sdf_2BD3E8` is three instructions, `ld $31, 0x70($29)`,
  `jr $31`, `addiu $29, $29, 0x80`, with no prologue. It is the epilogue of
  `sdfPrintRpcThread` directly above it, whose own 0x50 bytes end on
  `jal sceSifRpcLoop` and its delay slot and whose frame is exactly 0x80 with
  `$31` at 0x70. One C function covers both symbols' bytes, so neither can be
  written while the boundary stands.
- `sdf/sdfTmx`'s `sdf_2C7BC4` is the same thing for
  `SdfFileRpcServerThreadProc`: `ld $16/$17/$18/$31` at 0xB0, 0xB8, 0xC0, 0xC8
  and `addiu $29, $29, 0xD0`, matching that function's prologue exactly.

Both are `docs/tu-recovery.md` work, not matching work: drop the epilogue symbol
from the split and the function above it compiles as one piece.

### Corrected: ordinary casts can produce CVT.W.S

The earlier claim that `ee-gcc2.96` cannot select retail `cvt.w.s` from an
ordinary C cast was incorrect for the pinned toolchain. Signed, unsigned,
scaled and squared float-to-integer cast probes through `tools/cc.sh` emit
`cvt.w.s` in the compiler's own assembly, outside inline-asm blocks. The
assembled words have COP1 single format and function 0x24. The configured
assembler keeps an explicit `trunc.w.s` distinct, with function 0x0D.

Do not infer an opcode mismatch from a disassembler mnemonic alone:
`mips-ps2-decompals-objdump` labels these function-0x24 words `trunc.w.s`.
Check the raw instruction bits. `tools/test_ee_codegen.py` checks the cast
probes directly in the compiled ELF, without depending on register choices
or that disassembler's spelling.

The ordinary cast in `fclDrawPanelType0` and all four casts in the current
`nbFindTobiwarpLabel` draft already emit the native word `0x46000064`.
The latter remains 788/926 words at 3704 bytes, with its first current
same-offset difference at +0x3AC; no conversion-opcode repair is needed.
Historical `fcvtws` helper experiments regressed scheduling by 82 words
(volatile) or 63 words (non-volatile), but those observations do not establish
that the helper is required. The remaining allocation/scheduling differences
and inherited volatile-loop caveat still apply. This corrects the diagnosis;
it does not promote either guarded function or earn matching credit.

## Written in assembly, and reachable only through an asm macro

ee-gcc 2.96 materialises a small constant with `addiu`, never `addi`, so an
`addi rd, $0, imm` in a body means the retail source was assembly, not C. The
split asm already marks each one `/* handwritten instruction */`. Re-derive the
list with:

    grep -rlE '\*/\s+(addi|subi) ' asm/smt3/nonmatchings/

21 functions, 3864 bytes. Nineteen are the `corePkt*` VU1 packet builders in
`sdf/sdfVu1`, which hand-assemble the DMA tags they emit.

**These are not impossible, and they belong on the worklist rather than this
page.** cc1 will never select the instruction from C, but `include/ps2asm.h`
exists precisely to emit instructions cc1 never selects, and every VU0 and MMI
match in the tree already works that way. The matched movie frame constructor
now contains the shared SDK bit-length `addi` operation twice; its presence is
not a reason to classify the surrounding body as handwritten.

What it takes: one macro per concrete operation, opcode and registers literal
in the body, parameters bound through operand constraints. No macro parameter
may form any part of an instruction, so a reusable `ADDI(rd, imm)` is not
allowed; the macro has to name the one operation it performs, as
`PS2_STORE_ZERO_QUAD` does. A function whose body is otherwise ordinary C with
one such macro at the right point is a normal match.

The 21 split into two kinds, and the batch has now been worked through.

**The macro technique works.** `PS2_WORD_BIT_LENGTH` in `include/ps2asm.h`
emits retail's four-instruction `plzcw`/`andi`/`addi`/`subu` idiom exactly, in
retail's order, with the right register roles, at the point in the body the C
puts it, and does so in two different functions. `addi` is not a reason to
skip anything. What it costs is the schedule: cc1 models the block as one insn
with unit latency. See [asm-macros.md](asm-macros.md).

**Of the five with a frame, only two are compiled-looking bodies.** The "two
bad instructions out of dozens" count undercounts the other three, because the
instructions cc1 cannot select are not only `addi`:

| function | what it really is |
|---|---|
| `sdfTexSetPacket` | ordinary C plus the bit-length idiom. Draft at the exact size and dataflow, 15 of 90 words; the residual is the opening schedule, measured with a sched trace in [../matching/sdf/sdfTex.md](../matching/sdf/sdfTex.md) |
| `release_movieobj2` | **matched.** Ordinary C plus the idiom twice; see [../movie-frame-matching.md](../movie-frame-matching.md). The row is kept because this page is what the `addi` grep points at. |
| `corePktVu0Run` | assembly throughout: `ctc2`, `vlqi`, `vilwr`, `cfc2`, `pextlb`, and a poll loop on the VIF1 and DMA status registers at 0x10008000 and 0x10003800. The frame exists because it needs `$16`-`$18`, not because it was compiled. |
| `corePktEmitRefMapPass` | assembly throughout: a dozen VU0 macro-mode ops on vf24-vf26 and vf10, two `pextlb`/`pextlh`/`vitof0` colour unpacks, and a tail `j corePktEmitTexTrisCtx2`. The frame is for the `jal corePktLerpUVColorChain`. |
| `sdfZeroMem` | a computed `jr` into an unrolled `sq` block, as above. |

**The other sixteen are frameless leaf routines**, `corePktLoadVerts` and the
fifteen beside it. Every one now carries a C reference implementation behind
`#ifdef NON_MATCHING` recording the record layout, the stream strides and the
alignment reasons, with no word count because there is nothing to be close to:
[../matching/sdf/sdfVu1.md](../matching/sdf/sdfVu1.md). One of them,
`corePktSkinVertFirst`, turns out to carry a register slip in retail: it
branches on the destination pointer instead of the count and stores through
the weight pointer instead of the destination.
