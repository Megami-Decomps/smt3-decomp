# Matching notes: newdata/datCalc

## datGetPlayerParam (newdata/datCalc, 0x50)

20 of 20 words match at the native 80-byte size. The getter captures the signed
stored parameter and subtracts the returned Hearts bonus only when the unsigned
equipped-Hearts byte is nonzero. The existing bonus API receives the signed low
bytes of both arguments. The raw parameter address uses the full input index;
it is not narrowed to the callback argument width. No new index check is added.

The six player parameters start at offset 0xA6A in global work. The byte
address follows retail EE32 address arithmetic. Known direct users pass zero,
four or five; the script wrapper passes its integer through without validation.
This recovery preserves that contract and does not promise that out-of-range
indices are safe. The stored value is captured before the bonus provider runs.

The whole owner and the linked retail image match, with no compiler constraints
introduced by this recovery.

## datGetSkillKouka (newdata/datCalc, 0x3F8)

254 of 254 words match in `9b5853f0` (1016 bytes). The earlier private
ordinary-C draft was 243/254
words exact; that residual is retired. A localized empty read/write constraint
on the real selected dispatch type holds it in `$5` immediately before the
switch. The binding ends before any case calls. Ordering the existing type
and current-value initializations resolves the remaining two scheduled words.
This target-specific allocation aid is not a claim about original source
spelling; the ordinary bridge without the constraint remains nonmatching.

The complete owner passes 78 match, 0 differ. Both dispatch tables, the exact
jitter literal `0x3d4ccccc`, full owner text, rodata and lit4, and the complete
retail image were verified. Actual published source receipts and the next
no-op build also pass.

## datBossRashGetRec (newdata/datCalc, 0x108)

66 of 66 words match at 264 bytes. In the `type == 0` branch, an ordinary
local result starts at 999 and is replaced by the signed 16-bit record when
`best > type`. The dominating branch proves that comparison equivalent to
`best > 0`; other type values remain unrestricted. The default has a genuine
return consumer when the stored record is nonpositive. No dead initializer,
artificial consumer, compiler constraint, type or provider change is added.

The original singleton emits 268 bytes with 17 differing words and retains
999 in an extra saved register. The branch-local result and native comparison
operand produce the exact 264-byte output. This describes observed output,
not an unverified internal optimization mechanism. The type-one callback,
its subsequent global reloads, the other-type return and loop behavior stay
unchanged.

Independent semantic review and canonical complete-owner checking pass
79 match, 0 differ, with owned data exact. Review also exhaustively compares
the changed type-zero selection over all 65,536 signed 16-bit record values;
this is a bounded selection check, not a whole-function execution proof.

Combined local gates pass the retail checksum, 26 tooling test files / 427
cases, all 147 guarded owners / 537 drafts with stable source/compiler inputs,
seven IRX owners, and reconciled production reports.

## Unconditional forward declarations

The existing `s32 datCheckSyojiSkill(datUnitWork_t *, s32)` and
`s32 datAddHearts(s32)` prototypes now apply in every build, rather than only
under `NON_MATCHING`. They exactly match their same-unit providers. Native
skill comparison uses the full integer argument and returns 0 or 1. Hearts
insertion likewise compares the full ID before its byte stores and returns
0 for an existing entry or 1 for an insertion. Ignoring that return in
`datAddItem` does not make the provider `void`.

Only `datGetMaxHp`, `datGetMaxMp` and `datAddItem` gain declaration visibility
before their calls; their existing pointer/integer arguments require no new
conversion. Function bodies, fallback guards, call targets, provider types,
headers and flags are unchanged. Production and SKIP_ASM previously failed
`-Werror-implicit-function-declaration`; NON_MATCHING/SKIP_ASM already passed.
All three complete-owner modes now pass this strict check. The separate
`memset` built-in-type warning remains, so this is not a warning-clean claim.

Paired baseline/corrected builds preserve all five allocated sections,
normalized assembly, ordered non-file symbols and ordered relocations in each
mode: production has 415 symbols / 358 relocations, SKIP_ASM 388 / 334, and
NON_MATCHING/SKIP_ASM 414 / 355. Plain and strict-diagnostic candidate output
also agrees in every mode. Complete retail owner checking remains 79 match,
0 differ, with owned data unchanged; all three guarded drafts still compile.
This is an ordinary truthful declaration correction, with no new matching
credit or compiler-constraint dependency. The paired negotiation-owner
correction is recorded in [NbNegoFlowTwo](../newbattle/NbNegoFlowTwo.md).

## datGetSkillBadKouka (newdata/datCalc, 0x238)

Matches all 142 words at the native 568-byte extent, including the 128-byte
frame. Independent complete-function review accepts the native behavior,
localized constraints and evidence-backed live array capacity.

### Rate/chance phases and live array capacity

The composition separates the initialized `rate` converted from the reobserved
`badlevel` byte from the resulting `chance`. The existing
`FAKEMATCH_ASM_LIVE_F32(rate)` constrains a real initialized input consumed by
both probability arms. Division by 100, affinity multiplication, multiplication
by 100, and the flagged arm's optional 0.7 remain in native order; they are not
algebraically simplified. The existing `FAKEMATCH_ASM_LIVE_MEM` is a volatile
empty `+m` operand on the actual initialized badlevel byte, not an input-only
operand, runtime store or general memory barrier. It prevents reuse of the
sentinel observation so the subsequent real reload is retained. It does not
assert an intervening callback write. No new attribute or compiler flag is used.

