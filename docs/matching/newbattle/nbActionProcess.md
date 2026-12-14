# Matching notes: newbattle/nbActionProcess

## CheckAction_READY (newbattle/nbActionProcess, 0x3EC)

251 of 251 words match at 1004 bytes in ordinary C. A genuine completion
result starts at zero for states 0/1/2/3/default and incomplete timer state 5.
Failed MIDI readiness exits state 0 before setup. State 2 explicitly selects
sequence 3 when a bed file exists, otherwise 5. State 5 sets completion to
one before signed-halfword command dispatch, including out-of-range commands;
the native case-body order is 0/1/5/6, 3/8/9/10, 2, 4, 7. An unknown command
therefore completes without inventing a sequence transition.

The timer test retains the unsigned16 conversion of signed16 seqtime and the
actual timer type. Timer is reloaded after SetNextActionSeq, preserving its
callback observation. Calls, strings, memory widths and ordering remain
native; p2sdSetPcmBuffer keeps its real void(s32,s32) contract. No constraints,
asm, artificial dependencies, layout or provider changes are needed. This
establishes reconstructed behavior and exact code, not original spelling.

Independent complete-owner verification gives 81 match, 0 differ, including
all 80 peers and owned data. Retail checksum, 427 tooling tests, guarded EE/IRX
and report gates passed. Source `5b974641e1ba11de26e10789bf84e2311d0fe9dd`
has green exact-source CI
[41050483841](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41050483841).

## CheckAction_COMM (newbattle/nbActionProcess, 0x354)

213 of 213 words match at 852 bytes. Native signed16 command loading followed
by an unsigned <9 guard excludes negatives and commands above 8: those paths
do not select a sequence or set result/close, though the final sound may play.
Cases 2/3/7/8 select sequence 7 and set close/result. Case 1's special skill
IDs DE/DF/E2/E3/E4/E5/E6/FC perform their updates, then genuinely fall through
to case 5. After nbSetActionCommand, command and index are freshly loaded
through the preserved original work pointer. After the item helper, debug
printing observes a fresh index; the helper's full signed32 skill result is
not narrowed. Current status and party are observed after the error helper.

Three real sequence-5 arms remain distinct: party flags 6, missing targetarea
bit 1, and targetarea mask 0xC; otherwise sequence 6. The actual skill stride
60 and byte +9 target area access are unchanged. Debug/error handling,
post-sequence status reads and sound-then-close-then-return ordering remain
native, without volatile traffic or invented defaults.

Two minimal live-value bindings remain, with no empty or instruction-emitting
asm. Close in `$20` is initialized zero and consumed by the final guard;
this callee-saved register is saved/restored across its actual calls. The
case-5 `$5` index is u16 widened to s32, feeds the ordinary skill assignment
and item-helper argument, and is dead before the call can clobber it. Later
index reads are new observations, not uses of that bound value. Independently
removing close binding changes nine allocation words at unchanged size;
removing index binding yields 860 rather than 852 bytes. These measured local
aids establish neither original spelling nor an untraced compiler mechanism.

Independent complete-owner verification gives 82 match, 0 differ, preserving
all 81 peers and owned data. Retail checksum, 427 tooling tests, guarded EE/IRX
and report gates passed. Source `b2ad5f7a1ab45adc298969a021f4fe0d75693306`
has green exact-source CI
[41052309663](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41052309663).

## CheckAction_CHECK1 (newbattle/nbActionProcess, 0x28C)

163 of 163 words match at 652 bytes in ordinary C. The actual signed-halfword
command switch copies for commands 0/3; command 1 clears indices 0x31/0x32,
retains previous memory for 0xA4..0xA6 and 0xF7, and otherwise copies. All
other commands, including negatives, clear. Unsigned16 subtraction casts
preserve native modular range tests over the full index domain. Both real
clear-call sites remain, with no widened fields or invented bounds.

Printf precedes fresh command/index and action status/data observations.
Form/time/death checks retain callback-sensitive reloads, and packettime
remains unsigned for its comparison/decrement. Providers keep truthful types;
the final return/next sequence remain 1/20. Source/destination memory fields
are actual disjoint members, not fabricated views. The now-owned printf string
is its actual literal; final whole-owner checking resolves ownership without
the discarded private promotion wrapper's inactive-fallback sharing artifact.

