# Debug triangle positions

## Position work (effect/effDebugTriangleStorage, 64 bytes)

The debug triangle's packed position work starts at `0x56B050`. The
consumer already views it as four aligned four-float vectors. It writes
the triangle coordinates and passes the buffer to the graphics packet
builder. The fourth row remains part of the reserved array, not a fourth
triangle vertex. The next raw record at `0x56B090` is unchanged.
