# Camp stock panel rendering

## campDrawStockSlots (code_0022C578, 1268 bytes)

Not matched: the build takes the asm. It matched only with more
`FAKEMATCH_ASM_*` uses than the per-function limit of 4. The draft without them
measures 58 of 317 words differ. The notes below describe the constrained
version.

At 0x0023E4C8, 317 of 317 words match retail. The panel process passes
a complete stock panel, not the first list row as a standalone object.
Two 0x56-byte stock lists precede cursor work areas at +0xAC and +0x10E8.
Each cursor area occupies 0x103C bytes; the phase is at +0x2124. The
process data keeps the panel address at +0x1C. The row drawing calls
receive the same arrays and panel address, with the native 0x47 order
argument on both calls. No shared header or object boundary changes.

Each of the two early slots checks the signed selector, resolves a stock
unit, and invalidates the slot on the native status and flag checks.
The empty and active arms publish one row byte and one column byte. The
two output cursors start in their own arrays, advance after publication,
and are passed to callbacks only through the array bases. Flag storage is
read at the room call, not snapshotted before blink or before the previous
slot's callbacks. The late resolver reads the current global work root
again after the callbacks that can change it.

The target-specific register homes tie the incoming signed selector to
the empty test and lookup, the resolved signed unit index to the stride,
and the intermediate byte address and typed record to the subsequent
eligibility loads. They keep the separate row and column outputs across
the actual slot callbacks. The next signed ordinal is consumed by the
latch after those calls, in a lifetime distinct from the earlier
selector and record. The late opacity, current root and signed stock
index are actual callback or address operands. These are matching aids,
not evidence of how the original locals were written.

Initial cursor setup brackets the fourth color write. Advancing the column
cursor before the row cursor restores the native latch order without
adding memory effects, extra consumers, or instructions. Separate build
ablations compare the complete owner and distinguish redundant bindings
from necessary ones. The complete owner, retail link and compiler output
parity are checked in the production and draft modes. Scoped emitted-code
comparisons cover both early slots, row-call ABI, and the native late
resolver with callback clobber and replacement of the current root.