The switch-only control has the native size but ten differing load/store
words. Qualified paired regmove/sched1 observations guide two natural
increasing-address source-order changes. In null-work initialization, the
last actual data-pointer use changes from the 0x5A store to the 0x5C store;
sched1 moves that last-use store first, yielding native 0x5C/0x56/0x58/0x5A
order. In command-memory copy, the last actual pointer use becomes previous
form at 0x78 rather than previous area at 0x76. Final sched1 loads current
area/form at 0x6E/0x70, then stores 0x72/0x78/0x74/0x76, exactly native.
These are observed pass outputs and genuine last uses, not a guessed internal
scheduler priority or original-source claim. No extra access, consumer,
constraint, binding, volatility, ABI change or artificial dependency is added.
The owner's pre-existing unrelated bindings remain unchanged.

Control and final each independently pass full-owner plain/dump normalized
assembly, allocated-section contracts, relocations and function-inventory
parity. Bounded classification models pass 851,968 implementation cases and
1,310,720 independent-review cases spanning all u16 indices or all s16 commands
against representative values of the other variable. They test clear/copy/
retain decisions, not the exhaustive Cartesian product, callback execution
or arbitrary-memory behavior; exact accesses and call ordering remain required.

Independent complete-owner verification gives 83 match, 0 differ, preserving
all 82 peers and owned data. Retail checksum, 427 tests across 26 tooling files,
148 guarded owners / 551 drafts, seven IRX owners and report gates passed for
source `43b917262373f48e4cc269a792e472cd19ad0595`. Exact-source CI
[41072560237](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41072560237)
completed successfully, with every actual step passing and none skipped.

## CheckCounter (newbattle/nbActionProcess, 0x238)

142 of 142 words match at 568 bytes. A signed switch on the masked status
preserves all 4096 values and native balanced rejection of 1,2,4,0x10,0x80,
0x100,0x400; zero and other combinations proceed. Counter initializes only
after rejection, before every use. An early zero-counter return precedes the
real action/printf success tail. The existing sentinel loop already supplies
native induction, not a newly invented loop. Arrays remain skills[4] with
-1 sentinel and counters[3]; the sentinel stops before a fourth counter access.
Skill callbacks precede denominator reads; party indices retain post-callback
observations. Signed division, including the native zero-denominator trap,
is not clamped or repaired. Actual constant/string ownership checks pass.

The typed-address control is 568 bytes with two differing words: it combines
the base to datSkillTable+0x3F08 and loads offset zero. Retail instead starts
from the actual special subarray at +0x4808, adds skill*8 and loads at -0x900.
Final source expresses this as unsigned32 integer arithmetic from the real
subarray base, adding the skill offset then subtracting 0x120 records. Only
the final valid address becomes a datSpecialSkill_t pointer and reads its
signed16 n member. There is no intermediate invalid C pointer, fabricated
offset pointer, false extent or altered field type.

This is explicitly pinned EE32, not portable ISO-C provenance reasoning.
Compiler assertions establish four-byte pointer/u32 representations, eight-byte
records and n at offset zero. The real array has 95 records; actual skills
0x133/0x132/0x131 yield indices 19/18/17. At the retail table location the
integer operations do not wrap, and every final pointer is aligned inside
that real array. Intermediate integers need not themselves designate objects.
The pointer/integer conversions remain target-specific implementation behavior,
not a historical-source claim or general portability guarantee.

Qualified paired expansion/CSE/combine observations explain the difference:
typed control subtracts 2304 before the variable offset and CSE records the
combined symbol+0x3F08; final adds the real offset first, and combine folds
its later subtraction into the actual signed-halfword memory operand. Each
complete-owner plain/dump pair passes normalized assembly, allocated-section
contracts, relocations and function-inventory parity, independently rerun.
No constraint, binding, extra consumer, volatile, alias or provider change
is introduced. Bounded models cover all status halfwords and the three actual
addresses; they are not whole-target execution or arbitrary-input proofs.

Independent complete-owner verification gives 84 match, 0 differ, preserving
all 83 peers and owned data. Retail checksum, 427 tests across 26 tooling files,
148 guarded owners / 550 drafts, seven IRX owners and report gates passed for
source `0e182dd0654b7576aead7a4f983de7b6b5c25f38`. Exact-source CI
[41074871555](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41074871555)
completed successfully, with every actual step passing and none skipped.

## CheckBinjoNego (newbattle/nbActionProcess, 0x258)

