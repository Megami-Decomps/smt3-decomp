# Matching notes: effect/effBattleSystem

## effBTLSys_Hansya_Draw (effect/effBattleSystem, 0x2D0)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 112 of 180 words differ. The notes below describe the constrained
version.

180 of 180 words match at the native 720-byte extent. The complete affected
owner matches, and the rebuilt retail executable is byte-identical.

The entry path reads the frame before it copies the three initialized
light pointers. Its localized empty operands reference the real destination,
the live frame value and the initialized first pointer that the copy
consumes. They preserve that load/store and comparison schedule without
emitting extra instructions or accessing uninitialized memory.

The skill-dependent path fills the actual light and model-color records in
native order. The formation and part inputs are refreshed where the native
callbacks require them, and the final frame increment uses the value after
drawing. The vector, matrix and mixed float/register operands belong to the
actual hardware and packet consumers. These are target-specific compiler
constraints, not evidence of the original source spelling.

Ordinary, dump and scheduler-verbose stock compiler outputs agree byte
for byte. Scoped retail-versus-linked checks exercise both palette paths,
the rendering handoffs, and the frames that return early.

### Earlier guarded draft

9 of 180 words match in the retained guarded draft. It emits 688 bytes
against the native 720-byte extent, leaving 32 native bytes uncovered.

`effBTLSys_Hansya_Draw` remains guarded and nonmatching. No qualifier cleanup or branch-local initialization control is retained in source. The three light pointers are ordinary CPU stack objects consumed by `sdf3DMakeLightParallelPacket`; they are not hardware-polled data. Removing their `volatile` qualifiers preserves the native-style twelve-byte aggregate copy and all emitted object contracts, but does not close the match.

The unpublished ordinary control emits 688 bytes against 720 native bytes. The 32-byte deficit decomposes into an 8-byte entry-gate layout difference, 16 bytes in the first skill-selection/initialization region, and two 4-byte address rematerializations. Qualified plain-versus-dump builds show CSE merging each real matrix/position store address with its later call argument: RTL instructions 243 and 368 disappear between jump and CSE, redirecting uses to 123 and 143. Retail materializes separate addresses. This establishes a concrete remaining compiler dependency, not the original source spelling or permission to add dummy traffic.

Declaration-time aggregate initialization adds an extra copy; local declaration ordering, selector locals and an early return remain nonmatching. Those are retained negative controls, not landing candidates. No padding, false volatility, fake barrier or forced register grid is justified.

At the investigation baseline, the guarded owner checks 290 match / 0 differ. Strict retained compilation succeeds; strict normal and SKIP_ASM modes expose pre-existing conditional declaration gaps. This historical result predates the declaration-only follow-up below. There is no new matching credit.

A further ordinary control initializes all 15 real record fields inside each mutually exclusive skill-kind arm and calls the providers after the join. It emits 696 bytes, still nonmatching. Both `2` definitions (RTL 86/153) and diffuse-low definitions (694/688) survive through `25.sched2`; `27.jump2` shares their identical suffix at label 726, leaving 153/688 after the join. Retail shares stores but retains those definitions per arm. Plain/dump output parity qualifies this late tail-sharing observation. This control remains diagnostic, not accepted source.

All 18 calls retain native order, including two skill-ID queries. Formation and part fields are reloaded across callback-dispatching wrappers; the entry frame snapshot gates initialization and rendering, and frame is refreshed after drawing before increment. Packet layout and all float literals remain unchanged. No source/header change is proposed by this report.

### Declaration visibility follow-up

A separate minimal patch removes only four NON_MATCHING guard pairs around
existing memcpy, dds3SetQuake, mdlGetColor and memset declarations. Their
types agree with the actual providers and native call sites; no signature,
body, fallback, header or ownership changes. The later identical mdlGetColor
declaration remains. Hansya and NameText body controls are not retained.

Baseline strict production and SKIP_ASM fail, while strict retained-C passes.
The final declaration visibility makes all three modes pass; full paired
object contracts and normalized assembly remain identical in each mode.
This repairs a compiler-check/source-declaration blocker, not a demonstrated
runtime bug or a blanket warning-free guarantee. Final owners remain 290/0 and 13/0. Full retail byte comparison/checksum/no-op,
450 tests, 817 layout assertions, fresh stable 141-owner/481-draft checks,
seven IRX checks and reconciled unchanged reports pass.

### First-position hardware-handoff control (not retained)

A later diagnostic, motivated by the exact StageLoad hardware-handoff sibling,
changes only the first position store after `effBTLModelGetSphereCenter` to
the existing `SDF_VU0_STOREVECTOR_NOMEM`. The model type-3 dispatch and its
actual quadword consumer are verified; no intervening C access or retained
input pointer exists. The canonical pointer-list qualifiers, other stores and
callback-sensitive reloads remain unchanged.

This restores the real store-address/call-address split: qualified RTL retains
consumer-address instruction 368 through CSE instead of merging it into
store-address pseudo 143. Output uses v0 for the store, then separately
materializes s0 for the call. It remains nonmatching at 696/720 bytes and 10
matching prefix words, versus 688/720 and 9 for the baseline. The 8-byte
growth comprises the 4-byte rematerialization and 4 bytes of assembler branch
alignment. Both complete owners retain 290 matches plus Hansya's difference;
allocated data agrees, and whole-owner plain/dump assembly, sections, symbols
and relocations have parity. This is diagnostic evidence only, with no
retained source change or matching credit. The matrix and second-position
substitutions remain held because their asset-selected PCP consumer contracts
are unresolved.

