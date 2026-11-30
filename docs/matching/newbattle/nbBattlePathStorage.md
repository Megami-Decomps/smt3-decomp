# Battle paths and model swap storage

## Action and sound MIDI paths (newbattle/nbActionMidiPathStorage and newbattle/nbSoundMidiPathStorage, 64 bytes each)

The zero-fill image gives the action MIDI and battle-sound MIDI loaders two
separate 64-byte path buffers at `0x575360` and `0x575450`. Both format a
path and pass the resulting string to the original file loader.

## Model swaps (newbattle/nbBossModelSwapStorage, 312 bytes)

The E905, E907, and E908 model swaps each have a 64-byte path buffer and
a 20-halfword snapshot with the same extent as `nbParty_t.count`. Their
existing save and restore loops copy lanes 4 through 8, preserving the
halfword representation without doing arithmetic on the saved values.
The snapshots are independent. They occupy `0x5754E0..0x575618`; the
file request queue immediately after stays under its original owner.

Only the storage definitions and their placement change. The callers and
their code and relocation order stay unchanged.
