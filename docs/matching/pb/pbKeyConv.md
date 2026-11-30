# Matching notes: pb/pbKeyConv

## Button rotation table

`pbResetKeyState` writes four five-byte rows into `keyAct` at
`0x56CDF0`. The first four entries in each row rotate the directional
actions; the fifth stays unchanged. `pbGetKeyAction` reads the byte at
the original flattened index, with the signed mode and unsigned action
promotion unchanged. The separate small-data mode byte and four following
zero-fill bytes keep their existing ownership. No initialized data changes.
