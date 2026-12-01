# Matching notes: effect/effPCPBoss

## effPCPBossKAGUThunderboltCopy (effect/effPCPBoss, 176 bytes)

21 of 44 words match, at the exact 176-byte size.

Register allocation. Retail keeps the source work in `$17` and the new work in
`$16`; the draft has them the other way round, which touches every instruction
that names either. The three sibling copies in the same unit
(`effPCPBossDengekiCopy`, `effPCPBossKAGUAttackCopy`,
`effPCPBossKAGU2AttackCopy`) match with the identical statement shape and the
opposite assignment, so the trigger is the extra `effPCPCrackCopy` call rather
than the body. The leftover two words are a rotation of the `src->bed` load
against the `1.0f` materialisation.

Ruled out: the `effPCPCrackCopy` result stored directly against held in a
named local; reading `src->bed` before the crack copy instead of after;
storing `work->crack` before `work->bed` instead of after.

## effPCP_BED_Create (effect/effPCPBoss, 0x100)

**Matched: all 64 words / 256 native bytes at 0x001A0C90.**
Use a short integer binding for the initial work color and separate
short floating-point bindings for the actual 1.0 and 100.0 placement
values. The work color ends at its initial store, before either VU
identity write. The placement values end at their payload stores before
either create call. The second color is the same literal, as in retail;
the VU writes touch only the matrix and position and cannot change the
work color. No empty operands are needed.

The earlier draft used 252 bytes and did not match.

Retail materialises `0x80808080` twice: once as `lui`/`ori` before the parameter
copy for `work->color`, and again for `place.color`, with the second `ori`
filling the guard's delay slot. ee-gcc commons the two into one pseudo in every
shape tried, and the shared pseudo then survives the two VU0 identity macros in
a register the head does not use, which rotates the whole function.

