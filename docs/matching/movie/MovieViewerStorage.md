# Movie viewer storage

## Viewer process state (movie/movieViewerProcStorage, 20 bytes)

The process, directory scanner and draw paths share the state at `0x005749E0`. The draw tag
is the final word at +0x10, after the signed cursor, scroll and count fields.
The directory scanner writes the chip-list head at +4 through the same type.
The raw alignment bytes at `0x005749F4` are not part of the state.

## Viewer debug state (movie/movieViewerDebugStorage, 80 bytes)

The debug state at `0x005749F8` holds the existing flags, word and source
addresses, and the 64-byte snapshot at +0x10. It ends at the next raw
object, `cmpGaugeTimers`. The viewer's reads, writes and behavior are
unchanged; only the zero-initialized storage is defined in C.
