# Matching notes: interface/frFont

## frPreCalcStrWidth (interface/frFont, 0xF8)

All 62 native words now match in ordinary C without the former fixed
register. Read the current lead byte, consume a second byte only for a
wide code, and then select the width-table index from that combined code.
The byte cursor, glyph state, provider calls and modulo-32-bit advance
accumulator are unchanged. The complete owner and linked retail image
are unchanged; this removes one grandfathered constraint, not an
additional matched function.

### Historical compiler investigation

Fifty-six of sixty-two words match, at the exact 248-byte size. The
reconstruction is structurally right: the stack `frTextHandle_t`, the
two-byte lead-byte combine, the `code - 0x8080` index formula and every
register but three are retail's.

The six remaining words are two separate things:

- Two words: the two byte stores that seed the stack glyph come out
  `sharedFlags` (`+0x17`) then `fontIndex` (`+0x15`), where retail has
  `+0x15` first. All six source orders of the three seeding statements
  (`fontIndex`, `sharedFlags`, `advance = 0`) give the same pair order, so
  this is not the reverse-source-order store rule; three of the six are 8
  words out and three are 9.
- Four words: the `code < 0x80` flag lands in `$2` where retail uses `$4`,
  which costs the two `sltiu`s and the two `bnez`es that read it. The draft independently allocates the flag and the `addu text, i`
  address temp to the same hard register at different times; the qualified
  trace below corrects the earlier coalescing explanation.
The previous early return for `length == 0` added a third residual: a branch
annulment and duplicated epilogue load. Guarding the conversion do/while with
`if (length != 0)` and keeping one common return closes those two words,
without converting the still-assembly `frGetXShiftLev` callee. Empty strings
still perform the glyph setup and provider queries, then return zero.


Ruled out: the two arms of the index formula written with the store hoisted
into each arm (36 of 62 differ, 8 bytes over), the store moved below both
tests (21 of 62), and `shiftIndex = code - 0x20;` assigned above the test as
a default (8 of 62, identical). Inverting the index test to
`if (code < 0x80) { ... } else { ... }` is what took it from 32 differing
words and one word over to 8 at the exact size: the single-instruction arm
then gets absorbed into the branch delay slot instead of needing a `b` over
it.

Confirmed on the way: the parameters are `s32`, not `u8`/`s8`; retail masks
only at the `frGetDefaultFontWidth` call and stores `$5` raw. The height call
re-reads `glyph.renderValueOrSetupOrShade.setupBytes.fontIndex` from the
stack rather than reusing the parameter. One local serves both the
`code << 8` lead-byte temp and the shift index, which is what puts them both
in `$5`. `frGetXShiftLev` takes a third argument it never reads: it
overwrites `$6` with 1 as its second instruction, and the caller still
computes `i == 0` into `$6`.

### Qualified predicate allocation and seed-store scheduling

An unchanged complete-owner allocation/scheduler observation qualifies against
ordinary, plain, dump and fresh observed output: 5,565 frozen inputs and 28
artifacts agree byte-for-byte, with all four pass gates, normal completion and
owned loopback listener/process cleanup verified. The case records 1,775 events
and 35 exercised guarded hooks. This is exact-case observer qualification, not
a blanket neutrality claim.

The address pseudo98 receives hard2 in local allocation. The real predicate
pseudo116 is still unallocated before global allocation; it is not coalesced
with that address. Its local combine attempts return false. Global allocation
records zero calls crossed, no preferences and conflicts with hard3/28/29;
hard0/1 are blocked and hard2 is the first eligible free candidate. Hard4 is
not blocked, but the search stops at hard2. This is an independent register
choice, not a copy-coalescing dependency.

For the setup stores, prereload scheduling compares Mode at glyph+0x17 and
Style at glyph+0x15 with equal priority6 but weights -1 and0. The register-weight
tier selects Mode first. Postreload priorities and weights tie, and LUID retains
that order. Source-order permutations already ruled out above remain closed.

