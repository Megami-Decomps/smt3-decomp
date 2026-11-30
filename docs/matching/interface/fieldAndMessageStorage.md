# Field resolver and message scratch storage

## FL1 resource tables (field/fldResolverResourceStorage, 48 bytes)

Three consecutive four-slot arrays start at 0x55DA88, 0x55DA98
and 0x55DAA8. FL1 setup records four filename pointers, clears the
four associated D3P handle and payload slots, then requests non-null
resources. The load API writes to the corresponding payload slot, and
teardown frees non-null handles and clears the same slots. The loader writes
a 32-bit EE address through its `u32 *` output parameter; the effect
constructor converts that stored word back to a pointer. The single
byte at 0x55DAB8 is a separate native symbol and remains assembly-owned.

## Font help and message expansion buffers (320 bytes)

The font wrapper supplies the signed-byte help buffer at 0x56BD60
(256 bytes) to its tag-copy and message-request paths. The message
manager separately formats variable text through the 64-byte character
buffer at 0x56C880. They are distinct objects.

Existing consumers, formatting behavior, array accesses and relocations
are unchanged; only the existing storage now has typed C definitions.

## Debug panel editor records (32 bytes)

The FOV editor keeps its degrees value at offset 8 of the 16-byte work
record at 0x56C8C0. Two independent panel editors at 0x56C8D0 and
0x56C8E0 each use signed halfwords for editing and selection, and an
unsigned word for the blink counter. The eight bytes after each editor
are separate native gaps, not part of either record. All existing
member accesses use the original offsets and widths.
