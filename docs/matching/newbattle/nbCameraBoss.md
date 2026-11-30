# Matching notes: newbattle/nbCameraBoss

## nbCameraBoss_Sp_DOUTYO_TPFix_Set (newbattle/nbCameraBoss, 0x64)

All 25 words match at the native 100-byte extent. A truthful float local
holds the direction.x read after nbCameraSetState and its zero store, then
supplies the existing target.x and direction.y stores. A localized f1
binding and empty live-float operand preserve native allocation and
scheduling. The value is initialized after the call, has two real field
consumers, and crosses no further call. These are target-specific
reconstruction aids, not evidence of original source spelling. Removing
either constraint leaves five differing words. The ordinary ordering of the
two 1.0 stores completes the match; all native loads, stores, literals,
call ordering and return remain unchanged.

The complete owner passes 112 match, 0 differ. Production, SKIP_ASM and
retained-C checks preserve all peers and nonliteral owned data. Production
and retained literal pools are unchanged; SKIP_ASM adds only the target's
12 native literal bytes. Complete strict plain/dump assembly and ELF parity
passes for final source and both minimal ablations. Independent review
resolves all 100 target bytes against retail in all three modes and checks
the ABI, actual memory accesses and local lifetime.

Host semantic fixtures pass 300,045 cases per variant at -O2, -O3 and under
address/undefined sanitizers. Modern host GCC rounds -888.94f to
0xc45e3c29, while pinned ee-gcc 2.96 and retail use 0xc45e3c28. The exact-
source fixture therefore checks candidate-versus-original behavior; a
separately labeled native-literal fixture substitutes the exact value
-888.93994140625f to check the native integer-store oracle. The production
source keeps its original literal. Host tests do not establish EE literal
conversion; the independently resolved native bytes do.

Integrated retail checksum and repository gates remain required before
publication.

## nbCameraBoss_Cut1_Run (newbattle/nbCameraBoss, 0x1DC)

All 119 words now match at 476 bytes with the exact MASEHA provider visible
alongside the already exact Lusi provider. The existing truthful C body is
unchanged: each selected callee's result is assigned to `shot` and returned,
and default paths return zero. The skill-camera consumer uses that result.
This is a real-provider promotion, not the earlier all-draft diagnostic.

## nbCameraBoss_Lusi_Cut1_Set (newbattle/nbCameraBoss, 0x1F4)

125 of 125 words match at 500 bytes. Independent complete-owner verification
gives 108 match, 0 differ, including owned data and full compiler context.

The signed frame is reloaded after the conditional AllShow call, converted
to a real `f32 rate`, then divided by 103.0f in a separate assignment. A local
`$f1` binding retains the native conversion/division value. A compiler-supported
union representation read supplies the real rate bits to a local `$4` binding;
if the original floating `rate > 1.0f` comparison succeeds, the existing
`PS2_FLOAT_BITS` macro supplies the bits of 1.0f instead. No integer comparison
of floating values or numeric float-to-integer conversion is substituted.

The unconditional type read remains after AllShow, moved before the clamp
without crossing a call, memory write or memory-clobber operation. Native
executes that read on both comparison outcomes. The rate binding dies before
coordinate register reuse; the word binding feeds the four textual existing
interpolation sites (two on a selected path), without a call or intervening
clobber. COP1 f1 and COP2 vf1 are different register files. The six-coordinate
loads and stores, vector operations and memory contracts, final distance/fovy
stores, default-type behavior and return remain unchanged. Negative frames
are not newly clamped or assumed absent. The representation read is qualified
for the pinned EE compiler/ABI, not claimed portable to every C implementation.

No empty asm remains. Earlier conversion and postdivision empty constraints
were removed while preserving exact output. Removing the final rate binding
or merging conversion/division gives six differences at 500 bytes. A clean
independent deletion of the final bits binding gives 508 bytes and a failing
owner. These controls establish current-form allocation effects, not an
absolute minimality proof or an internal optimizer-pass explanation.

