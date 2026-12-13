# Matching notes: event/evtEventViewerFrameVar

## FrameVarProcess (event/evtEventViewerFrameVar, 0x3D4)

245 of 245 words match. The three signed viewer frame fields feed a wrapping
32-bit multiply before signed division. The per-key frame field is an
unsigned halfword, so its multiply by 360 fits in a signed word. The retail
GS X-coordinate operations independently wrap to a word, as does the total
frame count minus one used by the last-frame guard.

The unsigned products and coordinate arithmetic preserve those low words
without relying on signed overflow or a left shift of a negative number.
The casts do not change the signed division, make a zero denominator valid,
or change when frame values and drawing operands are read. The complete
owner object and retail image stay byte-identical; this is a source
correctness change, not a new match.

The three existing saved-register bindings for drawing bounds remain.
Removing them individually with this arithmetic emits 964 bytes without
`origin`, 968 without `top`, and 968 without `bottom` (980 retail). The pinned
compiler folds these plain bounds into immediates before loop motion. The
older no-GCSE diagnostic retained them in registers but was not a matching
build.
