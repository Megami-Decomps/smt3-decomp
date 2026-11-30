# Matching notes: newbattle/nbMakaProcess

## nbDrawMakaNum (newbattle/nbMakaProcess, 0x2B4)

All 173 retail instructions match in ordinary C. The first three panel
sprites use the original Y. Form the translated Y after the last of
these draws, when the two lower sprites and the digits start using it.
Each sprite reads its current texture in the original callback order.

The digit loop starts at six, preserves leading-zero suppression and
draws zero in the last position if needed. The digit strings are taken
from the native local copy, and the currency value is read afresh in
each iteration. Coordinate and alpha operations preserve the EE's
low-word arithmetic. The texture argument uses the provider's actual
`sdfTexHandle_t *` type.

The whole linked retail image is byte-identical. All 25 other typed
symbols and 49 ordered peer relocations are unchanged.
