# File and memory card work storage

## File request queue (file/fileQueueStorage, 64 bytes)

`fileSysInit` clears all 64 bytes at `0x00575618` before setting up the
semaphore, four request slots and transfer buffer. The queue's existing
request and callback links retain their types and field offsets.

## Memory card port state (mc/mcCardStorage, 80 bytes)

The card manager computes one 40-byte record per port at `0x00575658`.
Both records retain the same status fields, slot flags and callback
accesses. The following raw region starts at `0x005756A8`.