## func_00174DC0 and eff_174E88 (effect/effBattleSystem, 0xC8 and 0x1A4)

Not matched: the build takes the asm. `func_00174DC0` matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures `func_00174DC0` 28 of 49 words differ (196 emitted bytes against 200
native). The notes below describe the constrained version. `eff_174E88` is not
matched either: its C matches only with the `func_00174DC0` definition in the
same unit, and that function is now asm.

The editor descriptor at D_0031CA50 uses func_00174DC0 as its create callback and eff_174E88 as its update callback. Their declarations now match the established menu contracts, void *(void *) and void(void *). The create dispatcher consumes a pointer result when a source object exists; this descriptor supplies NULL and ignores the result. Its update dispatcher likewise supplies NULL. The create body retains its null return on every path, and both existing direct calls still pass null.

The local effDebugWireframeCylinderDraw declaration now matches the provider's const f32 * parameter. Both owner callers pass &center.x from the unchanged aligned vector object. The cylinder consumes the address only through its actual VU vector loads, with no scalar C indexing across struct fields.

That earlier type-only repair preserved literal complete assembly and ELF
objects in production, SKIP_ASM, and NON_MATCHING/SKIP_ASM. At that
point the retained fallbacks and body gave 290 matching functions; strict
implicit-declaration checks passed in all three modes. The repair itself
did not change runtime behavior or earn matching credit.

Fresh complete-source plain/dump and wrapper/direct comparisons qualify all
three before/after contexts with 21,227 unchanged actual-runtime input files.
The native descriptor and actual callback dispatchers were independently
reviewed. The nearby branch/VU and allocation experiments remain private and
are not part of this contract repair.

**Exact compiler reconstruction (2026-11-19).** Both functions now compile
as ordinary C with localized constraints on the actual light state. The
create path checks the party and formation flags before calling
`mdlGetColor`, then reloads the selected formation's unit after the call.
It packs that unit's ambient and light RGB lanes with the native alpha bit,
clears the three owned selector bytes in native order, and publishes the
model callback's unmodified return value. Its public callback result is
still NULL on every path.

The update path snapshots the formation array before reselection and reads
the live party array afterward. The scan tests the old index before the
explicitly wrapping increment, publishes the next index, and reloads it after
the call. The native lighting callbacks, direction VU load and formation
position copy retain their order. The temporary sphere center goes directly
to the cylinder renderer's VU load rather than a scalar C observer.

Both entry points match all 155 native words, with 292 matching functions
and zero differences in the affected owner. Independent host fixtures
exercise replaced units, party/formation snapshots, both light branches,
selector-byte canaries, and VU handoff values. The narrow constraints
reconstruct compiler behavior, not original source spelling.

## Shock, Bind, and Paralyze sphere parameters

The status-effect constructors pass their original parameter records to
`effBTLBindCreateTrack`, which copies the full 0x4C-byte header before
reading the width, height, cell count, per-cell count, border color and
system mode. At offset 0x18 the native aligned and unaligned copy paths
both preserve four opaque bytes; the observed value is
`{1, 0, 0, 0}` in all three presets, as in the already-matched sphere
families. No separate interpretation for those bytes is recovered.
The four bytes after each header remain outside its C owner.

The call sites and constructor use the same sphere-header type. Direct
compilation preserves allocated bytes, symbols, and relocations of all
nine affected existing owners in production, SKIP_ASM, retained C,
and retained C with fixes enabled. Each new 76-byte record matches
its native data exactly and contains no relocations.

## Status and negotiation effect part records

Freeze, Sleep, Panic, Poison, Curse, Return, Encount, and the three
negotiation effects each own one 28-byte writable part record. The
data/handle lifetime functions receive a count of one; the constructors
read the D3P handle at offset 0x10 or the BED effect handle at offset
0x14. The single filename pointer at offset 4 resolves to its existing
read-only path; no path data moves. The four trailing alignment bytes
per record remain outside the C owners.

The Sleep, Panic and Return pointer words can resemble short ASCII
strings as bytes. The relocation ledger marks only these three
misclassified words as the native filename addresses used by the common
loader. Direct compilation and assembly of the isolated generated
references preserve all ten pointer relocations and the original bytes.

## Battle position provider table

The six slots are selected by the scale kind of the aiming request.
The two party providers ignore the supplied formation and use their
respective battle party instead. Both receive the same formation and
request-pointer arguments as the model and world providers. The last
two slots share the model-mark provider. All six native relocations and
the providers' compiled code are unchanged.

## Debug and field-state storage

The debug formatter writes the player and enemy distance labels at
`0x56A920` and `0x56A940` before publishing their pointers to menu entries
3 and 4. Both are distinct zero-fill 32-byte buffers. The following
storage begins at `0x56A960` and remains raw.

## Saved battle light work (effect/effBattleSavedLightStorage, 100 bytes)

The formation position and the saved parallel and ambient light are three
aligned, full-vector snapshots at `0x0056AC30..0x0056AC60`. The matching
save/restore and debug paths keep the same addresses. The resource at
`0x0056AC60` is the existing 52-byte field-light record: the filter writes
its diffuse and ambient channels and hands the same record to the light
provider. The four bytes at `0x0056AC94` stay in the raw tail.
