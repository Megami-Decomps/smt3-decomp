# Matching notes: interface/frName

## frRestoreNameImage (interface/frName, 0xD8)

54 of 54 words match at the native 216-byte size in ordinary C. The
complete owner checks nine exact functions with no code or owned-data
discrepancy.

Initialize the signed accumulator with the first unsigned name-count byte,
then add the second byte to the same accumulator. Both byte reads precede
the reference-count check; their sum is at most 510. The old single
expression without the register constraint held the first byte in a
separate compiler temporary, which led to the wrong count and counter-pointer
register assignment. In the split expression, the pinned compiler's
initial RTL writes the first byte directly to the accumulator and adds the
second byte in place. No register constraint or fictitious read is needed.

`pFont` is a four-by-sixteen table of `GsFont_t *`: its 0x100-byte symbol
extent, 0x40-byte target stride, `frSetNameData` writes and
`frCreateNameHandle` image-provider calls establish the view. Entries release
`font_mem` at offset 8 through the actual `fmRetFontMem` provider. The loop
skips null entries and runs only when a nonzero reference count is
decremented to zero. A zero glyph count still reaches the restoration
diagnostic. Counter accesses, byte-load widths, call order and the
signed-byte input remain unchanged.

The ordinary and previous constrained versions produce identical complete
assembly and raw objects in the pinned toolchain, both with and without the
stock RTL dumps. The production link still reproduces the full retail
executable byte for byte. This removes one inherited binding without
changing the number of matched functions.

## frGetCNameFRQ (interface/frName, 0x158)

86 of 86 words match at the native 344-byte size in ordinary C. Output stores use `text[length]`, retaining the
conditional and unconditional length increments and final NUL store. The
complete owner checks six exact functions, with no code or data discrepancy.

The VLA holds twice the current character count plus the terminator. Each input
pair emits its second byte; a nonzero first byte is emitted before it. Count
and global-work reloads are preserved. Mode 1 surrounds
`frLinkFontString(text, style, firstOption, 0, chain)`; font spacing is then
set to 4. The fourth input remains a full scalar until the link provider's
signed-byte conversion; input chain and returned font are distinct locals.

The previous explicit output cursor was exact-sized with four setup words
wrong at `+0x68` through `+0x74`. Qualified compiler dumps establish the
reason: initial RTL defined both the VLA base and cursor before the loop;
the jump pass introduced the empty-name guard after both, and delay filling
put the cursor copy in its slot. Indexed stores instead let the loop pass
combine their address induction into a derived pointer initialized only in
the nonempty successor. The length counter remains live for the final NUL.
Delay filling then puts the buffer-base copy in the empty-name branch slot,
followed by stride and cursor setup in retail order. The original rotated
loop also preserves CSE forwarding from the loop-condition global-work
pointer to the first byte load, without an extra adjusted-pointer tail copy.

Plain and `-da -fsched-verbose=5` builds of the indexed owner had identical
allocated section bytes, non-file symbols, ordered relocations and normalized
assembly. This establishes the measured optimization, not historical source
spelling. No compiler constraint, explicit extra guard or global snapshot is
needed.

Historical negative controls: a signed-byte fourth input (72 differences,
four bytes over), input-chain/result reuse (15 differences), and a nonempty
guard around a for loop (two tests remain, eight bytes over). A guarded
do/while recovered the branch-slot setup but added a global-pointer copy at
the loop bound, four bytes over. Increment-in-condition and counter-first
variants did not remove it. An explicit global-work snapshot/refresh retained
the required reloads but emitted 352 bytes, with 30 of 86 words matching and
an early adjusted pointer plus extra tail copy. These are not alternatives
to the matched indexed-output form.

## frSetNameData (interface/frName, 0x1E8)

122 of 122 words match at the native 488-byte size in ordinary C. The
complete owner checks seven exact functions, with no code or data discrepancy.

The three scalar parameters are signed bytes. Type zero clears old slots starting at zero;
other types start at the signed first-name count and clear the signed second
count. Clearing stores null pointers without releasing fonts. A positive
input glyph count allocates and copies exactly `0x120` bytes per glyph, calls
`frTranslateUserData(24, 24, copy, 1)`, stores the returned font in its target
slot, and writes the target to `GsFont_t.font_no`. The copy is nine 32-byte
chunks. Logging occurs even when the input count is nonpositive.

The glyph loop indexes `imageData + slot * 0x120` and stores the result at
`pFont[target][firstSlot + slot]`. This byte view follows the actual inline
`nameBitmap[4][16][0x120]` layout and the two slices passed by
`frTransNameImage`; it adds no type or alignment assumption. The index is
reinitialized to zero after clearing, so the two phases share a real scalar
without sharing an incoming value or changing either loop's bounds.

Qualified compiler dumps establish two dependencies. With the previous
explicit source cursor, the compiler advanced that cursor while forming the
inline-copy endpoint, adding a move in each alignment arm. Indexing instead
lets the loop pass derive a source induction pointer after copy expansion,
leaving the two alignment-arm endpoints separate. A minimal indexed control
with the old separate countdown emitted the native size but retained 22
instruction differences in allocation and setup.