The old ordinary float clamp was 21/125 words different. A direct volatile
bit-clamp changed division/constant scheduling; an ordinary union bit-clamp
with the actual bits binding reduced the residual, and the split conversion
plus mixed union/conditional transfer and type observation completed it.
The older unbound-union follow-up was explicitly released without a match;
its negative result did not test this final source form.

Integrated retail SHA1/byte comparison and no-op rebuild, 436 tooling tests,
inline-asm gate, all 142 guarded owners / 493 drafts with stable inputs,
7 IRX checks and reconciled reports pass. Source commit
`c6b04227ce2449fb276c31a7d1c47ffd13db8ea4`; exact-source
[CI 41424180915](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41424180915)
attempt 1 passed build and Pages deployment.

## nbCameraBoss_Cut2_Run (newbattle/nbCameraBoss, 0x230)

140 of 140 words match at 0x001C0E80, including the 88-entry dispatch table.
The function always takes the same three input snapshots through the
formation, skill ID and demon ID getters. Then it dispatches to the original
camera shot handlers or returns a status without calling a shot handler.
Handler results are returned without narrowing.

The Samael group (0x11F) dispatches skill 0xF2 and returns one for 0 and 0xA5.
The 0x146 through 0x148 group returns one only for skill zero. Both groups
send failures to the same explicit trailing return, while successful shots
return through their normal path. The real shared exit keeps the branch and
delay-slot constants that the previous direct-return reconstruction
if-converted or placed in separate blocks.

The target uses only ordinary C: no provider, signature, compilation flag,
or local constraint changes. All 119 functions in the owner and its
owned data pass the official checker.

Indexed dispatch covers unsigned demon IDs 0x101 through 0x158. Holes and
out-of-range IDs return zero. The original thirteen shot handlers receive
the same camera pointer and their full-width return values are preserved.
Host fixtures compare dispatch, call order and arbitrary returns over
536,576 inputs each at O0 and O2 with address and undefined-behavior
sanitizers. All 88 table entries also match in the linked retail image.


## nbCameraBoss_BSMIZ_Command_Set (newbattle/nbCameraBoss, 0x218)

134 of 134 words match at the native 536-byte extent in the exact candidate.
Localized constraints act on the initialized camera pointer, the selected
initialized length and the assigned `pos.y` cell. The camera pointer uses
the native callee-saved allocation; length is assigned after the provider
calls and dies after its three XYZ products. The memory operand names only
the real four-byte `pos.y` clamp input. These reproduce native allocation
and reloading, not original source spelling or an internal compiler-pass cause.

The VU stores declare their full-vector memory outputs before C reads or
updates those vectors. The exact typed load operands name the actual,
fully written 16-byte `center`, `base` and `camera->target` vector objects,
not an unrelated cast type or a larger owner object.

Native `pos.w` remains unwritten. The raw full-vector load consumes it,
subtraction produces W and XYZ-only normalization leaves W unchanged;
the final direction store propagates it. This preserves native hardware
behavior, not an initialized C float value or a claim that W is ignored.
No W initializer or typed full-`pos` input is introduced.

### Historical ordinary-C controls

68 of 131 words differ; 524 bytes emitted against retail's 536.

The body came off the matched sibling `nbCameraBoss_BSSAMA_Command_Set`, which
has the same shape plus an `effBTLModelGetID` test. Everything up to the
`length` choice matches except two callee-saved names: retail holds
`pNbCamera` in `$18` and the model id in `$17`, the draft the other way round.
This was the historical allocation mismatch.

Retail reloads `pos.y` from the frame for the `> -1.5f` clamp after storing all
three components, then uses `bc1tl` with the clamp store in the delay slot. The
draft keeps `pos.y` in a register, so the whole scale-and-add block schedules
`pos.y` first and the clamp folds into it, and retail's `b` to the join plus its
`nop` are three words the draft never emits. The HD reconstruction of this
function also reads `pos.y` back through a separate accessor. None of the
historical ordinary-C forms below reproduced that reload: the matched
`BSSAMA_Command_Set` has the identical clamp over a literal distance and keeps
the value in a register, as the draft does.

