# Matching notes: result/rstdraw

## rstDraw (result/rstdraw, 0x1D0)

116 of 116 words match at 464 bytes in ordinary C. The initial draw-work
snapshot keeps the entry color's lifetime separate from the after-fade
dispatch. In phases 17 and 18, the first encyclopedia reset supplies the
subsequent status-row draw with row 2, flags 0. In phase 20, the second
reset supplies row 0, flags 1. Either route reads the current draw-work
pointer after its reset and reaches a single shared byte load and draw.
The signed byte arguments match the existing provider's parameter types.
No fixed registers, artificial uses, or changes to reset or draw providers
are needed.

Removing the two bindings without sharing the source consumer leaves
113/116 words at native size: both callback-fresh loads and the shared byte
load use the wrong physical base. Writing the real join with 32-bit row
and flag locals restores those three words, but introduces two extra
extension words before the draw. The pinned compiler's first resolved RTL
shows both extra argument conversions on that arm; one pair remains after
optimization. Declaring the locals with the draw provider's actual signed
byte types avoids those extra operations. All ordinary variants keep the
real sign conversion when negating the field used for the first draw
argument.

Plain and dump-enabled whole-owner assembly and objects agree. The exact
variant preserves every allocated section and ordered relocation and
produces the literal full retail image. The 25-entry phase switch, signed
low-byte rules, termination path, frame color, reset order, and final
effect-slot call are unchanged. Bounded native and rebuilt instruction
replay covers both reset providers and all 256 raw row bytes, including a
mock reset that replaces the work pointer. This removes two grandfathered
compiler aids and adds no matching credit.
