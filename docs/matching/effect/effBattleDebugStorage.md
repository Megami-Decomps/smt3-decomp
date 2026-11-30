# Battle debug paths and font allocator storage

## BED path and cut counters (effect/effBattleBedWorkStorage, 720 bytes)

The 200-byte default BED filename buffer at 0x56A960 is written by
the ID-dependent path formatter. The four unsigned words at 0x56AA28
are cleared together and retain the peak recorded value per cut. The
file-picker callback formats the selected BED filename into a distinct
504-byte buffer at 0x56AA38.

## Camera viewer selected path (newbattle/nbCameraViewerPathStorage, 504 bytes)

The selected camera viewer filename is produced by the same file-picker
provider, into its own 504-byte destination at 0x56B470. The path is
then published to the existing viewer callback.

## Font allocator control (interface/fmGsControlStorage, 32 bytes)

The existing GS font allocation record starts at 0x56B668. It stores
two memory handles, cell dimensions, cell size, entry counts, and the
root pointer for the circular entry list. The eight bytes at 0x56B688
are a separate native gap and remain assembly-owned.

These changes define existing zero-fill objects; consumers retain their
native storage accesses, provider calls and addresses.
