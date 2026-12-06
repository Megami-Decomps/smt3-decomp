# Matching notes: fclRagInit

## ragBuildList2, ragBuildList3 (fclRagInit, 0x174 each)

Both functions match in ordinary C, at 93 words (372 bytes) each.

Each builder copies the four item bytes from its own two-byte fixed table
entries, appends zero to three weighted picks in shuffled order, and
sorts the occupied byte range. The destination is the corresponding
signed-byte array in ragListWork_t, with room for eight entries. The
fixed tables are declared with their actual eight-byte sizes and .data
placement, so the compiler retains the retail addresses.

The fixed prefix count is taken as a signed byte. After appending the
random suffix, the total is narrowed to an unsigned byte for qsort,
and then returned as a signed byte. The unsigned random remainder is
0–3 and the total is 4–7, so these conversions are in range. They recover
the native count calculation without register bindings or artificial
uses. The shuffle seed is initialized in descending slot order; the
existing EE integer address walk dereferences only the four valid slots.

## ragGetListItem2, ragGetListItem3 (fclRagInit, 0xCC each)

Both weighted item lookups have 51 of 51 words matching at 204 bytes each
using ordinary C. A named signed row byte offset and a real `itemBase = &table[kind * 7]`
intermediate, followed by a separate `item = itemBase + row + 7` assignment,
retain the native post-random-call address grouping and allocation. The table
base, row offset and item pointer retain their actual native meanings. There
are no compiler constraints, volatile accesses, fabricated objects or ABI changes.

Each function snapshots the row count byte before `dds3GetRandA`, as retail
does; the weight and selected item bytes are still loaded after that call.
The unsigned modulo and seven-entry walk are unchanged, including the zero
fallback. The `u8` row index makes `index * 35` fit in signed 32 bits; the
count byte plus one is 1..256, and the remainder fits in signed 32 bits.
Valid table and kind indices remain the existing caller contract, not new
assumed bounds. No value is pinned across the random callback.

The old direct item-pointer initializer matches 29/51 words. Diagnostic
row/weight bindings and a live item-base operand isolated the address-shape
residual, but all were removed: the separated ordinary-C item assignment alone
matches both helpers in the complete owner. A live-only control without the
weight binding regresses to 35/51; retaining it is unnecessary. These are
output-based source-shape observations, not claims about original spelling or
an unmeasured compiler pass.

Final complete-owner checking gives 26 match, 0 differ, including owned data.
Independent normal/diagnostic allocated-section, relocation and normalized
assembly parity passes. Integrated retail checksum and direct byte comparison,
436 tests in 27 files, shell wrapper, inline-assembly gate, all 144 guarded
owners / 502 drafts, seven IRX checks and reconciled report scope pass.

## ragBuildHeartsList (fclRagInit, 0x124)

73 of 73 words match at 292 bytes. A truthful `s8 *items = work->heartItems`
local is shared by the existing indexed store and `qsort`; the original
`count++` expression stays intact. The declared signed-byte array begins at
work + 0x1A. Retaining that real subobject address reproduces retail's base and
old-count copy/increment/address/store/narrow sequence, rather than the draft's
work + 0x19 walking-pointer form. No shifted or fabricated object, type change,
constraint, dummy consumer or provider change is used.

The loop executes 32 iterations and increments its initially zero signed-byte
count at most once per iteration. Thus count stays in 0..32 and every actual
store index is in 0..31; the count cannot overflow. Existing item-byte narrowing
is retained. Valid table/type indices and a live work object remain inherited
contracts, not newly assumed bounds. Keeping the array address does not cache
its contents or the post-sort work fields. The same slot lookup, conditional
registered-heart check, zero-item filtering and flag updates remain; `qsort`
sorts count one-byte elements with the existing comparator, and the final work
value call still reloads the signed unregistered flag afterward.

Reduction controls establish that the pointer alone suffices; an earlier
explicit old-count local was removed from the preferred source. Qualified
plain/dump complete-owner assembly, text and relocations agree for each
measured source. This is output parity and an output-based explanation, not a
claim about a debugger-observed optimizer decision.

Independent final-source owner checking gives 24 match, 0 differ with normal
owned-data checks. Final-source gates pass the retail checksum, all 149 guarded
owners / 596 drafts, seven IRX owners, 26 tooling test files / 427 cases, shell
mocks and documentation checks. Source commit `30a7de849aff13665770c5f9bf987f4592b0025a` passed exact-source
hosted CI [40985106175](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/40985106175),
including build and deploy.

## Rag list command rows

The list builder uses ten-byte rows: a signed event bit and a pair of
selectors each for the heart, elemental and Mitama lists. Both native rows
have no event gate and choose selector 1 for all three lists. The four
zero bytes before the following offer lists are separate alignment.