The final ordinary for loop uses the same index scalar as the clear loop.
The loop pass derives independent source and destination pointers and then
reverses the glyph index into a countdown. That real scalar crosses the
allocator and translation calls and occupies the native saved register in
both phases; the derived source and destination pointers take the other two
saved registers. A precise ablation retaining the same indexed for loop but
using a distinct glyph index emitted 480 rather than 488 bytes: the clear
index became call-free, its setup copy disappeared, and allocation changed.
This isolates the shared-scalar dependency from merely changing the loop
syntax. The reuse is an ordinary reconstruction aid, not proof of historical
source spelling.

Plain and `-da -fsched-verbose=5` builds of the baseline, indexed control,
final source and separate-index ablation had identical allocated section
bytes, non-file symbols, ordered relocations and normalized assembly within
each pair. The final source also compiled cleanly with uninitialized-value
and implicit-declaration diagnostics, with the same output. These diagnostics
are not production flags. No compiler constraint is needed.

Historical controls: the explicit-cursor draft emitted 496 bytes, with the
first 100 bytes exact. Direct global-work reads in the two selection arms
recovered that prefix. A pre-tested versus post-tested positive countdown
and using the memcpy result for the allocated image were compiler-inert.
Sharing the two loop counters in that old cursor form changed three register
words but retained the eight-byte excess. Advancing the incoming parameter
directly rather than a local cursor worsened allocation and retained the
excess. Those controls did not supply the late-derived source induction of
the matched indexed form.

The allocator declaration remains its real pointer-returning contract from
`sdf/sdfChip.c`. An initial draft without that declaration happened to emit
488 bytes; its implicit integer return is not a permissible matching lever.

## frCreateNameHandle (interface/frName, 0xC0)

48 of 48 words match at the native 192-byte size in ordinary C. The complete
owner checks nine exact functions with no code or owned-data discrepancy.

`nameGlyphCodes` is viewed as 64 two-byte slots rather than four rows of sixteen
pairs. Both views occupy the same 128 bytes at offset `0x6584`; all subsequent
field offsets and the enclosing layout are unchanged. The two initialization
addresses use `i * 16`, and the handle creator uses `target * 16 + glyph`.
This is a truthful linear view of the existing storage, not a claim about the
original array dimensions or an IDB type correction. `pFont` remains the
four-by-sixteen pointer table, loaded after `frGetMessageCode` as in retail.

One real scalar successively holds the unsigned high byte, the combined glyph
code, and the code minus `0x20` used by the metric providers. Its full-code value
is consumed before the subtraction. A child pointer supplies the glyph-code
store and X-shift call without an intervening callback; the child is reloaded
after the metric callbacks for the Y-result store. Signed-byte inputs, byte-load
and store widths, call order and callback reloads are preserved.

Qualified compiler dumps establish the addressing dependency. Direct typed
slot reads initially expand to an index/displacement part (`slot * 2 + 0x6580`
or `0x6581`) and a global-work base plus four. CSE shares the base and index;
combine folds the displacements into the byte loads but leaves two equal
base-plus-index sums. By the post-allocation dump, the second sum becomes the
native address copy. The source needs no manual base adjustment or pointer
constraint. This typed-field shape is also present in the matched
`frGetCNameFRQ` reads.

The shared slot eliminates the separate target/glyph address calculations, and
successive scalar phases avoid retaining both the full code and shift index
across calls. The native saved-register roles and 32-byte frame result. In the
old 216-byte draft, first CSE forwarded the full code into the later glyph-code
store, retaining it alongside the shift index. Scheduling also left the font
index calculation after the first call through allocation; hoisting it later
did not remove the already allocated extra saved register.

Plain and `-da -fsched-verbose=5` builds have identical allocated section bytes,
non-file symbols, ordered relocations and normalized assembly. The source also
compiles cleanly with uninitialized-value and implicit-declaration diagnostics,
with identical output. These diagnostic options are not production flags.

Historical controls remain nonmatching. A reconstructed ordinary byte-view
control with a common slot, scalar-phase reuse and child snapshot emits 188
bytes. Advancing a real byte cursor between the high and low reads instead
emits 184 bytes: CSE separates the two addresses and combine folds their full
`0x6584`/`0x6585` offsets into the loads, without the native address copy.
Splitting the indexed loads into two scalar statements is inert at 188 bytes.
An older summarized pointer study also reported nonmatching 188/192-byte
forms; its exact source was not retained, so it does not establish which typed
field spellings were tested. No pointer constraints are retained here.

## Name glyph storage

`pFont` at `0x56BC50` holds four sets of sixteen translated glyph pointers.
The associated four reference counts start at `0x56BD50`. Together these
zero-fill objects cover exactly `0x110` bytes. Name initialization clears
the counts, replacement updates the selected glyph slots, and release
walks the slots when the corresponding reference count falls to zero.
The preceding font variables and following help-text storage are unchanged.