One bounded control made both real code-range comparisons explicit through a
local predicate bound to hard4. Each value is initialized before its real branch
consumer and dies before the glyph-provider call; no extra consumer or scheduling
constraint was added. It emits two extra moves, still computing comparisons in
hard2, and regresses to 256 bytes against native248 (25 matching prefix words).
All 77 exact peers and the independent setup-store residual are preserved.
Ordinary/plain/dump complete outputs agree for this control and three strict
implicit-declaration compile contexts pass. It is rejected; no source is retained.
Do not repeat binding, operand or setup-order variants without new evidence.

## frAnalyzeTag (interface/frFont, 0x518)

Matched in C: all 326 words (1,304 bytes). The four name tags read the
glyph before advancing the cursor. After the last cursor write the local
work union holds the name index instead of the cursor pointer; neither
member is read outside its own phase. The callback creates a handle
before the parser reads it for the name lookup. No register bindings or
synthetic dependencies are needed.

Both tag-code lookup functions in `fmGslCont.c` are read-only table scans
(416 and 264 halfwords), so their declarations here use `pure`, not
`const`. Each can depend on current table contents. In F118 the compiler
emits the ordinary first branch rather than its annulled form with these
truthful declarations. The two native reads of the lookup key and the
original glyph-call order are preserved.

## frAnalyzeMessage (interface/frFont, 0x200)

128 of 128 instructions match in ordinary C at the native 512-byte extent.
With the matched tag decoder visible, incrementing the actual signed context
offset at each byte read reproduces both the opening schedule and the native
tag-continue branch, without taking a separate pointer to the offset or using
an empty compiler constraint.

The parser preserves the initial header adjustment, mode calls, text refreshes
after callbacks, and the second-byte read for multibyte glyphs. The offset
stores remain after the corresponding byte loads and before any provider that
consumes the advanced cursor. Valid encoded messages supply the bytes required
by each tag.

## Font load-state slots

The nine native font slots each have a writable load-state word initialized
to zero. Loading tests and sets a slot; deletion clears it, including the
explicitly used temporary slot 8. The following four zero bytes are alignment.

## Font-dump packet storage

The debug font renderer uses frame-indexed pairs of draw tags, draw
environment packets, texture tags, and font texture packets. The two
packet strides are 0x80 and 0x110 bytes; each draw-tag stride is 0x20.
The separate aligned definitions own 928 native zero-fill bytes at
`0x56B690..0x56BA30`. The raw padding before the first tag and the
font-system object at the second boundary stay in their original ranges.
The renderer retains its assembly fallback and is not promoted here.

### Configuration help label bank

The configuration menu passes the complete message bank to
`MessageNumSearch`. The shared header holds the signed directory count;
the offset lives in the second word of each aligned eight-byte entry.
The reader now keeps the full bank as its byte origin instead of indexing
an array declared with one entry. It preserves the native upper-bound test
and unused Size argument. The other banks remain in assembly.

The initialized configuration bank has three named one-page messages.
The directory and seven serialized fixup commands follow the offsets of
those real records. The bank ends at 447 bytes; the trailing alignment
byte stays outside the C object. The reader and its callers keep their
original instructions.

### Default battle command help bank

The ordinary battle command-help path looks up entries 1 through 5
from this aligned seven-entry message bank. The reserved and filler
records stay in the directory at their original indices. The directory
and 15 serialized fixup commands use offsets of the real page fields.

The authored bank is 603 bytes. The following five zero bytes and the
separate mutable help bank remain outside it. The reader and existing
battle callers retain their native instructions.

### Camp Magatama help bank

The Camp Magatama gauge uses the read-only message lookup for help
indices 1 through 27. The C bank retains all 28 native one-page
records, including entry zero. Font color and style commands remain
part of the text, and the 57 fixup bytes are derived from the actual
directory and page offsets. The lookup does not run the fixup writer.

The initialized object is 3,185 bytes at its original address. The seven
zero bytes before the adjacent default battle command bank stay outside
the object. Both font-wrapper call sites keep their original instructions.

## Font table and indexed text addresses

The font system state at `0x56BA30` contains nine style entries, the cache
and glyph-pool state, and the atlas parameters used by the upload path.
The existing 0x19C-byte structure ends before the raw word at `0x56BBCC`.
The 32 address words cleared by font initialization and read by the indexed
text decoder occupy `0x56BBD0..0x56BC50`. The raw word stays separate, and
the neighboring name-glyph storage remains in its existing C owner.
