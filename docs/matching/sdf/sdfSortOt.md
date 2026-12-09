# SDF draw-tag depth

`sdfSortOt` uses the shared draw-tag type. The native no-sort path compares
the complete 32-bit word at tag +0xC with the `0x0000FFFF` sentinel written
by `sdfDrawTagInit`. The tree instead reads that same word as an EE float.
Copying its representation into an `f32` avoids an incompatible scalar
access without numerically converting the key. When descending the tree,
the native equality and less-than comparisons share one node-depth load;
the C implementation snapshots that value once as well.

Using a separate representation read for each comparison changed code
generation. The shared per-node snapshot preserves the original native
instruction sequence, complete object allocations and relocations, and the
flat retail image. This is a source correctness change, not new matching
coverage. It does not change packet writers or the distinct ordering-table
record views.
