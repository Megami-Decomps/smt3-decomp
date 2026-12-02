# Matching notes: sdf/sdf3DPrim

## Default triangle indices

When the caller passes no face index array, the polygon builder copies
`faceCount * sizeof(u32)` from the default table. Each word stores the
three consecutive vertex indices in its low three bytes, with the high
byte zero. The native writable extent has exactly 32 such words,
covering vertex indices 0 through 95 and ending immediately before
`sdf3DPrimIdentityTm`. The typed owner keeps all 32 native rows and the
existing consumer ABI unchanged.

The old split interpreted interior values as unrelated short, string
and address-like data. No native consumer references those interior
labels; the only external table reference is the polygon builder's
base address.

## Packet allocator address type

`sdfGrAllocPacketBuff(s32)` returns the previous 32-bit packet cursor from
the packet buffer owner. Use that declaration in the three link helpers
and the polygon builder, and convert the returned address when it becomes a
packet pointer. This avoids assigning the provider to an incompatible
function pointer. It does not change allocation size, the override slot's
offset, or the existing branch and call sites.

The 12 direct retail polygon-builder calls use stack requests with a zero
allocator slot at +0x24; the default is the only observed allocator.
This does not establish a C function type for arbitrary non-null callbacks
from outside this executable. The separate effects builder and shared
descriptor declarations are unchanged. A split between separately typed
default and callback calls is a useful control, but adds eight bytes in the
pinned compiler. The local address-word declaration and explicit pointer
conversion preserve all five function bodies, owner data, relocations, and
the full retail image. No new matching credit.
