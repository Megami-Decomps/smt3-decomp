# Event pack script path

## Script path buffer (event/evtEventPackPathStorage, 72 bytes)

The event-pack loader writes the formatted script path into separate zero-fill
storage at `0x56D148`, then passes the same pointer to the file loader.
The native extent is `0x48` bytes, ending at the adjacent facility panel
vertex storage. The event-pack code and the preceding event frame work are
unchanged.