150 of 150 words match at 600 bytes. Independent ordered form/party flag tests
preserve every bit pattern; the signed party-index test rejects >=4, not
negative indices. Moon precedes the fresh work observation for Talk, whose
actual result is returned only on its zero edge. Iteration remains 4..13.
The per-iteration form pointer is a real snapshot across callbacks; success
reloads current action data/party while taking partyindex from that saved
form. Push and printf each observe the current form index. The real limit
100 feeds both boosted rate and RNG bound, without an invented consumer.

Initial, form and party statuses remain separate locals. Shared-status spelling
also matched but was unnecessary, so no phase-reuse dependency is claimed.
Diagnostic address and mask constraints were removed independently without
losing exactness; no new constraint, binding, volatile or alias remains.

Address arithmetic starts with the signed16 index scaled by the real unsigned
sizeof(nbParty_t), adds the actual array base in unsigned32 arithmetic, and
forms only the final typed pointer. Pinned probes establish four-byte pointer,
u32 and size_t, 128-byte party records and the actual halfword flag at zero.
This preserves EE32 LH/SLL7/ADDU behavior without an intermediate invalid C
pointer, fabricated offset pointer or false extent. Valid final accesses retain
the original precondition: arbitrary signed indices are not promised safe,
and this is not portable ISO-C provenance reasoning.

The typed-address control differs only in using ordinary array indexing and
leaves seven target words different. Qualified expansion observes final
offset-first versus control base-first addition and actual index/base load
order. Local allocation assigns final pointer/status to hard2/hard3 versus
control hard3/hard2. Both full-owner plain/dump pairs independently pass
normalized assembly, allocated-section contracts, relocations and function
inventory. These are observed lowering/allocation facts, not an unseen
comparator rule or original-source claim. Earlier data diagnostics were
secondary to incomplete target relocation recognition; exact target passes
unchanged owned-data checks without new imports or manufactured literals.

Bounded models pass 196,608 single-field flag/stage predicate cases and 262,144
low32 address cases over all index patterns and four representative bases.
They do not prove all state combinations, callbacks, pointer validity or
whole-program execution. Independent complete-owner checking gives 85 match,
0 differ, preserving all 84 peers and owned data. Combined retail checksum,
427 tests across 26 tooling files, 147 guarded owners / 547 drafts, seven IRX
owners and report gates passed for source
`b362bd871f355c758be545f97a43237e7f324ead`. Exact-source CI
[41078870717](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41078870717)
completed successfully, with every actual step passing and none skipped.

## SetAction_CHECK1 (newbattle/nbActionProcess, 0x34C)

211 of 211 words match at 844 bytes. The living-actor timestamp retains the
GetAllEndTime snapshot, then performs GetAllUnlockTime but discards its return.
End plus actual motion delay supplies the three packet consumers; it is not
unlock time and is not recomputed after SetTimeList. Earlier unlock still
supplies the dead-formation loop timestamp. Callback-sensitive form/motendtype
reloads and final recheck remain native. Independent loop guards consume the
real status snapshot without combining mask 0x41. The loop stays 0..15; form
addresses use the actual EE32 base/index/240-byte stride and only form the final
valid typed pointer, with no invented bounds or portable-provenance claim.

Three localized empty identity regions act on initialized actual values:
frameScratch `+r` retains the real previous delay on the conditional-move path;
block-local motionMode=2 `+r` feeds the actual first comparison without keeping
that constant through the join; actual signed16 motendtype `+m` at the join
inhibits reuse of its earlier load, preserving the native second halfword
read. The last operand is an identity, **not an invented field write**. Empty
templates emit no instruction/store and assert no global memory barrier.
There is no fixed register binding, false volatile or altered provider ABI.
These are explicitly compiler reconstruction aids, not historical source facts.

Final scratch phases are genuine and disjoint: initialized 0/3 supplies motion
delay, then a fresh packettime-10 definition supplies the later stock-panel
fade clamp. Qualified local-allocation RTL marks pseudo88 dead at its end+delay
consumer UID631, redefines it at UID825, and marks it dead after clamp use
UID848. No value or artificial consumer extends across that phase boundary.
Unsigned packettime arithmetic and explicit unsigned end+delay preserve native
modulo32 operations before target s32 conversion and signed clamp; no timestamp
range assumption is invented. The skipped native delay-slot assignment on a
no-consumer path has no observable effect.