Ruled out: `if/else`, `?:`, reversed `!=` tests, nested `if`, and a `switch` with
cases 50 and 74 for the 560/550 choice (all identical output); declaration order
of the locals; `u32` for the id; `pos`, `dir` and `center` as `f32[4]` instead of
`sdfVector4_t`; `volatile pos`; `pBase`/`pForm` assignment order;
`STOREVECTOR` against `STOREVECTOR_NOMEM` on each of the three stored vectors;
`length * dir.x` and `dir.x * length + center.x` operand orders; scaling `dir`
in place first (exact size, 41 of 134 words differ, but it emits three extra
`dir` stores retail does not have); `do { } while (0)` around the three
component assignments.

## nbCameraBoss_Kagu_E909_Run (newbattle/nbCameraBoss, 0x2D4)

181 of 181 words match at 0x001BDD38 (724 bytes). The two switch arms,
camera state, vector interpolation, and final field stores are unchanged.

The shared tail converts the signed duration before copying the signed
frame into its ordinary local. The localized fixed-$2 capture reproduces
the native load and copy, and ends before VU scratch operations use $2.
Its volatile empty operand is needed for scheduling, not memory fencing.
The final empty operand ties the same captured frame immediately before
its unsigned-wrap increment. That restores the ordering of the actual
end-distance load and increment; it adds no instructions or accesses.

With otherwise identical source, making the capture operand nonvolatile
or moving the duration conversion back loses seven words. Removing the
fixed capture yields 720 bytes; removing only the final frame operand
exchanges the final two instructions. The intermediate clamp binding
and field-of-view temporary were byte-inert and were not retained.

## nbCameraBoss_Kagu_MJINKO_Set (newbattle/nbCameraBoss, 0x31C)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 35 of 199 words differ. The notes below describe the constrained
version.

All 199 words match at 796 bytes. Model visibility is restored before reading
the frame or selector. On frame zero, cut mode uses the existing effect RNG
once and its low bit chooses type 1 or 2; otherwise the selector is zero.
Later frames keep their selector, and the default case leaves the camera alone.

Types 0 and 1 initialize XYZ at four 16-byte-aligned offsets in the native
0x60-byte frame, then hand each endpoint address directly to VU0. The fourth
word of each endpoint is an opaque physical lane, not an initialized C float.
The VU performs the same full XYZW interpolation and stores, including W.
The shared C tail adds the interpolated direction to the target's XYZ. The
still-shot branch at frame 75 switches all six actual scalar inputs together
and stores only XYZ, distance, and fovy, leaving the existing W lanes alone.

Five local FPR homes retain the initialized direction XYZ and target XY from
the selected branch to their real camera stores. Target Z needs no explicit
home. The shared animated tail uses the actual distance value for its final
store. The still-shot tail stages the actual distance and fovy for their
stores; no call crosses any of these live ranges. These local constraints
reconstruct the pinned compiler's allocation and literal-load order. They
emit no instructions. Individual removals all regress; the redundant target Z
and fovy homes are omitted. The complete literal pool and retail image remain
identical.

Independent review checked the native frame, call order, selector boundaries,
and typed XYZ handoff. Scoped differential tests compare the source and native
constants under provider mutations, and model a physical W sidecar without
reading an uninitialized C float. This is not a VU hardware simulation.

## nbCameraBoss_Cut2_Init (newbattle/nbCameraBoss, 0x3A8)

234 of 234 words match at 0x001C0AD8. The 151-entry jump table covers model
IDs 0xCB through 0x161, with holes and unsupported skills returning zero.
The formation, model ID and skill ID getters retain their original order.
Supported cases preserve the handler arguments, RNG calls, state writes and
raw return values.

The two accepted Foru skills share the actual Foru handler call. The two
Samael target-invoke cases share their own actual call, with fixed offsets
0.0f and 0.55f; Samael skill 0xF2 still calls its separate handler. Explicit
shared success paths and one trailing failure path retain the native
comparison register, empty first delay slots and annulling rejection
branches. This uses ordinary C, like the matching Cut2_Run reconstruction.

