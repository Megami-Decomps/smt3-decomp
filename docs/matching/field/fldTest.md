# Field test and chase matching

## fldRunDantePatr (field/fldTest, 0x2D0)

Matched in `b62c6009`: all 180 of 180 words match in the 720-byte production
body, and the assembly fallback is removed. The existing patrol body and
callback reloads are unchanged except for the short diagnostic's native symbol
reference.

`D_0054EAD0[]` retains the existing seven-byte `"Re1KO\n"` string and its
one-byte pad through `INCLUDE_SDATA`, preserving the complete 140-byte,
four-aligned owner. Emitting that literal instead raises alignment to eight
and fails retail despite a clean unit report. A truthful `[7]` extern keeps
data exact but emits a nonmatching 724-byte body; no enlarged bound is used.
The ten-byte `"ReCalcOK\n"` literal remains C at `0x00531308` in its 16-byte slot.

The complete owner checks 38 match, 0 differ; the entire retail image matches
SHA-1 `5facfbf7916836613449c922e26a4ec412207b32`. Stock plain/`-da` output parity
also passes. `fldRunEffSet` and the remaining guarded drafts are preserved.

`18809150` later bound the initialized `f32` speed to `$f1` and used an empty
`+f` asm constraint before the real division. Rechecking `87be30f1` found that
form and the ordinary `f32 frames = distance / fldRun_Dante.speed;` form have
identical complete owner code and data, with the same 38/0, retail checksum and
stock plain/`-da` parity results. The ordinary form needs no constraint in that
context. [736066f5](https://github.com/Megami-Decomps/smt3-decomp/commit/736066f58556da27ad7a094adc892051d6a5f42c)
restores that simpler ordinary form after another complete 38/0 owner check and
retail checksum pass on `51d66ae0`, preserving the newer SDK declarations.
The hint emits no instructions and its live value crosses no call; it is a
target-specific reconstruction aid, not a general memory barrier or evidence
of the original source spelling. See the
[SMT3-local policy](../../CONTRIBUTING.md#localized-compiler-constraints-smt3-only).

Matching [`fldRunTamaFree`](../code_00116AD0.md#fldruntamafree-fieldfldtest-188-bytes)
in this owner later exchanged those two loads again. The localized `$f1`
speed-divisor constraint restores their retail order in the new production
context. The same `f32` speed and distance feed the same divide; the register
value is not live across a call. The complete owner reports 39 matches and
zero differences with both bodies active.

### Historical residual and controls

The earlier `376abcae` draft matched 178 of 180 words at the native 720-byte
size, with assembly active in that context.
The two differences at +0x1C0 and +0x1C4 exchange the speed load and the
stack distance load used to compute the route timer.

The routine converts Dante and player positions to map coordinates, finds a
16-byte cell record, and uses its route offset/count at +8/+0xC. The found
cell pointer is stored at Dante +0x28, separately from the route data pointer
at +0x2C. A route with two or more points probes the next point against enemy
collision; a blocked probe returns to the first point. Successful shortcuts
advance the waypoint and set the shortcut flag. Patrol movement uses
turn-toward parameters 15 and 1 (divisor 15, minimum step 1), updates position,
and enables the patrol BGM state.

A qualified `cc1probe.sh --sched --no-dumps` trace of the isolated C body in
this unit has equal plain, hooked and unhooked outputs. In sched1, distance
load UID546 and speed load UID548 both have priority 14, register weight 1
and cost 2; their original order breaks the tie (LUID105 before106). In
sched2 the distance load has three dependents versus two for speed, retaining
that order. The native order is speed then distance. These observations
identify the residual without establishing the original source spelling.

The blocked-probe branch precedes the shortcut branch, retaining the native
branch and common completion rather than a shorter annulled branch. Advancing
the waypoint before setting the shortcut flag preserves the native store
ordering. A floating frame value followed by the integer timer assignment
keeps the native FPU registers; an explicit speed snapshot adds register
allocation differences. A one-pass timer block does not improve the two-word
residual and is not retained. Those ordinary-C trials used no artificial
dependency or compiler flag. The map-cell fields and target-coordinate/pointer
view are corroborated by `fldFindMapCell` and `fldRunAiCng`.

## fldRunEffTask (field/fldTest, 0x220)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 6 of 136 words differ. The notes below describe the constrained
version.

The two sentinel-terminated effect lists now match in C at the native
544-byte extent. The remaining-list count is decremented only at a
sentinel. Node effects use their current state; part effects delete on
a negative count and decrement a nonnegative count before drawing.

Each rotation branch gives its complete matrix its own lifetime. The
existing VU store writes all four quadwords; the setter immediately
consumes that matrix. The localized input-only store-address constraints
preserve the native distinction between the VU store's held address and
the setter's directly formed stack argument. Omitting only the two
constraints makes both setters use the held register instead. No extra
memory access, invented operand, or unit flag is involved. The constraints
and native countdown/divisor allocations describe compiler behavior,
not historical source spelling.

### Tama sound quotient reconstruction

The guarded `fldRunTamaSe` draft now gives each sound block an ordinary signed
32-bit `volume` local for the product divided by 128, before passing
`volume / 2` to the unchanged sound call. Native code performs those two signed
round-toward-zero divisions separately. The previous single expression let
this compiler combine them into division by 256. The real quotient local
restores the native 968-byte size from 920 bytes without constraints,
volatility, extra memory accesses or a changed numeric operation.

The target-active reconstruction improves from 63 matching instruction words
(out of 230 emitted) to 162 matching instruction words out of 242 native words. It is still nonmatching:
aggregate-copy scheduling and ordering, six quotient-allocation/order words
per sound block, and target-active rodata ownership remain unresolved. All
38 existing matched text functions remain exact in the qualified quotient
context. This is not an exact owner or matching-credit promotion.

The actual frame-window scans, strict comparisons, pose handoff, distance
call, signed volume-table loads and first-match breaks are unchanged. Actual
body callback fixtures pass 300,000 cases each at O0, O2 and UBSan, using the
provider's bounded distance range and all three frame tables. Plain/dumped
raw compiler assembly and objects agree in both production and SKIP contexts;
the guarded-only source edit leaves both baseline production outputs byte
identical. Assembly fallback remains active.

The qualified first RTL dump already contains shift-by-eight lowering for the
single expression, versus shift-by-seven and then shift-by-one for the scoped
quotient. Thus the key distinction precedes instruction scheduling; the
remaining allocation/order differences are separate.

## Elevator floor transition delays

The retained floor-number routine copies six signed timing values
from `0x00530F40` before indexing them with the nearer floor distance,
capped at five. The C initializer owns the 24 bytes copied by retail.
The eight zero bytes before the independent 16-byte-aligned jump table
are not part of the timing array. The original routine and its separate
`NON_MATCHING` draft stay unchanged.

## fldRunDanteSetModel (field/fldTest, 0x5CC)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 122 of 370 words differ (1480 emitted bytes against 1484 native). The
notes below describe the constrained version.

All 371 of 371 words match in the 1,484-byte production body. Using the
existing aligned axis object and concrete VU0 load/store helpers preserves
the native quaternion path. The short-lived motion and mark arguments
keep their native register homes; the persistent work base is callee-saved
and remains the same game object through the frame and lighting updates.

The gunlight fade only halves the positive counts below four. Scaling by
14 first yields an even low word, so signed division by two gives the
native shift. One signed alpha local serves the shadow draw and, after
reassignment, the screen flash. This preserves the saved home and the
native X load order without an additional constraint on that draw.
The empty operands constrain only the actual native values. They add
no instructions and do not assert a general memory barrier.

## fldRunTamaSe (field/fldTest, 0x3C8)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 3 of 242 words differ. The notes below describe the constrained
version.

All 242 of 242 words match in the 968-byte production body. The first
40-byte frame copy uses the compiler's block-copy builtin; ordinary typed
aggregate copies take care of the other two frame arrays and the 20-byte
volume table. All four source objects and their owned data are unchanged.
The mix of copy forms preserves the native scratch allocation and order
without extra reads or writes.

Each animation still picks its first matching frame window, then obtains
that actor's position through the native VU0 handoff. The distance factor
and signed table value form the same product, rounded toward zero at
each of the two stages (divide by 128, then divide by two). The actual
rounded numerator and final volume calculation use short local register
bindings; neither value is held across a call. No empty operands remain.

## Shadow-edge position storage

The shadow draw routine indexes both grids as 26 rows of 26 vectors.
A cell is a full 16-byte VU vector, and each array starts on a
16-byte boundary. The two native zero-fill arrays begin at
`0x558130` and `0x55AB70`; together they take 21,632 bytes and
end at the untouched `fldRun_Dante` object at `0x55D5B0`.
The C source adds no instructions or initialized bytes and leaves
the shadow draw code and mesh tables unchanged.

## Shadow triangle and edge scratch storage

`fldSdwTriangles` at `0x5574E0` stores 50 triangles, each comprising
three packed XYZ positions (36 bytes per triangle). The original shadow
draw body clears all 50 records and reads the nine coordinates as floats.
`fldShadowVertexTable` at `0x557BE8` is a 26-by-26 edge grid: the
original code computes a 52-byte row stride, updates the byte count,
and stores the orientation separately in the next byte. The two typed
zero-fill objects total 3,152 bytes and end exactly at
`fldShadowTable` at `0x558130`. The raw draw vector before the new
storage and the assembly draw body are unchanged.

## fldRun_Dante work storage (field/fldRunDanteStorage, 116 bytes)

The field chase routines share a writable record at `0x0055D5B0` for
position, motion, route, and state. The existing record type and its users
are unchanged. Its shared declaration and C definition now own the 116
native zero-fill bytes through `0x0055D624`; the four bytes before the next
work symbol remain in the raw suffix.

The explicit BSS placement gives the linker the input section for this
exact extent. A tentative definition without it goes to COMMON with
the stock compiler. This creates no initialized data and changes no
game instructions or runtime initialization.

## Field effect resource storage (field/fldRunEffectResourceStorage, 320 bytes)

Eight existing resource records occupy `0x0055D628` through
`0x0055D768`. The resource loader initializes them, and the two effect
lists refer to the same live handles, counts, and placement values. The
existing record type and all readers and writers are unchanged.

The typed BSS definitions replace only these native zero-fill bytes. The
four bytes before the bank and the raw storage beginning with
`fldWaveBuff` after it stay in assembly. The explicit BSS section keeps
the stock compiler from emitting tentative definitions as COMMON.
No game instructions, initialized data, or runtime initialization change.

## fldRunDanteGun2 (field/fldTest, 0x40C)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 235 of 256 words differ (1024 emitted bytes against 1036 native). The
notes below describe the constrained version.

**Matched: 259 words / 1,036 native bytes at 0x0011D938.** Copy the
six-frame table and the six used marks as typed aggregates. Aggregate
assignment of the frame table preserves the native counter load between
the two copies. Both original ROM symbols stay at their original
addresses and extents (24 and 32 bytes); the mark table's two trailing
zero words remain resident but are not copied. This is not a second
private copy of the data.

The shot window uses the ordered comparisons old < frame and
frame <= now. Update the light and flag even when cooldown suppresses
the shot. Read the shield bit again after the first RNG callback: the
pre-RNG flag is not a substitute. Distance was captured before the turn
callback; the frame window is read after it. Thresholds are ordered
compound distance/roll checks, not exclusive distance buckets. An
unsuccessful distance/roll pair falls through to the next tier, with the
ordinary final roll-under-50 test. After damage, each effect coordinate
is loaded after its own RNG callback. The mark effect requires the
original successful model provider; that path calls sdfModelMakeMarkPos
to load VF10, then uses the existing VU0 store macro to initialize the
16-byte-aligned local vector before reading any of its coordinates.

Localized compiler homes keep the real brightness and active constants
in separate saved registers, the initial roll in its native argument
register, and the true far-distance roll and comparison in separate
temporary registers. These are post-RNG values, with no fixed volatile
value retained across a call. The initialized final fallback value and
the boolean it consumes are held locally for the native conditional
move. The empty templates emit no instruction and are not memory
barriers or evidence of original source spelling.

The complete affected owner has 45 exact functions, no data-context
diagnostics, and 27 target relocations verified at their original linked
operands. The typed symbols and allocated data are unchanged. The
host callback fixture checks control and effect ordering, RNG callback
mutations, and shot windows; it does not substitute for EE code or
the literal retail image check.

## fldRunDanteGun1 (field/fldTest, 0x45C)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 246 of 276 words differ (1104 emitted bytes against 1116 native). The
notes below describe the constrained version.

**Matched: 279 words / 1,116 native bytes at 0x0011D4D8.** Keep the
two named four-word ROM tables in place and copy each as a typed
aggregate. The native movement path uses the captured pre-turn distance
and enters only above 100.0f. Capture the sine angle before calling the
provider, then reload speed and X after that call. The cosine argument
uses a fresh angle load, and the Z update uses the speed reloaded after
cosine. The degree denominator is held in its real saved float register;
the first angle uses the outgoing FPU register and is not used across
the call. The exact linked pi load reads the resident float literal.
The movement update precedes the frame-window snapshot.

The shot path uses the same threshold, cooldown, flag reload and VU0
success rules as Gun2. The combined owner retains all four ROM symbols,
unchanged allocated nontext data, and unchanged peer text and ordered
relocations. The 57 original linkage operands are resolved and checked
at their original offsets, including the linked pi literal. Plain and
unhooked dump builds have identical instruction assembly apart from
source provenance, and identical allocated output, typed symbols and
ordered relocations. The host fixture passed 131,072 state and callback
cases per mode both unoptimized and optimized; deliberate stale shield
and stale speed versions failed.

## fldRunAiCng (field/fldTest, 0x6D8)

Matches all 438 retail words at the native 1,752-byte extent. The dispatch
keeps the original diagnostic objects and provider order. Modes 5 and 6
retain separate found-route and missing-route updates, including the selected
map-cell pointer, route base and unsigned count subtraction. Modes 1, 2 and 8
publish the same final walk-mode and speed fields through the compiler's
shared tail.

Mode 4 probes the second route point only when the cell supplies one. The
collision provider reads and writes indexed XYZ coordinates; the three
scratch objects are real four-float arrays, 16-byte aligned as in retail.
The hit test still chooses the original route or advances to the next point.
Both successful geometry paths observe their actual distance, angle and
positive walk/run speed before entering the shared frame calculation.
The signed frame conversion follows the retail truncation for valid finite
field positions and the assigned 6 or 20 speed, not arbitrary malformed state.

The actual distance and observed speed enter the shared divide in `$f0`
and `$f1`, respectively, after the last geometry call. The found-route
speed and the angle published by the shared block each use an empty
floating-point liveness constraint; only the angle needs the volatile form.
Removing the distance binding, speed binding, found-route speed hold, or
angle hold separately leaves 431, 433, 318, or 434 matching words in the
local controls; only the found-route speed ablation changes the size (1,744
bytes). The fallback speed, route-state pointer, and angle's
physical register need no constraints. The holds emit no instructions,
are scoped to real consumers, and do not cross a provider call.

## Dante movement collision inputs

`fldRunDanteMove` and `fldRunDantePwak` pass real aligned four-float
input arrays to `fldHitChkEnemy`, which indexes the first three values.
Taking the address of a scalar struct member did not give those reads
array bounds, even though the neighboring members were contiguous.
Both callers keep the native XYZ and W initialization, 16-byte stack
slots, and the existing three-float output array.

Both substitutions, separately and together, preserve the entire owner
object. The call sites and linked retail bytes are unchanged. This is a
source correction to functions that already match, not additional coverage.
