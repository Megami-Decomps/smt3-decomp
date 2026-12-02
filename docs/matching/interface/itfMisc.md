# Matching notes: itfMisc

## Gauge highlight strip indices

The highlight submits two three-point line strips, using consecutive slices
of the six vertex and six color indices. The last two bytes before each
eight-byte boundary are native zero alignment outside the owner.

## Shared scaled RGBA output

The color scaler reads signed fixed-point template rows and writes four
packed color words per row. It writes the supplied alpha to word three and
the scaled RGB values to words zero through two. The panel constructors pass
the address of an actual color row, and the indexed rectangle, triangle, and
line builders consume the same row type. The debug outline supplies four
actual coordinate rows and closes the line by reusing the first vertex.
The signed scaler input remains a
separate record. The gauge's optional highlight uses that same output type.

Using the shared four-word struct avoids indexing through a cast from one
component member or redeclaring the indexed builders with unrelated pointer
types. The original row stride, signed scaling, unsigned packed bits, and
retail instruction bytes are unchanged. Reusing the old union as the shared
type was tested and changed unrelated code generation; it was not retained.