Qualified ordinary GCSE propagates scratch to zero and CSE removes the second
motendtype load. Final retains the real scratch arm, second halfword load and
fresh later mode constant. Independent final/ordinary complete-owner plain/dump
comparisons preserve normalized assembly, allocated-section headers/contents,
relocations/symbol contracts and function inventory. These are actual pass
observations, not an unobserved comparator mechanism. Reduction removed an
unnecessary fixed mode binding; combining the separate initialization operands
regressed allocation. No broader barrier or extra field store replaces them.

Independent complete-owner verification gives 86 match, 0 differ, preserving
all 85 peers and owned data. Retail checksum, 427 tests, 147 guarded owners /
543 drafts, seven IRX owners and report gates passed for source
`df2cf13c91edaa9dfdc6dcae1a91b1a96290d359`. Exact-source CI
[41088837974](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41088837974)
attempt 1 completed successfully, with every actual step passing and none skipped.


## CheckAction_ESCAPE (newbattle/nbActionProcess, 0xE4)

57 of 57 words match at 228 bytes in ordinary C. Keep the first successful
case's actual `SetNextActionSeq(a, 0x12); return 1;` inside case 1 instead
of reaching the common success tail with `break`. The second case retains
that common tail. Reverting this one arm gives 48 of 57 words at the same
size; spelling both success calls locally also matches but is unnecessary.
No binding, empty constraint, type change, extra operation or artificial
consumer is needed.

Qualified stock compiler outputs show why the two source-level call sites
matter. Initial RTL has a first-case copy into `$4`; CSE removes that copy
because the incoming action argument is already there. The life pass keeps
`$4` live through the dispatch and case-one end-type test, whereas the
common-tail-only control marks it dead at its entry copy. The two compare
constants therefore use native `$5` instead of clobbering `$4`. Both real
success calls survive scheduling and allocation; `27.jump2` merges them.
The remaining argument scheduling and branch destination then agree with
retail. These are paired compiler pass-output observations, not a claim to
have recovered historical source spelling or a hooked allocator decision.

The selector still converts signed-halfword `seqtime` to unsigned16 before
dividing by 15 and narrowing the quotient. Case 1 succeeds only when the
unsigned32 end type is not 3, clears packet time and sets next sequence 18.
Case 2 succeeds only when it is 3, stores packet time 30, fades out, adds
the sound packet, reads the current form and its signed index after those
calls, updates the time list and sets next sequence 18. Other paths return
zero without mutation. Store widths, callback-sensitive reads, original
pointers, call targets and order are unchanged. The existing unsigned
`dds3FadeOut` declaration disagrees with its signed provider, but all four
unchanged positive arguments are representable in both types; this patch
does not introduce or repair that separate declaration debt.

Complete owner: 90 match, 0 differ. Original, target-enabled baseline, final
and both-local-calls sources pass twelve complete assembly and entire-ELF
plain/dump pairs across production, SKIP_ASM and retained-C modes. The two
stock traces independently reproduce their corresponding complete plain
assembly. All 132 initially frozen input hashes remain unchanged. All
95 production, 89 SKIP_ASM and 95 retained-C peers and owned noncode targets
are preserved; production allocated text equals the guarded baseline.
Strict production and SKIP_ASM checks retain the same two inherited
implicit-declaration errors; retained-C strict checks pass. Independent
semantic, owner, parity and pass-output review passes. Integrated retail
and regression checks remain separate publication gates.


## CheckKoketaNego (newbattle/nbActionProcess, 0x1CC)

115 of 115 words match at 460 bytes in ordinary C. Express the two entry
rejections as separate returns, initialize the candidate count only after
those guards, test the two formation bits separately, and dispatch the six
excluded statuses with a sparse switch. The party flags use one real u16
snapshot. Form the party address from its actual signed slot offset plus
the actual array base through the existing EE address macros, as the matched
CheckBinjoNego sibling does. No constraint, type, declaration, qualifier,
layout, provider or compiler-flag change is needed.

Each meaningful reversal loses exactness. Combining the entry guards gives
408 bytes with 4 matching words; moving count initialization back above them
gives 94 of 115 words matching. Combining the formation bits gives 452 bytes with 25
matching words. The flat status inequality chain gives 420 bytes with 46
matching words. Direct typed party indexing preserves the native size but
changes six words at +0xA0..+0xB4. A redundant u16 mask conversion and its
intermediate local are unnecessary and were removed from the final source.

