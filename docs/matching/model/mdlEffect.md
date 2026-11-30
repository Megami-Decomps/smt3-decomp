# Matching notes: model/mdlEffect

## Model debug storage

`mdlDebugScaleWork` at `0x56CE08` holds a pad pointer, edit state,
blink counter, selection and draw-tag pointer. `softenBiasWork` at
`0x56CE18` holds the pad pointer, packed control, two tuning values and
draw-tag pointer used by the soften/bias editor. These definitions reuse
the existing consumer types and preserve the opaque spans inside the
soften/bias record. The four-byte range between records stays raw. No
instructions or initialized bytes change.