The 0xCB and 0x161 cases pass the original scratch address to
nbCameraShot_InvokeTargetParty_Set2. The matching provider does not read
or retain that argument. The complete owner has 120 matches and no
differences, with its jump tables and pooled literals preserved.

## nbCameraBoss_BSARI_MASEHA_Run (newbattle/nbCameraBoss, 0x440)

All 272 words match at 1088 bytes. The interpolation helper now takes the
actual `f32 rate` through its existing GPR input constraint. ee-gcc transfers
its binary32 representation without a numeric conversion, following DDS's
"Float inputs through GPR constraints" idiom. The separate integer bits
local and explicit transfer outputs are unnecessary. Rate still has its real
one- or two-interpolation consumers and never crosses the mark-position call.

Only the first lerp arm places its unchanged signed-frame conversion,
subtraction and division after the six private endpoint-coordinate stores.
This crosses no callback, global store or floating-point operation on those
coordinates. All endpoint values, native FP operations, scalar accesses,
callback order, post-callback target reload and final signed-frame reload /
increment remain. The hardware-only scratch w lanes retain their native
unspecified incoming contents; no initialization or C read was invented.

The original explicit-bits draft differs by 66 words in the current owner.
Direct float inputs alone reduce this to 12 words, confined to the first
lerp arm. Moving that arm's rate expression completes the match. Moving both
analogous expressions instead leaves 20 differences. These paired compiler
outputs establish the source-form dependency, not a claimed internal
optimizer-pass mechanism or original source spelling. No new constraint,
header, declaration, source-owner or flag change is needed.

### Paired MASEHA / Cut1 qualification

Together these promotions add 1,564 matching C bytes. The complete owner
passes 111 match / 0 differ independently. Both production
targets preserve the native fallback's resolved instruction and relocation
contracts and extents. All 124 production, 109 SKIP_ASM and 124 retained-C
peers preserve their resolved contracts, including Lusi and BSKAGU_EP_IT.
Nonliteral owned data are unchanged in all modes. Production's literal pool
is byte-identical; SKIP_ASM preserves its previous literal sequence and adds
exactly the target's 236 literal bytes. Retained C reorders eight literal
entries without changing their multiset or any peer's resolved values.

All six baseline/final, production/SKIP_ASM/retained complete plain/dump
assembly and ELF pairs agree. A fixture extracts the actual MASEHA and Cut1
bodies and passes 494,760 cases at -O2 and under address/undefined sanitizers:
negative and boundary frames, invalid types, callback mutations and ordering,
initialized xyz outputs, all model/skill combinations in the dispatch range,
and four distinct callee return values. The fixture is a C control/data-flow
oracle, not a hardware VU rounding or unspecified-w oracle. Native exactness
supplies the target-instruction evidence. Independent review checks provider
ABIs, native memory operations and the real caller's return-value use.

Integrated full-retail checksum and repository gates remain required for
landing. Local frozen source SHA256:
`19f5849760bd759fd542274301344ea4269075ad149e066a4c25d7a14b890139`.

## nbCameraBoss_BSKAGU_EP_IT_Set (newbattle/nbCameraBoss, 0x144)

All 81 words match at the native 324-byte extent. Two RNG arms supply real odd
and even choices to one shared conditional selection. For cut flag 1, odd/even
selects 0/3; otherwise it selects 1/2. Exactly one RNG call executes, and all
four coordinate cases, scalar store order, default exit and return 1 remain.

Two localized constraints preserve the native allocation. An initialized
unsigned one has real consumers in the cut-flag comparison and the second
arm's odd choice. A nonvolatile empty live operand immediately before the
comparison keeps that actual value in a register across its uses. It emits no
instruction and is not a memory barrier; the complete output verifies that
the flag load still follows model-show callbacks. The selector is locally
bound to register 4, but its value is assigned only after each RNG call and
is consumed before any further call. No fixed-register value crosses a call.
These are target-specific reconstruction aids, not original source spelling.