Qualified stock loop-pass outputs show the combined-entry control's loop
ignored for multiple entry points. The separate-guard form has a recognized
60-instruction loop, moves the status constants and strength-reduces the
actual 240-byte formation stride into a 960-initialized induction value.
The second loop pass recognizes that induction value and moves the remaining
constants. These are observed compiler pass outputs with complete-output
parity, not a hooked allocator claim or historical-source assertion.

The scan still covers formation slots 4 through 13. It rejects absent or
nonparticipating formations, absent parties and flag 0x20, then preserves
unit lookup before the time-list death check. The captured formation pointer
survives those calls; its party index is read again only for an accepted
entry. The masked unsigned-halfword status excludes exactly 1, 2, 4, 16,
256 and 1024. At most ten entries are stored in the existing 32-byte array.
Each entry retains its native low byte, then sign-extends when passed to
nbPushAction. Empty lists return zero without RNG or action calls; otherwise
the real modulo RNG selects an initialized entry, followed by the action,
diagnostic string and return one.

Valid underlying formation, party and returned-unit objects remain inherited
preconditions. The EE32 address form preserves native arithmetic; it does not
make corrupt signed indices safe or prove arbitrary wide-host pointer behavior.
No callback-sensitive read is cached across a call. The current RNG provider
changes only its selected four-word state, and a positive count prevents a
zero divisor and bounds its result.

Complete owner: 91 match, 0 differ. Production allocated code and noncode are
identical to the guarded baseline. All 95 production, 90 SKIP_ASM and 95
retained-C peers preserve instructions and resolved relocation targets. The
SKIP_ASM promotion adds only the target's diagnostic string at rodata +0x78,
replacing eight alignment bytes with the 18-byte terminated string and six
alignment bytes; every later rodata target shifts by 16. The complete data
and relocation mapping is verified, rather than ignored. Retained-C and
production owned data remain identical. Strict production/SKIP_ASM retain the
two inherited setter declaration errors; retained-C strict checks pass.
Complete final plain/dump assembly and entire-ELF parity pass in all three
contexts, repeated with a 305-input source/tool/runtime closure. Integrated
retail and regression checks remain separate publication gates.


## CheckInotiNego (newbattle/nbActionProcess, 0x2B0)

172 of 172 words match at 688 bytes. Keep the entry rejections separate,
dispatch signed command values 0, 1 and 5 with a switch, and test the three
formation bits independently. Capture the formation pointer before unit lookup,
then use its freshly read signed slot with the current battle party-array base.
The existing EE address macros preserve the real unsigned32 offset arithmetic;
they do not establish validity for corrupt indices. The party flag is one u16
snapshot. Matched CheckBinjoNego and CheckKoketaNego provide ordinary-source
precedents for the guard and address shapes, not a compiler trace for this target.

Two localized $2 bindings cover disjoint actual values: the initialized signed
party index and the later loaded party flags. The empty read/write constraint
retains the index until its real address consumer. Neither value is live across
a call, and the empty template emits no instructions. It is not a general memory
barrier, a hardware register requirement or evidence of historical source
spelling. The ordinary source has the native size but differs in eleven words.
The independent final-minus-identity control differs in seven words at
+0x13C..+0x154. Removing only the flags binding leaves five differing words.
Removing only the index binding leaves ten, and a flags-only form leaves seven.
The earlier eleven-word control also unbinds the flags and directly initializes
the party address, so it does not isolate the need for the index identity. No false qualifiers, added
accesses, dummy consumers, declaration changes or compiler flags are used.

The real roll limit supplies both the boosted success rate and the RNG argument.
This produces native MOVN selection without a fabricated computation. Literal
ternary endpoints introduce four additional differing words. These comparisons
establish a target-specific allocation dependency, not an observed internal
allocator decision or a causal compiler hook.

Native ordering remains explicit. Moon age precedes the actor talk check;
command, enemy count and battle state are reloaded after the relevant calls.
The loop scans formation slots 4 through 13, rejects the same formation/party
flags and time-list death result, and reads the actual master-record byte.
Unsigned-halfword HP values promote to signed32, with hp*100 at most 6553500,
then undergo native signed division and threshold 25. The actor flag/id test,
candidate talk check, fresh boosted-state/level reads, modulo-100 RNG, action
push and diagnostic print retain their original order. After pushing, the
formation index and candidate id are read again for the print.

