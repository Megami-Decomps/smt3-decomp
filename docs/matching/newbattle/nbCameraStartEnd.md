# Battle camera start and end matching

## nbCameraState_Start_Set (newbattle/nbCameraStartEnd, 948 bytes)

All 237 retail words match in ordinary C. The width scan accumulates the
spacing and dimensions of eligible formations and keeps the first such
formation for the model queries. The two angle paths use the same constant:
one takes the wide angle directly, and the other scales the width ratio.
Clamp the half-extent before dividing by the projection factor to obtain
the distance. The radius, callback order, and comparison directions are
unchanged.

Sample the two camera paths into their own four packed XYZ rows, with the
original VU0 scratch loads and stores. The offset transform reads XYZ; the
interpolation result exposes only XYZ through the table. No synthetic W
initialization or compiler constraints are used. The animation starts only
after both camera state stores, as in retail.

The complete linked retail image, including the 108-byte literal pool,
is byte-identical. All 13 unaffected typed records and 151 ordered
relocations in the owner remain unchanged.