Ordinary shared selection loses the saved-one/frame shape and emits 320 bytes.
Removing only the live operand has the same failure. Keeping the live operand
but removing the selector binding restores the extent while leaving nine
allocation-dependent words different. The original draft is 78/81, correcting
its obsolete 19/79 comment. Qualified complete plain/dump pairs establish the
shared conditional in initial RTL without claiming a debugger-hook mechanism.

The RNG parameter declaration now matches its actual void-pointer provider;
its unsigned result and real 16-byte state are unchanged. This declaration-only
correction is output-neutral in production, SKIP_ASM and retained-C contexts.
Independent review checks the actual scalar lifetimes, callers, provider ABI,
all eight camera stores and all 25 native literal addresses and bit patterns.
Production and retained literal pools are identical. SKIP_ASM adds exactly the
100 native bytes for this target, with every prior literal preserved.

Both complete-owner checkers give 109 match, 0 differ. All 125 production,
108 SKIP_ASM and 125 retained peers preserve extents, instructions, owned data
and resolved relocation targets. Final source and both minimal ablations pass
strict three-mode complete plain/dump assembly and ELF parity. RNG and model
show provider owners also pass independently. No header, layout, source owner
or compiler flag changes are needed. Integrated retail and regression
qualification is recorded with the landing.

### nbCameraBoss_Command_Init (0x001C11F8, 460 bytes)

All 115 target words match. The formation-type switch preserves the native
9/10/13 dispatch graph; the ten-entry scan uses its native unsigned loop
counter. A shared epilogue returns either zero or the selected camera
provider's actual result. A localized binding keeps that result in the ABI
result register `$2`, avoiding an extra result copy and preserving the common
return path. Each assigned result is immediately returned; none is live
across a later call. This is a target-specific reconstruction aid, not a
claim about historical source spelling. Without the binding, the same C
control flow emits 456 bytes and does not match.

The initial null/order-index checks, active-bit tests, provider calls and
return values are preserved. The formation base is reloaded after an
unsuccessful ID-provider call, so a callback that changes that base still
selects the same subsequent ten records. The first matching record wins.

The complete owner passes 116 matches and zero differences with owned data
checked. Eight full raw assembly/ELF parity comparisons pass across normal
and diagnostic compilers in production and SKIP_ASM modes. An independently
transcribed native-call model agrees with the extracted candidate on 250,000
fixtures each at O0, O2, under UBSan and ASan/UBSan. Fixtures include null and
invalid-index inputs, every dispatch ID, inactive records, callback-induced
formation-base changes, arbitrary callback results and camera writes.
Leak checking is disabled for the ASan run because the environment's
LeakSanitizer cannot operate under its process tracing; the model allocates
no heap memory. These host fixtures supplement, not replace, native exactness.

Integrated retail-image equality and all repository gates remain required
before publication.

Independent review adds 300,000 native-control and effectful-callback cases
at O0, O2 and ASan/UBSan, with three deliberately incorrect variants rejected.
No private trace or fixture binary is included in this source change.

### Foru E913 guarded interpolation reconstruction (2026-11-14)

The retained `nbCameraBoss_Foru_E913_Run` draft now emits the native 196 bytes
and matches 43/49 native words, versus 200 bytes and 6/49 for the earlier draft.
It remains guarded and earns no exact-match credit. A single ordinary camera
pointer supplies both vector destinations and the distance/fovy fields. A
localized unsigned frame-capture binding and empty operand constraint preserve
the native load/copy distinction; the copied frame has real signed conversion
and final increment consumers. The capture variable is reused for the final
unsigned increment only after interpolation, with a fresh constraint for its
store. Its two disjoint live ranges do not cross the VU macros' address loads.
This is a target-specific allocation aid, not original-source evidence.

The signed low-word-to-float conversion, division by 190, upper clamp at one,
two four-lane interpolation sequences, scalar camera stores and modulo-32 frame
increment are unchanged. Existing VU macros and literal values are unchanged.
All six residual words are in entry scheduling; the interpolation and completion
sequence matches. The ordinary pointer-only version emits 192 bytes; unsigned
capture without the binding also loses the native copy. Volatile constraints
worsen the result. Do not infer a compiler scheduling cause from these scores
without a separately qualified trace.


