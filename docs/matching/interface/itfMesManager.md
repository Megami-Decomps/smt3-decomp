# Matching notes: interface/itfMesManager

## DrawSelectCursor (interface/itfMesManager, 0x2FC)

191 of 191 words match at 764 bytes. The selection index is captured
once and the native -1 sentinel returns before allocating a draw tag.
The row terms use the captured index and line count. The first plane
uses two actual position records and four initialized color words.
The first plane is built in ordinary C: initialize its two corner records,
then its four RGBA components. The first draw reads the completed geometry
and color records. No compiler constraint is needed.

The first textured sprite uses the actual coordinate snapshots and
typed UV/color buffers. The overlay consumes the positions after the
preceding texture callback, with the native UV and alpha updates. Coordinate
calculations preserve native modulo-32-bit arithmetic. On a positive timer
the function adjusts both corners and emits the fade sprite between the two
alpha calls. It finally registers the tag on the current ordering table;
its index must name a real table entry.

Provider declarations, initialized storage, frame layout and native
callback-visible reads are preserved. This is a matching reconstruction,
not evidence of original source spelling.

## itfMesMngGetVarLocalize (interface/itfMesManager, 0xAC)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 41 of 41 words differ (164 emitted bytes against 172 native). The notes
below describe the constrained version.

**Matched (2026-11-17):** All 43 words match. The native initial unsigned-byte count is locally constrained to `$4` at its actual zero test; the existing loop still reloads the count. Complete-owner and retail-image checks pass. Earlier measurements below describe the historical draft.

One of thirty-four words matches and the draft emits 136 bytes against
retail's 172, so this is a structural draft rather than a near miss. It is
kept for the data layout it pins down, which took the longest to find:

- The output buffer is `pinst + 0x9F4`, written as
  `(char *)((u8 *)pinst + 0x9F4)`. `itfMesMngSetVar`'s `case 10` reads the
  same address and then `strlen`s it, which is what proves the two belong
  together; the function is `void` and leaves nothing useful in `$2`.
- The source table is in `dds3GlobalWork_t`'s `unk1D7C` padding: two-byte
  glyph pairs at `+0x6604`, twenty bytes (ten pairs) per id, and a byte count
  per id at `+0x6654`. Four ids fit exactly between `0x6604` and `gb[48]` at
  `0x6658`, so the table is `{ u8 ch[20]; } name[4];` followed by
  `u8 len[4];`. Nothing is named in the header yet.
- The body copies each pair into the buffer, emitting the lead byte only when
  it has the `0x80` high bit set, and re-reads the count byte as the
  `do`/`while` bound every iteration.

What the draft cannot reproduce is retail's redundancy. Retail keeps three
separate address inductions stepping by two (the lead byte and the second
byte *twice*, once per arm of the high-bit test), recomputes
`addiu rd, gbwk, 4` and `addu rd, gbwk, (id + 0x6650)` inside the loop, and
carries a dead `daddu $9, $14, $0` copy of the global. gcc shares all of it.
Measured and ruled out: a `u8 *base = (u8 *)DDS3_GBWK + 4;` local with
subscripts (120 bytes), the same with the three offsets as `s32` locals
stepped by two (136 bytes, the draft, and the closest), the full constants
`0x6604`/`0x6654` against the bare global re-read at every use (120 bytes),
and merging the two arms into one `if` plus a shared second-byte store (120
bytes). The `+4` split is gcc's own: retail folds it into the pair address
but leaves it in the count's load displacement, from one uniform source
expression.

### Qualified typed-field control (2026-11-03)

The native size remains 172 bytes. A direct typed view of the same four
20-byte `cNames` rows and four count bytes emits 120 bytes, with only one
word matching the emitted prefix; 52 native bytes remain uncovered. The
full-owner check preserves all 119 existing C matches and their owned data.
This view is supported by the native offsets and the matching `frName`
readers and initializer, not evidence of original source dimensions. A
second control exposing the already documented name-bitmap/code fields in
the prefix is unchanged. Keeping a real output index, as in the matched
`frGetCNameFRQ`, emits 140 bytes and remains 32 bytes short. None is promoted.

Plain and diagnostic builds of the first typed control agree on all four
allocated sections, 499 non-file symbols, 493 ordered relocations and
normalized assembly. Initial RTL already contains the retail-like work-plus-
four decomposition and offsets `0x6600`, `0x6601` and `0x6650`. Thus the
missing operations are not evidence that the field layout is wrong.

The loop dump identifies the loss: it hoists the work pointer, work-plus-four
base and count address, then combines the two tail-byte address inductions
with the lead-byte induction. The lead load becomes a minus-one displacement
from the shared tail pointer. Retail instead retains three separate
step-by-two inductions and repeats the base/count-address arithmetic in the
loop. This is a qualified loop-optimization boundary, not a scheduling or
register-order diagnosis. No artificial pointer anchor, volatile RAM access
or compiler flag change is justified by this negative control.