With the 12-element array, the rate/chance split removes the interior
instruction differences but leaves 18 frame/save/restore immediates differing
by 16 bytes. The composition uses the already tested 16-element capacity of
the live `s32` candidate array, not a separate unused padding object. The
[pinned reconstructed-HD function](https://github.com/smt-ret/smt3-reconstructed-sources/blob/a03e0353e335f94a74985477d87df4b24aa331cd/src/datCalc.c#L2136-L2341)
explicitly allocates `NewSpecific(s32, 0x10u)` before the same dense status-bit
selection. The pinned [generator's `NewSpecific` handling](https://github.com/smt-ret/smt3-reconstructed-sources/blob/a03e0353e335f94a74985477d87df4b24aa331cd/tools/smt3/smt3dump.py)
interprets its second integer argument as an element count and removes TypeInfo
suffixes. This is reconstructed port evidence, not recovered original PS2
source or independent verification of the original HD allocation helper. The
[generator input notes](https://github.com/smt-ret/smt3-reconstructed-sources/blob/a03e0353e335f94a74985477d87df4b24aa331cd/tools/inputs/README.md)
identify original binary/decompiler inputs supplied separately.

The capacity evidence and a 16-element diagnostic were already recorded in
November 12 work; this is a new composition with the rate/chance split, not a
new discovery or a capacity sweep. The scan still visits only indices 0 through
11 and initializes only the selected prefix. Capacity 16 introduces no reads,
stores, initialization, pointer escape or changed RNG/loop bounds. Native
candidate stores occupy SP+0 through SP+0x2C and saved registers start at
SP+0x40. That frame is compatible with the capacity, but does not independently
prove the original allocation or spelling.

### Semantic scope and earlier nonmatching controls

All 288 current normal records were inspected; the 12 random-status records
have nonempty low-12-bit masks. This is not a universal table-writer or
valid-index proof. The zero-count native path advances RNG state before its
divide trap; no early return or invented initialized selection is introduced.
Portable modulo-zero semantics and resumption after an exception handler are
not claimed. Existing well-formed work/table object contracts remain; source
and target may alias. Current providers do not mutate those objects, and
badtype and final target-status observations retain their native phases.
Bounded low-16-bit affinity and u8 level keep chance finite and within s32
range. Conversion follows the pinned EE compiler behavior, not a host rounding
claim. The final status comparison remains numeric ordering, not a substituted
bit-overlap test.

Earlier guarded reconstruction reached 103/142 words at 568 bytes with a
112-byte frame and 12-entry array. Its ordinary indexed observations, late
success flag, zero-default affinity and promoted integer snapshot replaced an
earlier pointer/volatile formulation. A separate shared-float alternative
produced 560 bytes, 78 equal words and eight uncovered native bytes. Qualified
unmodified dumps retained its second badlevel load through local allocation,
then deleted it at global allocation/reload; conversion reused the first byte.
The retained integer-snapshot alternative had two exclusive conversion sites
and different float allocation. Neither explained the native frame. Those
negative results are not superseded retroactively by this composition.

The earlier guarded reconstruction's production/retained checks, plain/dump
parity, retail comparison, regression and draft-suite passes remain historical
results for that source. Its inherited `memset` diagnostic was not a
warning-clean claim. They are not qualification of the new composition.
The initial isolated result resolved all 11 relocation/literal sites by
finite attribution, with 81 peer bodies, allocated nontext and ordered
relocations unchanged. Fresh production owner checking subsequently reports
81 matches and zero differences. Production, SKIP_ASM and retained-C contexts
have literal assembly and raw ELF parity across plain, dump and strict builds.
Peer code and data contracts are preserved, including explicit attribution of
SKIP local-call and jump-table shifts rather than a raw-equality claim. Current
guarded-draft and IRX checks, regression suites, generated-source positive and
stale controls, literal retail comparison, checksum and no-op build pass.
These are checks of this source, not reuse of historical guarded-source gates.

## datSetAutoKaifukuSkill (newdata/datCalc, 0x140)

All 80 native words match at 320 bytes. A real typed base for the special
skill table precedes the unsigned slot offset; the two views resolve to
the actual signed halfwords at offsets zero and two within the selected
record. Both loads precede case selection. The function still checks skill
ownership first and dispatches HP-only, MP-only, and dual recovery as before.
The real unit-work pointer stays in a callee-saved register across its
calls. No empty asm operand is required.

Only positive signed divisors are used. The unsigned HP and MP maxima and
both positive results are sampled or calculated before recovery calls; HP
is applied before MP. Callbacks may change the work or table afterward
without changing the already calculated MP amount. Valid successful indices
remain 288 through 382. Known callers use 346 through 350.

Earlier guarded experiments reached 61/80 by putting the dual-increment
arm first. The complete landed owner retains those exact table destinations
and all previously exact peers. Earlier typed-base controls that collapsed
both address views shortened the code and are not retained.