### Foru E913 entry scheduler priorities (2026-11-14)

A qualified complete-owner replay now identifies the deciding comparator tier
for the guarded candidate's remaining entry ordering. The camera-address HIGH
has priority 1; the division literal has priority 14, the frame copy 17, the
signed conversion 16 and the clamp literal 6. The first scheduler directly
compares camera HIGH against the division literal with result -13, selecting
by priority. It compares clamp literal against conversion with result -10,
also by priority. This is not a final ready-list tie or declaration-order
choice. The camera HIGH is already ready at cycle zero but issues at cycle
three, after the frame copy and conversion chain. Camera LOW follows at cycle
four and later moves into the branch delay slot.

The original compiler and instrumented replay produce identical complete
assembly, object and diagnostic artifacts; direct/wrapper and plain/dump
assembly/object parity also pass. The source remains guarded at 43/49 words
and 196 bytes. This explains the retained candidate's compiler behavior, not
historical source spelling. Adding an artificial dependency merely to inflate
the camera-address priority would not be justified. Further source work needs
a real camera consumer or matched source-family evidence that changes the
relevant block shape, rather than another pointer-declaration permutation.

### Kagu E909 shared-tail capture qualification (2026-11-14)

The guarded E909 draft now emits the native 724 bytes, with 172/181 words
matching (nine scheduling differences remain), versus 136/180 at 720 bytes.
A short signed frame capture in register 2 restores the native copy to the
ordinary frame value consumed by both conversion and increment. Its lifetime
starts after all switch-arm calls and ends before the VU scratch operations
clobber register 2. This localized constraint is a reconstruction aid, not
original-source evidence. Both switch arms and the signed floating-point
conversion remain unchanged.

Separately, spelling the increment as `(s32)((u32)frame + 1u)` defines the
native low-32-bit wrap at `INT_MAX`; the wrap-only control emits identical
output, as do capture-only and capture-plus-wrap. The first seven residual
words are shared-tail scheduling around duration conversion, the clamp literal
and the frame copy; the final two exchange the end-distance load and increment.
The assembly fallback remains in production; no exact-match credit is claimed.

### Kagu E909 qualified ready-list comparisons

A qualified observation of the retained 172/181-word candidate identifies the
first two shared-tail choices as critical-path priority decisions: the real
frame copy has priority 18 versus duration conversion's 17, and frame conversion
has 17 versus the clamp literal's 7. Neither comparison reaches a tie-breaker.
A bounded control retaining the signed duration conversion in a local float
with an empty float operand constraint regresses to 171/181 words at 724 bytes;
it is not retained.

The final increment/load exchange is different. The end-distance load has
priority 16 and wins its comparison against the increment's 3. Nevertheless,
after the start-distance load issues at cycle 6, the increment issues in that
cycle and the end-distance load waits until cycle 7. Thus the final order cannot
be explained by the increment winning the observed priority comparison. The
observation does not identify the intervening issue-eligibility decision; that
is the next diagnostic, not another declaration-order permutation.

The observer preserves all six output artifacts; direct replay agrees with the
ordinary wrapper. Complete-owner assembly and objects are byte-equal in plain
and dump builds for production, SKIP_ASM, and active-draft modes. This is compiler
evidence, not a new match or evidence of historical source spelling.


### Kagu E909 qualified issue-eligibility decision

A fresh read-only observation of the retained 172/181-word candidate resolves
that intervening decision. In the compiler's pre-reload scheduler, the
start-distance load issues at cycle 6 on modeled unit 0. The end-distance load
then receives hazard cost 1 on that same unit and is queued for the next cycle;
the clamp literal is deferred the same way. The increment uses modeled unit 6,
receives cost 0, and can issue at cycle 6 despite its lower priority. At cycle 7
the end-distance load receives cost 0 and issues; the literal then receives cost
1 again and waits until cycle 8.

