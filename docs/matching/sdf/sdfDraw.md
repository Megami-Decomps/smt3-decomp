# SDF draw environment

## sdfGrStdDrawEnvPredraw (sdf/sdfDraw, 0x1B8)

110 of 110 words match at the native 440-byte extent. The first two
calls build the two draw-frame contexts using one set of dimensions and
formats. Capture height and depth format in their first call arguments,
then reuse those snapshots for the second call. Hoisting both captures
to the surrounding declarations interchanges the first call's height
and frame-format copies at +0x88 and +0x94; capturing only one does not
give the exact pair.

The `sra`/`sll` low-word producers sign-extend individually into the
64-bit GS FRAME value before the mask is applied. Keep the selected
address and dimensions live across the first calls. The final texture
packet gets its alternate address from the original view's buffer table
after the first texture call, not from a new `env->view` snapshot.

No compiler constraints or ABI changes. Independent review verifies
the two assignment operands read distinct fields and initialize the
saved values before either later use. Full retained-owner and retail
comparison includes all peer bodies, data and outside relocations.