`place.color = work->color` is what pins down the rest: it kills the colour
pseudo at the `work->color` store, and the head then comes out exact, including
retail's `$2`/`$3`/`$4` in the 12-byte parameter copy and the `addiu $6, $18,
0x40` ahead of the colour store. Only the guarded arm is left, where retail's
`lui`/`ori` pair is one `lw` in the draft and everything after it shifts by a
word. That diagnostic isolated the second materialization; the matching
shape above retains the two independent literal uses.

Ruled out for the duplicated constant: the literal in a `u32` local, assigned
at the top of the function, before the two VU0 macros, between them, before the
`if`, at the end of the payload block, inside the guarded block, and on the
declaration (all eight land back on 41 of 62, so the local is CSE'd into the
same pseudo); the `work->color` store in all four positions around the copy and
the macros; the two identity macros in both orders; `place` and `bed` declared
in the guarded block; an early `return work` in place of the `if`;
`SDF_VU0_STOREIDENTITY(work->matrix)` instead of `SDF_VU0_STOREIDENTITY(work)`;
`sizeof` for the allocation size; and the parameter copy as `memcpy`.

Worth knowing: the five sibling `Create` routines in this unit that set both a
work colour and a placement colour all match with one shared constant, so
whatever forces the second materialisation here is local to this function, not
the family.

## effPCPDANTE_ShowTime_Draw (effect/effPCPBoss, 300 bytes)

75 of 75 words match at the native 300-byte size. One localized first-call
argument binding closes the previous four-word scheduling residual; no empty
assembly template or handwritten instruction is added.

An ordinary `f32 rate = 0.45f` has two real consumers: the first flash's X
scale and the second flash's Y scale. Within a nested block containing only
the first call, initialized `scaleX` is bound to its actual argument register
`$f12`. The block ends immediately after that call. Qualified life RTL marks
`$f12` dead at the call; no bound value is relied on after a caller clobber.
The separate ordinary rate remains live for the second call in saved `$f20`.
This is a target-specific reconstruction aid, not original-source evidence.

Removing only the binding from the same nested source restores 71/75 words
at 300 bytes. The first `mov.s $f12, $f20` then occurs three slots too late,
rotating the four words beginning at `+0x34`. The bound form places it after
the two color high-half loads, as native does. Binding an isolated literal
without the real shared rate loses the saved literal/register arrangement;
additional live-operand controls do not improve it. No broader scheduler
rule or unobserved internal decision is inferred from these controls.

The three existing `.lit4` entries at `D_0054C9D0`, `D_0054C9D4` and
`D_0054C9D8` retain exact bits `0x3EE66666`, `0x3EB33333` and `0x3F0CCCCC`.
They are the compiler's existing 0.45f, 0.35f and 0.55f representations,
including the non-nearest 0.55f encoding. The shared 0.45f still has one pool
entry. No literal ownership, numeric conversion or memory width changes.

The truthful Bingo-draw declaration makes its existing void provider visible
when this caller is enabled. The flash provider stores scale arguments from
`$f12`/`$f13` into offsets `+0x28`/`+0x2C` of the existing 0x38-byte state.
All arguments, calls, frame snapshot, draw thresholds and final frame reload
remain native. This does not claim arbitrary callback behavior or new
concurrent-memory guarantees.

Independent review verifies the initialized argument lifetime, provider ABI,
retail literals and reduced control. Strict production, `SKIP_ASM`, and
`NON_MATCHING` plus `SKIP_ASM` builds pass. Complete ordinary/plain/dumped
assembly and allocated-section/header/data, non-file symbol and relocation
contracts agree in every mode; the ordinary control is separately qualified.
The complete owner and data check gives 159 match, 0 differ, preserving all
158 prior matches. Full retail checksum, generated-source, regression and
report checks accompany the landing. Exactly one game function and 300 bytes
are added.

## effPCPBossMETATOBeamDraw (effect/effPCPBoss, 0x25C)

**Matched: all 151 words / 604 native bytes at 0x0019E518.**
Carry the two unchanged interpolation bit patterns in ordinary `u64` EE
general-register values. The existing VU transfer copies the low 32-bit lane
used for interpolation, so the wider carrier does not change either factor or
the arithmetic. No new operand, binding, load, or effect is required. Using a
32-bit carrier for either value alone loses exactness at the same native size.

The earlier seven differences concerned where the two interpolation factors
finished being built. Retail materialises both
`0x3EA8F5C2` and `0x3F28F5C2` with `lui`/`ori` pairs before the
`effColorBlend` argument setup, so the `and $4, $5, $4` lands in the call's
delay slot; the draft's scheduler sinks `lui $20` and both `ori`s past the
`jal`, which rotates seven words. Everything else is exact.

Two facts carried this one most of the way, both reusable:

- The lerp factors are locals holding the binary32 bits, assigned
  just before the `effColorBlend` call. Written as literals inside
  `SDF_VU0_INTERPOLATE` in the loop body, gcc hoists the materialisation into
  the loop preheader and the whole saved-register assignment rotates by one
  (`work` takes `$18` where retail uses `$19`): that costs 30 words rather than
  7. `PS2_FLOAT_BITS` cannot be the source shape here, since retail has no
  `mtc1`/`mfc1` pair for either factor.
- `found` has to be declared after every other local. It is spilled in this
  function, and with `found` declared next to `model` it takes the lower of the
  two spill slots (`0x10`) where retail gives that slot to `limit`.

Ruled out for the seven words: both assignment orders of the two factors; the
assignments before the `frame < limit` guard, before the fade if-chain, between
the blend and the loop, and split either side of the call (the three early
positions are far worse, 88 to 96 words, because the factors then occupy
registers the fade chain needs); and `found` declared first rather than last.

## effPCPDANTE_Damage_Create (effect/effPCPBoss, 360 bytes)

90 of 90 words match in ordinary C at the native 360-byte size. The
legacy register binding is gone; this is not additional matching credit.

The shuffle now reuses the ordinary `u32 delay` local for the held byte:
the formation-delay accumulation is already finished before the first RNG
call. After each pair of calls, the unsigned-byte load overwrites that local;
only the next byte store consumes it. This reproduces native `$19` in both
phases without the former explicit register binding. Using a separate ordinary
held byte still emits 73 of 90 native words. Reusing the real local preserves
the complete stock owner and exact retail image.

Count remains an ordinary `u32` local with real increment, range and multiply
consumers. Its native `$21` home spans both RNG calls, and the live swap bound
naturally occupies `$20` once the parameter pointer is dead.

An ordinary `u32 shiftBase = 1u` value, assigned after count initialization and
before slot formation, supplies the actual mask-shift operand. It preserves
defined unsigned shifting for all 32 iterations, including bit 31. Actual RTL
shows its definition before slot formation throughout loop optimization and
scheduling. The prior literal was introduced inside the loop then hoisted
after slot formation, leaving the two setup instructions reversed.

The local delay accumulator is `u32`, while the parameter record's signed
`wait` field is unchanged. This reproduces native `addu` modulo-32-bit
accumulation and low-byte `sb` storage for every signed wait value, without
assuming a parameter range that would prevent signed overflow. The correction
leaves all allocated and relocation section bytes identical to the signed
control. Count is at most 32; its doubled swap bound is at most 64. No RNG is
called when count is zero; otherwise native unsigned remainder yields indexes
below count, within the 32-byte delay array. Equal indexes are safe.

Qualified plain/`-da` assembly and allocated/relocation sections agree. The
complete owner checks at 158 match / 0 differ; no ABI, layout, access width,
call sequence or extra consumer is introduced.

Earlier negative controls explain the formerly bound form: count-only reached
83/90; held with nonvolatile empty `+r` reached 85/90 but reordered three loop
instructions; volatile reached 76/90. Removing the empty asm while retaining
the held declaration reached 88/90, leaving only setup order. The ordinary
shift-base local closed those last two words. Final necessity ablations with
unsigned delay and shiftBase found both bindings removed at 73/90, count-only
at 85/90, and held-only at 90/90; the redundant count binding was therefore
removed. Earlier declaration permutations,
changed count/index types, `count + count`, merged conditions, parameter-copy
forms, array-index formation walking, and a held `s32` did not close the match.
The initial delay assignment before setup calls and formation-pointer increment
remain important native source shapes.

## effPCPBossBUNSINDrawPoly2 (effect/effPCPBoss, 468 bytes)

Matched. One local quad holds the four transformed positions and four
consecutive s/t pairs. The packet builder consumes the flat view of the same
eight floats. A localized operand on the first vertex's actual x storage
preserves its placement before the VU0 vector load without adding an
instruction. The VU0 transforms and the packet-builder/link calls retain
their native order. No host tick logic changed.

### Earlier guarded reconstruction

108 of 117 words match, at the exact 468-byte size.

Scheduling inside one basic block. Retail emits the eight stores that set up
the primitive block and the first quad vertex in source order: `uv[7]`,
`positions`, the two negated half-extents, `colors`, then `uv[2]`, `uv[5]`,
`uv[6]`. The draft pulls `colors` and `uv[6]` to the front of that run and
pushes `uv[7]` and `positions` behind the two vertex stores, which also rotates
the three small constants (`&uv`, `2`, `4`) that feed them.

The rest is exact, including `SDF_VU0_LOADIDENTITY` followed by
`VU0_ADD_VF31_VF10_XYZ` for the translation, the four `SDF_VU0_APPLYMATRIX`
vertices each with its own address computation for the load and the store, and
`sdfDrawTagLink(tag, (u32)effPkt3DPrimMakePoly(&effPCPBossWork))`.

One fact got it to nine words and is worth keeping: the two half-extent
multiplies have to be written second argument first (`width = width * 0.5f`
before `height = height * 0.5f` reads backwards but is what puts retail's
`mul.s $f21` ahead of `mul.s $f20`). The other order is six words worse and
flips which negation reaches `x`.

Ruled out: `colors` moved to the front and the back of the run; `uv[6]` beside
`uv[7]`; the four zero `uv` stores hoisted to the front; `vertexCount` and
`primCount` in both orders against `uvs`; the vertex `z`/`w` stores before
`x`/`y`; `uv` as `f32[4][2]`; the points as `f32[4][4]`; `uv` declared before
the points (73 words, it takes `0($29)`); and the whole primitive block written
through a local `effPCPBossWork_t *`, which is far worse because the pointer
then comes from a pseudo rather than a `%hi`/`%lo` pair.

## effPCPBossKAGUInvokeDraw (effect/effPCPBoss, 0x2E0)

181 of 184 words match at the exact 736-byte size; first difference +0x1A4.
The normal build retains the assembly fallback. The guarded body scans for
an eligible invoke model, preserves the signed lifetime/fade calculation,
captures marks 20 through 27 and center mark 0, and updates six nine-point
poly lists for each requested group. Each group repeats the same six direction
templates. The fourth direction component is an additive radius offset; the
VU operation multiplies W by zero before scaling and adding the center.

The structured parameter view preserves the original 0x3C0-byte region: 54
four-float direction records, the existing 0x54-byte thunder header, then
limit/fade-in/fade-out words at +0x3B4/+0x3B8/+0x3BC. The raw byte member
remains available to the matched constructor. Output slots start at +0x3C4;
handles are reloaded before parameter lookup, color update, and drawing.

Only address expressions remain different: the draft copies the center's
already-computed stack address into the loop pointer, where native computes
it again from SP. Its output-slot cursor starts at the work base and adds
0x3C4; native starts four bytes later and adds 0x3C0. Both yield the same
addresses. Separating the center from the eight mark vectors does not change
these choices; moving the slot increment before the callbacks grows the
body and spills the count. No biased pointer or artificial clobber is used
to force the native forms. The unresolved question is the ordinary source
lifetime that produces those two address materializations.

The shared unsigned loop index is live in two disjoint phases: capturing eight
marks, then traversing the requested groups. Qualified compiler tracing
(`cc1probe.sh --cflag -DNON_MATCHING --alloc --sched --no-dumps`) verifies
ordinary/probed parity. Pseudo 97 supplies the mark bound 8 (UID 242), resets
at UID 541, then supplies the group bound (UID 324). Global allocation combines
16 references, live length 114 and four crossed calls (priority 5614), assigning
it `$19`. Independent review confirms that each phase defines the value before
use, the type is truthful, and no address escapes or artificial uses are added.

## effPCPBossONGYDraw (effect/effPCPBoss, 0x598)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 35 of 358 words differ. The notes below describe the constrained
version.

All 358 instruction words match at 1432 bytes. The complete owner, including
the existing BED and METATO paths and owned data, remains exact.

This effect uses a formation pointer, material pointer, floating angle and
signed frame counter. Position and rotation come from the formation; the
actor supplies the motion number and controller frame. Preserve model and
texture reloads across the native callbacks, both position snapshots and
the scale vector's zero fourth lane. Model-texture rendering precedes the
twelve-frame ribbon limit. Only the packet path increments the frame.

The 300 iterations each emit four transformed vertices, four UV pairs and
four colors. Reset all three array cursors after linking a full packet of
32 vertices and 16 primitives. The final 16 vertices form eight primitives.
File the tag through ordering-table entry 43, then increment the live frame
after that callback. Keep the constructor-owned descriptor fields at 4 and
0xC intact. The float literals `0.043633227f` and `0.0033333333f` give
native words `0x3D32B8C1` and `0x3B5A740D` with this compiler.

The remaining scheduling mismatch in the earlier draft was two disjoint
descriptor stores on opposite sides of the phase conversion branch. Writing
the actual vertex-count halfword last in C moves the descriptor address's last
source use from the colors store to the count store. The original compiler's
first scheduler then no longer favors the color store on register pressure.
The count still stores early in retail order, and the UV store and colors
branch-delay store both become exact. No call or observer intervenes between
the stores. The initialized UV step also precedes the vertical step in the
loop's setup, recovering the native floating-point preheader.

The localized constraints apply only to the real descriptor, polygon count,
float phases and outgoing render arguments. The empty operand in the loop
names the real angle and UV memory handoff; it emits no instruction and is
not a general memory barrier. These constraints recover register lifetimes
without claiming the original source spelling.

## effPCPBossKAGU2AttackDraw (effect/effPCPBoss, 0x424)

265 of 265 words match at 1060 bytes in ordinary C. The signed bounded search
keeps distinct current/found pointers and a fallback-only NULL return; the
direct skill path bypasses that guard. Frame/duration/fade snapshots precede
blend, while count/randomness follow the real VU endpoint store. Actual aligned
place/marks/center/end objects explain the native 0x110 frame without padding.
Existing VU helpers hand produced vf10 values to real scratch immediately,
then read XYZ for accumulation. Real lists remain 16 slots, four entries per
group, with marks 1/2/4/5 and angles zero/positive/negative/zero. No new clamp,
consumer or type recovery is claimed. List pointers and BED/frame fields
retain their actual callback reloads and native increment timing.

Independent BED payload stores before SetParams recover native scheduling
without barriers or constraints. Qualified **pre-scheduler** regmove has
field9 UID772 carrying the actual base's REG_DEAD274; field8 UID767 does not.
Sched1 moves field9 before fields7/10/XYZ/color, then zeros4/5/6, field8 and
zero3. Its **post-scheduler** death marker transfers to later field8: that
output annotation is not evidence that field8 was the dying input use.
Complete-owner plain/dump normalized assembly, allocated-section contracts,
relocations and function inventory agree, independently checked. This records
observed scheduling, not an unseen comparator rule or original source spelling.

Independent verification gives 155 match, 0 differ, preserving all peers and
owned data; the first KAGU remained unchanged at this source. Retail checksum,
427 tests, 147 guarded owners / 545 drafts, seven IRX owners and report gates
passed. Source `910bd87f2ed6d9271eaa2794aaa67076ef33c3c4` has green exact-source CI
[41082732651](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41082732651).

## effPCPBossKAGUAttackDraw (effect/effPCPBoss, 0x35C)

215 of 215 words match at 860 bytes. Two explicit local `$22` bindings are
SMT3 reconstruction aids on **nonoverlapping real lifetimes**, not historical
source evidence. Fallback found initializes NULL, receives only an actual
matching formation and feeds the NULL/early-return guard; the direct path
bypasses it. Qualified life RTL marks that hard-register value dead at the
guard. Only later does groupIndex initialize zero for its genuine outer-loop
comparison, addressing and increment. Both use ABI-preserved callee-saved
storage across actual callbacks; prologue/epilogue save and restore `$22`.
No live caller-clobbered binding, overlap, fake consumer, artificial lifetime
or instruction-emitting scalar asm is introduced. Existing VU helpers are
actual hardware handoffs, not part of this allocation allowance.

Unsigned i genuinely indexes eight marks, dies at that phase's exit, then
reinitializes for each eight-polygon loop with the native index-6 exclusion.
Qualified life/global-allocation observations establish the disjoint consumers
and final pseudo93-to-hard19 allocation. The later group loop and actual
linear-list index retain independent unsigned increments in cursor order.
No phase value leaks across reset; no extra memory operation or callback is
added. Real eight-entry groups, 32 slots, fallback domain, BED stores and VU
scratch remain unchanged, without fabricated bounds or padding.

Controls isolate the dependency: fallback binding plus faithful BED order
reaches 197/215 words, the disjoint group binding 203/215, genuine index reuse
210/215, and native independent cursor increment order completes the match.
A broad work-pointer binding disrupted induction and was rejected. Final merged
owner plain/dump assembly, allocated sections, relocation contracts and complete
function inventory pass independent parity; KAGU2's body is unchanged. The
older first-only study owner contained a stale sibling and is not the final
owner acceptance evidence. No unobserved allocator comparator is claimed.

Independent final verification gives 156 match, 0 differ, including owned data.
Retail checksum, 427 tests, 147 guarded owners / 544 drafts, seven IRX owners
and report gates passed for source `cd029e510e43fd3259bbd3d6fc9989b28e655100`.
Exact-source CI
[41083876389](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41083876389)
attempt 1 completed successfully, with every actual step passing and none skipped.

## effPCPDANTE_ShowTime_ShowTime_Draw (effect/effPCPBoss, 0x358)

214 of 214 words match at 856 bytes. The first fade quotient is assigned to
the existing real `f32 rate` scalar before its color expression. Later phases
assign that same scalar before their existing scale/color consumers. There
is no new entry initialization, artificial consumer, constraint, register
binding, helper or provider change.

The first quotient is consumed by the actual alpha calculation and is not
carried into a later phase. Existing unsigned frame-window tests, floating
operation order, alpha-mode changes and sprite calls remain intact. Every
later rate use follows its own assignment. The texture/frame snapshots and
the final fresh frame load with unsigned increment are unchanged. No callback
observation or memory access is added by naming the quotient.

Qualified expansion records the baseline first quotient in temporary SF
pseudo93, while the candidate writes the same division into the existing
rate variable, SF pseudo89. Its real color subtraction carries REG_DEAD;
later phases define fresh values before their own consumers. Post-global
allocation places the candidate quotient in f21, with native division
`div.s f21,f2,f1`, rather than the baseline's f1. This establishes the actual
shared pseudo and allocation outcome, not an unobserved allocator tie-break
rule or original-source spelling.

Independent semantic review and canonical complete-owner checking give
157 match, 0 differ, preserving all 156 peers and owned data. Independently
verified complete-owner plain/dump assembly and allocated-section, relocation
and function contracts agree for both baseline and candidate, covering
157 functions and seven contracts in each pair.

Final local gates pass the retail checksum, 26 tooling test files / 427 cases,
all 147 guarded owners / 532 drafts with stable source/compiler inputs,
seven IRX owners, and reconciled production reports.

Source commit `21fd7386d3f34b42d9269dd681bb8a467cf67f2a` passed exact-source
hosted CI [41114522908](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41114522908),
attempt 1, including build and Pages deployment.

## dds3EffectBlurDrawQuad (effect/effPCPBoss, 640 bytes)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 55 of 160 words differ. The notes below describe the constrained
version.

160 of 160 words match at the native 640-byte size. The four corner
coordinates each contribute one normalized UV value to two vertices. Assign
the computed values directly to their first packet members, then copy those
members into their paired stores. This ordinary C shape comes from DDS1
`effBuildBlurTransformedQuad` at `0x186048` and DDS2's twin at `0x18DC80`.
Only the pixel-coordinate arm applies to SMT3; do not import the later
fixed-point branch or either game's independent camera-scale placement.
ee-gcc forwards these member values without extra loads. This restores the
native save, depth, and center-add schedule without an empty asm or
volatile packet field.

The signed corner-to-UV conversions and independent integer coordinate
shifts retain their widths. Center X shares the UV normalization factor;
center Y uses its separate factor. The narrowed register bindings carry
only real intermediate center inputs, their biases and the translated
values before the trig calls, and the two normalized centers across them.
The compiler places the ordinary scale snapshot in a third saved FPR.
Scale is captured before
cosine, the angle is read again for sine, and vertex UVs are reloaded after
both calls. Rotation keeps the native multiply/add/subtract order and writes
the fourth T before its S. Whole owner: 166 matches, zero differences.

## effPCPScreenCrackModelCopy (effect/effPCPBoss, 72 bytes)

18 of 18 words match in the preserved `NON_MATCHING` diagnostic, but that
uninitialized-local C is unsafe and is **not** accepted as a semantic match.
The ordinary build selects assembly. This corrects game-source coverage by
one function / 72 bytes; it is not a new match.

Retail `0x19E860..0x19E8A8` saves incoming `s1` but does not initialize it before
`jal effPCPScreenCrackModelCreate` at `0x19E878`: the delay slot at `0x19E87C`
is `move a0,s1`. The actual `hData` argument was preserved in `s0` at
`0x19E86C`. Only after Create returns is `s1` assigned the allocated work
pointer, at `0x19E888`. Create dereferences its first argument at `0x19E7C4`
and stores that first word into the new object's `param` at `0x19E7D4`.
Passing `hData` instead would change the native memory read and value; passing
NULL, substituting a constant, or inventing a formal hidden argument is not
a valid reconstruction either.

The observed normal dispatch route explains the caller-register dependency,
not a portable C contract. The callback pointer is at `0x31EEEC`, offset
`0x0C` in `effPCPScreenCrackModelTable` (`0x31EEE0`), which is category 98 of
the 40-byte `EffectPCPFuncTable` entries starting at `0x31DF90`.
`dds3EffectPCPCopy` keeps the source PCP wrapper in `s1` at `0x176040`, then
calls its copy callback at `0x1760B8` with `a0 = wrapper->pHandle` in the
`0x1760BC` delay slot. **Through this route**, Create therefore reads the
wrapper's category word (98), not `hData->param`. This observation does not
claim that every possible caller supplies that register value or that `s1`
is an ABI argument. The family Draw/SetColor methods do not consume `param`,
but that does not justify deleting or changing the native read.

The historical C body remains guarded only to document how the pinned
compiler reproduced this native defect. A fresh complete-owner check before
guarding reported 158 matches / 0 differences, including these 72 bytes;
that byte comparison alone did not establish defined C behavior. No truthful
initialized-input correction was supported by the native evidence, and no
such behavioral repair was adopted. The provider, callback table, signatures
and data layout are unchanged.

## effPCPDANTE_ShowTime_Bingo_Draw (effect/effPCPBoss, 0x370)

220 of 220 instruction words match at 880 bytes. The complete owner checks
165 match, 0 differ. The entry phase draws on frames 0 through 20, with an
extra overlay on frame 10. The hold and glow phases both use ages 0 through
16 measured from frame 10. The independent exit phase runs on frames 27
through 47. Snapshot the starting frame for phase selection, reload the
texture handle for every sprite, and increment the live frame after the last
callback with the native wrapping behavior.

The signed X scratch is reused after entry for the actual wrapping hold and
glow age. An empty constraint names that age before the exit subtraction so
the glow test is computed separately from the earlier hold test. Stock RTL
and final assembly show the duplicate glow comparison filling the exit
branch's annulled delay slot rather than using a cached predicate. The exit
uses the live rate scalar for its own fade. The age square is signed and
bounded by the exit guard. No register binding, fabricated state or emitted
instruction is used. The source and its stock dump build have the same
complete owner assembly, allocated sections, symbols and relocation records.

Independent optimized and ASan/UBSan actual-body fixtures each pass 139,266
cases, checking callback order and mutation, sprite coordinates, packed
colors, scale bits and the final frame reload. Native matching qualifies the
EE floating-point output; the host fixtures separately test the C phases.

### Historical guarded controls (before the match)

At base ebdef479fa77eb5b66a40f1cd070e506b178d041, the unsigned draft emits
876 bytes, with 107 matching / 112 differing prefix words and 4 uncovered bytes.
All 157 existing exact owner functions remain exact in every control below.

A signed frame snapshot with unsigned entry guard, signed inner comparison,
and absolute hold 10..26 still caches the hold/glow predicate when unsigned
age is computed before hold: 876 bytes, 108 / 111 prefix words, 4 uncovered.
Moving the real unsigned age derivation to glow, following matched
AreYouReady, preserves the separate native comparisons but emits 884 bytes:
102 / 118 native-prefix words and 4 excess bytes. No source rewrite is retained.

Qualified stock compiler stages identify the dependency. In the baseline,
CSE UIDs 228/404 compare age pseudo 86; GCSE replaces 404 with a copy of the
first predicate. With late age, GCSE retains distinct UIDs 227/406 on
temporary 124 and age 86. Full-owner plain/-da assembly, allocated sections,
symbols and relocation contracts agree for each source. These are unhooked
stage observations, not GDB decision traces or recovered source spelling.

A separate real phase-reuse diagnostic consumes the original frame before
redefining pseudo 85 as the wrapping exit age at UID 292, with independent
age 86. Baseline instead copies exit temporary 133 to variable 135 at UID 298;
its last original-frame consumer is exit subtraction UID 290. The reuse
control emits 876 bytes, 111 / 108 prefix words, 4 uncovered. CSE still has hold
UID 227 and glow UID 403; PRE in 08.gcse explicitly marks 403/expression 17
redundant in block 19 and creates 606 copying the earlier predicate to 207.
GCSE copy propagation replaces 207 with 125 at 403. This demonstrably caches
the predicate again. Shared pseudo ownership is established, but no exact
solution is established; no register or float grid was attempted.

Unsigned wrapping subtraction, signed interpretation, all four independent
guards, frame 10 overlap, native float conversion paths, callback ordering,
texture reloads and final fresh-frame wrapping increment are preserved.
nbPnl_rsetAlpha may call ot->regFunc, so purity is not assumed. 402,048
host differential executions, with callbacks mutating frame and texture,
test source-transformation equivalence only. They do not execute or prove
the native PS2 routine or its floating-point rounding behavior.

At the investigation baseline, inherited strict production and SKIP_ASM
diagnostics were unchanged:
effPCPBossBUNSINDraw is implicitly declared at 1626, and
effPCPDANTE_Thunder_Draw at 3954; at 3983 the latter additionally conflicts
with its earlier implicit int return. BUNSINDraw's real definition at 1473
is under NON_MATCHING, without a separate ordinary prototype. Thunder's
forward declaration at 3934 is under NON_MATCHING although its later void
definition is unconditional. Strict retained mode passes. No declarations
were edited in those controls; these are separate visibility issues, not
a Bingo match.

No full retail build, global regression run or publication is claimed for
these unmatched diagnostics. Do not repeat these controls without new
causal evidence. All pre-existing source, fallback and owned data remain.

### Declaration visibility follow-up

The integrated owner now adds only the existing typed void BUNSINDraw
prototype and exposes the existing typed void Thunder declaration. No body,
fallback, signature, layout or Bingo control changes are retained. Independent
provider/caller/native review confirms ignored return values and existing work
pointer contracts. Baseline strict production/SKIP_ASM/retained statuses were
33/33/0; the approved candidate passes all three with unchanged full object
contracts and normalized assembly. The inherited retained-mode argument-3
incompatible pointer warning in effPCPBossBUNSINDrawPoly remains; this is a
visibility correction, not a demonstrated runtime bug or warning-free claim.

Final integrated qualification: complete owners 157/0 (Boss), 31/0 (Pipe)
and preserved peer StageLoad 16/0 pass. Canonical three-mode strict and
plain/dump object/assembly checks pass; retained Boss pointer and Pipe
limited-range comparison warnings remain. Fresh stable 140-owner/480-draft
qualification, 450 tests, 817 layout assertions, inline/shell checks, seven
IRX modules, retail SHA1/byte comparison/no-op and reconciled reports pass.
Game coverage is 8594 functions / 1485744 bytes, including the separate peer
StageLoad addition; this batch adds no exact matching credit.

## effPCPBossBUNSINDraw (effect/effPCPBoss, 0x504)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 302 of 314 words differ (1256 emitted bytes against 1284 native). The
notes below describe the constrained version.

All 321 words match at 1,284 bytes. The unmodified retail executable
rebuilds byte-for-byte, including the retained DrawPoly routine. The
reconstruction keeps the real short-strip animation phases, the texture
and projection callbacks, the binary32 width and phase step, and the
ordering-table submission.

The VU position, segment, start, target, scale and direction use genuine
aligned vector storage. For each strip, the VU store and the subsequent
DrawPoly call consume the same segment. The VU scratch address is formed
first and the center address survives the calls to start the next strip.
The initial RGBA word is written to its ordinary stack object before the
MMI unpack. Only the unpack uses the saved pointer to the RGBA word; using
that pointer for the store changes the final store operand even though
the memory location is the same. The saved strip counter crosses the
actual blend and DrawPoly calls and supplies the loop continuation.

The localized compiler aids retain real operands: the width and height
passed to packet generation, the width input to the taper, the angle
passed to DrawPoly, the packed MMI result through its store, the RGBA
unpack address, the loop counter and the sweep rate consumed by the next
strip. They reproduce register allocation and scheduling, not inferred
original source spelling. The four-word loop setup mismatch was resolved
without adding emitted instructions or fake work.

The packed MMI result is stored at stack offset 0x70 before blending, as
at native address 0x00199A60. It is a retained scratch write, not the
color argument to DrawPoly; that argument is the return from the blend.

In single-aid ablations, positional relocation-normalized matches fall
from 315 to 290 without the saved strip counter, 296 without the saved
unpack pointer, 311 without the angle home, 313 without the taper input
home, 307 without either dimension home, and 311 without the packed
result home. Removing the launch-width, next-rate or paired-dimension
operand constraint gives 308, 298 or 121 matches, respectively; the
paired-dimension ablation also shortens the routine by 12 bytes. The six
remaining raw words in the qualified object resolve to the native
GP-relative operands at link time. Using the saved pointer for the
initial C store leaves one difference in the linked function.

## effPCPBossBUNSINDrawPoly (effect/effPCPBoss, 772 bytes)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 65 of 193 words differ. The notes below describe the constrained
version.

193 of 193 words match at 0x00199120. The routine builds 100 four-vertex
sections. It publishes each complete 32-vertex batch and emits the final
16-vertex remainder with the corresponding primitive count. The native VU
scratch, binary32 recurrence, and per-batch cursor resets are preserved.

The 1,040-byte retail frame puts the positions at SP+0 and the UV pairs at
SP+512, with a 128-byte reserved area before the saved state. The saved
register reused as the vertex cursor first holds the work pointer until the
radian update. The local constraints apply to real values that the packet
builder and loop consume.

The ordinary UV pointer store and the volatile color store reproduce the
retail descriptor publication. Qualifying the UV store instead displaced
three instructions, and a forced descriptor reread is not native behavior.
The production form adds no descriptor reads and preserves the original
store widths and order.