The positive-unit hazard calculation is inlined in the scheduling block, so
observing only the out-of-line hazard function misses these decisions. The
qualified observation checks the inline decision and queue insertion as well as
the helper's entry and exit. All six observed output artifacts remain identical
to the unobserved replay, which also agrees with the ordinary wrapper. Fresh
complete-owner assembly and object comparisons pass plain/dump parity in
production, SKIP_ASM, and active-draft modes.

This establishes modeled resource eligibility, not a priority reversal, for the
final increment/load exchange. It does not establish actual PS2 timing, identify
a valid C-level remedy, or improve the match. A further control needs evidence
that it changes this eligibility without artificial dependencies; repeating
priority-only or declaration-order controls is not justified by this result.

**DANTE Init ordinary control-flow pass (2026-11-14).** The guarded draft now
uses the native unsigned invocation-ID switch and explicit failed skill cases,
separate bad-status/state exits, and the native per-arm addition of +/-300 to
the Z position. This preserves the accepted ID/skill sets, getter and callback
order, repeated target acquisition, VU operations and asymmetric radius formula.
No constraint, type, provider or unit-boundary change is introduced. It improves
from 41/155 words at 620 bytes to 96/161 at native 644 bytes, but remains guarded
and nonmatching. The first residual divergence is the special-target branch:
the compiler shares its final Look call with the other case, unlike retail.
A target-ID switch was tested and rejected (48 words, 668 bytes).

**DANTE Init qualified cross-jump observation (2026-11-14).** A repaired,
read-only observer now follows the final jump pass with shallow RTL kind/UID
reads and hooks gated to this function. Its 103 events include 45 paired
cross-jump searches and four applications. In particular, the search between
jump UIDs 218 and 410 with minimum 2 returns call UIDs 213 and 405; the next
application consumes that pair. The ordinary sched2 dump identifies both calls
as `effBTLModelLook`; jump2 replaces the first path with a jump to a new label
immediately before the retained second call. This directly qualifies the
previously localized tail-sharing decision rather than merely inferring it
from the final assembly.

All six observed artifacts equal the unobserved replay, and its assembly and
object equal the ordinary active-draft wrapper outputs. Fresh complete-owner
plain/dump assembly and object parity also passes in production, SKIP_ASM and
active-draft modes. The source is unchanged; no match improvement or C-level
remedy is claimed. The next useful control must address why these two call
tails are equivalent to this compiler while retail retains them separately,
without changing callback semantics or introducing dummy dependencies. The
failed rich-decoder observation is superseded only for this qualified replay.

## nbCameraBoss_Sp_MURET2_Set (newbattle/nbCameraBoss, 0x460)

All 280 words match at the native 1120-byte extent. Ordinary initialization
follows the state gate; a real formation cursor advances through the ten
candidate slots. The radius scalar holds its product, then its doubled value,
before the width accumulation. A shared 0.5f local is initialized before
sdfAtan and consumed by either extent branch. Real point cursors advance within
each four-point curve. One empty live-pointer operand immediately before the
final curve[0].step store retains native publication scheduling. It consumes
an initialized actual curve address, crosses no call, and is not a memory
barrier or evidence of historical source spelling. No float register binding
or extra numeric operation is retained.

Independent semantic review preserves the callback snapshots, unsigned count
conversion, native zero-selection behavior, numeric operation sequence and
VU scratch-vector lane consumers. The original decimal literals are retained:
host float conversion is not evidence of pinned ee-gcc literal bytes.

The complete owner passes 118 match, 0 differ. Finite production/SKIP/retained
contracts preserve 125/117/125 peers and symmetric allocated sections, owned
data, ordered relocations, alignment gaps, tails and NOBITS extents. The SKIP
pool gains nine target-only literals (36 bytes); all nine new references belong
to this target. The production target's previously resolved GP-relative Accele
store is explicitly reconciled with its C relocation. Retained target growth
of 36 bytes and the following four-byte padding removal are accounted for.
Six canonical/final-source by production/SKIP/strict-retained groups pass raw
wrapper/plain/-da assembly and ELF equality at identical paths, with frozen
compiler, runtime, source and generated inputs. Integrated owner and literal
retail checks pass, including regeneration. All 34 tooling test files (794
unittest cases), guarded drafts including FIX_BUGS, IRX drafts, documentation
indexes and primary/audit report-scope checks pass before publication.