### itfMesMngGetVarLocalize, three inductions (2026-11-04)

Separate `lead`, `tailA` and `tailB` variables for the two arms, each stepped by two, with the global read at every use, give retail's three inductions and a 152-byte function against 172 (the earlier draft was 136). Still missing: the per-iteration `daddu $9, $14, $0` copy of the global, and the count address (`$13`, constant) added to it inside the loop. A local `work` pointer, a per-iteration `w = work` copy, and `(work + count)[4]` as the bound each emitted 148 to 160 bytes and moved the inductions back together. The output buffer is now `itfMesMngVarText`.

### Localized-name native loop and allocation recovery (2026-11-14)

The guarded draft now emits the full native 172 bytes, with 39 of 43
positional instruction words matching, up from the preceding 19/43 draft.
It remains `NON_MATCHING`: the first count-address calculation, output-base
construction and count-byte load still differ in ordering/register assignment.
The loop and exit from offset `0x1c` onward match retail.

The real saved work pointer is initialized from the working pointer and
consumed by each iteration's refresh. Local empty constraints retain that
pointer and the genuine output pointer before the first count test. They
emit no instructions and introduce no memory barrier or access. The native
saved-global copy is not a dummy consumer: it supplies the next iteration's
base. Separate tail offsets occupy `$10` and `$6`; initial count `$6` is
copied to the loop count before the tail offset is initialized, so those
lifetimes do not overlap. Initializing the independent tail offsets in native
order retains the native copy. These are target-specific reconstruction aids,
not evidence of original source spelling. No function call crosses a binding.
Pointer expressions, access widths, glyph branches and count reloads remain
unchanged; no bounds or volatile accesses were introduced.

The full guarded owner retains 119 exact C functions and owned data. A
target-only active check differs only in this function and its relocation/
full-context checks. Plain versus diagnostic complete assembly and raw object
parity passed in normal, `SKIP_ASM`, and `NON_MATCHING` plus `SKIP_ASM` modes.
One million randomized modeled four-row cases with counts zero through ten
also preserved all 64 output bytes, including untouched guards, under ASan
and UBSan. That bounded comparison is not an exhaustive input-domain proof.

Controls: binding the output directly to `$7` regressed to 164 bytes; explicit
initial count-address binding retained 39/43 and did not solve the scheduling
frontier. Further work should explain the four entry differences rather than
repeat those controls or change the correctly emitted loop.

### Localization entry scheduler priorities (2026-11-14)

The retained 39/43-word, 172-byte draft's four entry differences are not merely
source-order or register-allocation ties. A qualified observation of the pinned
2.96 compiler in the complete `NON_MATCHING` + `SKIP_ASM` owner records the first
scheduler comparing the output-symbol HIGH (UID 13, priority 3) against the
count-address addition (UID 34, priority 4). The addition wins at the priority
tier, then the HIGH issues in the other slot at clock 2. At clock 3 the count-byte
load (UID 40, priority 3) similarly outranks output-symbol LOW (UID 14, priority
2). Neither deciding comparison reaches the dependent-count or final-order tier.

The qualified dependency dump gives HIGH → LOW → real output-live operand,
while count-address → byte load → zero-count branch carries the longer load
path. The byte load has measured cost 2; the branch has priority 1. These facts
explain why declaration shuffles and direct count-address allocation did not
repair the two exchanges. They do not prove which source spelling produced the
retail order, nor justify adding a fictitious dependency or binding a synthesized
symbol high half. Local allocation's reversed temporary assignment remains a
consequence to test after an independently justified scheduling change.

Qualification: ordinary wrapper/direct command equality, direct plain/dump
whole-owner assembly and object equality, observer/unobserved equality for six
artifacts, and unchanged hashes for the 856-file input closure. The 866-event
observation is scoped to this frozen source and retained compile context, not a
blanket claim of observer neutrality. No matching credit or source change.

## Message selection rectangle indices

The selection rectangle fan consumes four vertex and four color indices.
Each array is followed by four separate zero alignment bytes.

## Message inspector startup state (interface, 12 bytes)

The writable message inspector begins at cursor zero, normal mode, and
with no linked message. The allocator, menu update and reset paths
all consume the same three-word typed object. The following raw zero
word belongs to neither this object nor the next message-menu table.

## Message-manager pool storage

The native manager at `0x56BE60` has a 0x20-byte header followed by 128
0x14-byte list nodes. Initialization passes the complete node array and
links all 128 entries. Each message-state pointer is at node +0xC.
The getters and setters now use that actual member instead of indexing
a second array from the first node's state pointer. The link helpers
share the actual node and pool declarations with their callers.

The typed zero-filled manager ends at `0x56C880`, where the separate
`itfMesMngVarText` begins. Existing state accesses, callback order and
trusted window-index contract are unchanged. This recovers 2,592 bytes of
runtime storage without counting them as code or initialized data.