The real providers and allocation sites remain unchanged. Valid formation,
party and unit objects, valid record IDs, nonzero max HP and available action
stack capacity are inherited battle-state preconditions. Unit lookup can
return NULL on invalid or unsuitable state; the native target also dereferences
its result on later paths. This match adds no null check, divisor clamp, made-up
extent or arbitrary-corrupt-state claim.

Complete owner: 92 match, 0 differ. All 95 production, 91 SKIP_ASM and 95
retained-C peers preserve instructions and resolved relocation targets.
Production and retained-C allocated noncode are identical. SKIP_ASM adds the
23-byte terminated target string plus one padding byte at rodata +0x60; the
old +0x60..+0x90 range shifts by 24, followed by eight alignment bytes before
the old jump table at +0x90. The rest shifts by 32, taking rodata from 1584 to
1616 bytes. Every mapped byte and data relocation is checked. Production
replaces only the target-owned D_005438D8 label with the identical compiler
literal; that label has no other source, header or assembly consumer.

Initial baseline, ordinary and final sources pass nine literal whole-assembly
and entire-ELF wrapper/direct/plain/dump comparisons across production,
SKIP_ASM and retained-C. After the historical capture comment was clarified,
the exact final text passes all three contexts again. The final closure checks
317 source/header/fallback/config/compiler/runtime inputs and 22 host paths
before and after execution. Actual compiler, assembler, both loader paths and
loaded libc are covered. No observer, debugger or instrumented compiler is used.
Strict production and SKIP_ASM retain the two inherited setter declaration
errors; retained-C strict compilation passes. The old four PCSX2 vectors remain
historical limited-path evidence, not newly executed tests.

Independent source/native/provider review approves the final source. The
mechanically extracted actual body and an independent instruction-order model
pass 331,072 cases in optimized host and ASan/UBSan builds, with 114,021
successful action paths. A freestanding i386 optimized build repeats those
cases with real 32-bit layouts and unchanged pointer arithmetic; a separate
UBSan-trap i386 run passes 4,096 scenarios. Tests cover exhaustive signed16
command and stage patterns, HP extremes, callback pointer/state mutations and
post-push reloads. The host64 run has different pointer-containing layouts;
only the i386 run establishes the tested 32-bit layouts. Its private shim
substitutes unused 128-bit typedefs with same-size objects because i386 GCC
lacks that mode. Callbacks and RNG are modeled; these are not new EE execution
traces or proof for invalid pointers, zero divisors or exhausted action stacks.
Integrated retail and regression checks remain separate publication gates.

## GetKoukaList (newbattle/nbActionProcess, 0x624)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 326 of 387 words differ (1548 emitted bytes against 1572 native). The
notes below describe the constrained version.

All 393 instruction words match at the native 1,572-byte size and address
0x002518C8. The routine clears the complete output list before the error
exit, picks the hit count from the original skill bytes, and filters the
selected formation slots. The conditional retry carries the actual
selected ID and tested count. The random adjustment, first and subsequent
candidate scans, and hit accumulation retain the native RNG calls and
signed byte reads and writes. The post-filter skill lookups and callbacks
still read the current action and formation records where retail does.

The direct and probabilistic paths keep their real bit seeds, signed row
ordinals and write cursors. The count predicate is separate from the
append cursor and stays live only on the retry path that uses it. Narrow
compiler operands retain these real inputs and outputs; they do not add
reads, stores or runtime comparisons.

The compiler generates the existing 8-entry and 16-entry switch tables
at their native addresses, with all 24 resolved entries identical. Only
the two target-owned fallback object labels disappear from the input
symbol table. Allocated bytes, resolved sites, and all ordered peer
relocations and other typed records are unchanged.

Plain and diagnostic stock compiler output agree. Scoped native replay
covers the real RNG and provider routes and a separate callback-mutation
suite, with ordered output and input reads. The full action-process owner
and all 4,551,696 linked retail bytes reproduce exactly.

## CheckSenseiNego (newbattle/nbActionProcess, 0x12C)

75 of 75 words match at 300 bytes in ordinary C. A roll at
or above the rate returns zero; only a successful roll sets the negotiation
status bit and returns one. The RNG call, earlier gates, and the status
read and write after that call are unchanged. The early exits remove the
fixed return-register constraint without adding another compiler aid.

This was already counted as matched; no game-function or byte coverage is
added.