## Boss camera curve and vector storage

The two MURET2 curves and the DOUTYO curve occupy the 168-byte
zero-fill range beginning at 0x56B350. Each curve contains four XYZ
control points followed by its weight and step. The eight alignment bytes
at 0x56B3F8 remain in the raw range.

The 112-byte zero-fill range beginning at 0x56B400 contains the four
BSNET end and shot vectors, the BSARI cut vector, and the two Kagu
vectors. These remain 16-byte aligned for full-lane VU transfers.
Only the storage definitions change; the camera routines, initialized
data, and viewer buffer at 0x56B470 are unchanged.

## nbCameraHero_Cut2_Run (newbattle/nbCameraBoss, 0xAA4)

All 681 instruction words match at 0x001C4438 (2,724 bytes).
The nine camera skill arms and explicit no-shot 0xF9 arm reproduce
the native sparse dispatch. Skill 0x85 uses a separate three-way
random-choice switch: its party/top choices share the successful
visibility updates, while the fixed choice follows the collision
path. The two camera selectors are stored in native order before
calling the initializer. Frame-counter arithmetic retains the
signed test and low-word unsigned increment.

Skill 0xA3 calls ground collision separately after the fixed camera
pose or the top-camera fallback. Both finish through the handled
return. Keeping those two real edges explicit preserves the separate
native collision call sites without compiler constraints. The early
target vector uses the existing VU0 output-operand macro for the full
local vector produced by the sphere-center provider, including W.

The entire US retail image matches. The owner retains 125 other complete function bodies, 2,247
outside text relocations, 754 read-only data relocations, and all
allocated non-text sections. The only pre-link target encoding
differences are the frame counter's two resolved GP-relative operands.

## nbCameraBoss_Cut2_Ptr_Init (newbattle/nbCameraBoss, 0xE88)

All 930 words match at 3,720 bytes, including the ten native switch tables.
Keep the invoke and target dispatch phases separate, including their real
low-mode, height, count, and roll conditions. Dispatch paths converge
on the shared party-camera call, while the single-target call in the 0x10D
arm is a distinct provider site. The successful 0x114 path can join the
same return-one continuation after its own camera call, without executing
the 0x10D provider. This additional real incoming edge prevents the pinned
compiler's late jump pass from folding the distinct single-target call into
the later Netto/Kagu/Pish tail. Returning independently on the 0x114 path
instead loses that call and shortens the routine by eight bytes.

The one local saved-register home retains the actual incoming camera pointer
across providers for the calls and camera field writes that consume it.
It is a reconstruction aid, not evidence of original source spelling.
No constraint is added to the info pointer or the return value. The
corresponding unbound camera control matches 787 words at the same size.

## nbCameraBoss_Sp_DOUTYO_Set (newbattle/nbCameraBoss, 0x4D8)

The DOUTYO setup scans the 32 formations, then builds four XYZ Bezier
points with the existing VU0 camera operations. The two actual XYZ
scratch records for the enemy position and uniform scale are initialized
only in their first three lanes. The native quadword loads still carry W
through the VU; the XYZ reductions and the four published XYZ points do
not interpret that lane as a C scalar. The aligned scratch union preserves
the raw transfer and the native stack locations without inventing W data.

The four scan accumulators share ordinary positive-zero initialization.
A trial empty float constraint was byte-neutral and is not retained. The
player-height scalar is reused for enemy standoff distance only after the
last height use, and the radius scalar switches from the party scan to the
framing radius and then to the party sphere radius.

The scale has genuine bare-address VU reads after its Z, X and Y stores.
Its local volatile qualification preserves that source order: removing it
alone leaves 304 of 310 retail words at the same 1,240-byte extent, with no
changes outside the function. All 310 words match with the qualification.
No numeric opcode, empty asm or generic memory barrier was added.
