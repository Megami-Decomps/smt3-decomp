# Matching notes: sdf/sdfTmx

## Memory-card module names

The loader selects one of two groups, then walks two pointers in that
group to build the paths passed to the module loader. The four native
pointers name the host and disc variants of mcman and mcserv. The SDK
identifier immediately after those pointers is a separate raw span.

## File RPC wire storage (sdf/sdfTmx, 260 bytes)

The existing server registration passes the 256-byte request buffer at
`0x00594800`. The handler separately writes its signed 32-bit result to
`0x00594900` and returns that address. Both objects stay in zero-fill;
the neighboring raw spans and 16 KiB read-staging buffer stay separate.
This changes data ownership only, not instructions or RPC behavior.
