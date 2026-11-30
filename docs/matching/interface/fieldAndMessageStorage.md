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
buffer at 0x56C880. They are distinct objects. The debug work beginning
at 0x56C8C0 remains assembly-owned.

Existing consumers, formatting behavior, array accesses and relocations
are unchanged; only the existing storage now has typed C definitions.
