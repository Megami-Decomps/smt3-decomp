# Matching notes: kernel/dds3KernelDraw

## dds3DrawFade (kernel/dds3KernelDraw, 0x2A8)

A hundred and eighteen of 170 words match at the exact 680-byte size. The
52 differences are not all register names: the colour-component loads and
OR dependencies also differ. Native first loads blue at `fadergba + 2`, then
red at `+0`, then green at `+1`; the draft loads green, red, then blue. Native
builds `((shiftedAlpha | red) | (blueShift | q)) | greenShift`, while the draft
builds `((greenShift | shiftedAlpha) | (red | q)) | blueShift`.

Retail puts the frame id in `$5`, the `0x80 - fadergba[3]` difference in `$3`
and the packed colour in `$7`, and reuses `$5` for spill-address temporaries;
the draft uses `$7`, `$5`, `$6` and `$7` respectively. The eight spill slots
at `0x0` to `0x1C`, frame size, packet destinations and calls still agree.

Two things had to be found. The packet must be addressed as
`dds3FadePacket[frameId].field` at every store, not through a
`dds3FadePacket_t *` local: the pointer form folds the whole body into
displacements off one base and emits 105 words instead of 170, where retail
computes `(frameId * 0xB0 + offset) + base` per field and spills eight of those
addresses. The retained flat colour expression reaches the 118-word match,
but does not reproduce native's OR tree. Historical explicit-parenthesis and
five other flat-order controls were 57 to 120 words different; they are not
new leads and were not repeated in the current qualification.

The packet is a unit-local `dds3FadePacket_t`: a DMA tag, a GIFtag, four A+D
registers (`0x42` = 1, `0x49` = 0, `0x4A` = 0, `0x47` = 0x31003), a second
GIFtag and four more (RGBAQ, XYZ2, RGBAQ, XYZ2), 0xB0 bytes, two entries. The
alpha byte and the three colour bytes are `fadergba[3]` down to `fadergba[0]`:
retail addresses all four off one base register holding `&fadergba[3]`, which
is what reading `fadergba[3]` first produces.

Ruled out, all 52 or worse: nine declaration orders and the `u32`/`s32`
spellings of the frame id (identical at 52, except `u32 alpha`, which is 149);
the guard as an early `return`, as `(0x80 - fadergba[3]) < 0x80` with the
difference recomputed inside, and with the shift written out at its use; and
computing the difference before the `dds3GetFrameID` call, which costs a word.
Both orders of `.data` and `.reg` within each A+D entry were measured: `.reg`
first is the 52, `.data` first is 151.

The draft depends on `dds3FadePacket_t`, defined in the unit beside the
`fadergba` externs, so a harvest of the body alone loses the type.

### Qualified colour data flow and signed packing (2026-11-06)

Fresh complete-owner output confirms the 118/170 baseline. Its initial RTL
already groups green with shifted alpha (instructions 40/42/43/44), red with
Q (48/50/51), and adds blue last (56/58/59). Thus the differing colour tree is
present at expansion; it is not merely a final scheduling or register-renaming
residual. The Q operand is the integer bit pattern `0x3F80000000000000`, not a
floating-point operation. This is measured compiler output, not a claim about
historical source spelling or the internal cause of reassociation.

The retained draft now shifts alpha through `u32`, converts that low word to
`s32`, then widens to `u64`. Native `sll` at `0x00105340` sign-extends its
32-bit result before the 64-bit ORs. The canonical source is `u8 fadergba[4]`;
`dds3FadeSet` stores its argument without a clamp. Across all 256 stored bytes,
alpha spans -127..128 and the existing guard skips only 128. Negative values
must therefore retain native's sign-extended high word rather than invoke a
negative signed-left-shift or zero-extend the packed alpha. Provider types,
reads, guard, calls and packet stores are unchanged. The unsigned-to-signed
narrowing is target-specific and verified with the configured compiler; this
is not a claim of portable signed-conversion behavior.

Original and repaired complete assembly and entire ELF objects are identical
in production, SKIP_ASM and NON_MATCHING+SKIP_ASM contexts, preserving all 87
peers, owned sections, symbols and relocations. The active ordinary comparison
also remains byte-identical and nonmatching. Twelve strict builds pass without
diagnostics. All 256 input bytes and 783,360 colour lane/corner combinations
agree with an independent native SLL/sign-extension model under host UBSan;
this supplements, rather than replaces, the native instruction review.

Eighteen complete-owner contexts independently qualify plain/dump and
wrapper/direct assembly/object parity with frozen actual-runtime inputs.
A bounded alpha binding changes instruction placement, and a colour binding
with a real live operand gives 117/170 words at 680 bytes. Neither is retained.
The ordinary colour-dependency and allocation residual remains; no new match
credit or changed compiler flags are claimed.

## Quad triangle index word

The textured and untextured four-vertex paths both fetch one eight-byte
word, composing triangles (0, 1, 2) and (0, 2, 3). They pass it to
the SDF polygon builder as two packed 32-bit face words. The following
eight zero bytes have no references and remain raw.

## Off-screen parallel light pointers

The light-packet setup reads positions 0 through 2 of the list passed
by the off-screen draw environment. Its three targets are the existing
writable 64-byte render-light objects, in native order. The unconsumed
zero word before the aligned ambient vector remains raw.

## Draw tag packet addresses

`sdfDrawTagLink` takes an encoded EE packet address (`addr_t`), not a C
pointer. Its 20 calls in this owner now use that declaration and apply
`EE_ADDR` at the pointer boundary. The provider stores the original
address in the draw-tag head or tail and only masks the address when
encoding the previous DMA tag's NEXT link. The callers must not mask it
themselves. All 20 native calls reach the same unchanged provider.
The complete owner assembles identically before and after the correction,
including every relocation; this does not change matching totals.

## Zero-fill draw packets

`dds3InitZClearDrawTag` initializes three draw states, each with two
0xB0-byte DMA packets. `dds3LinkZClearDrawTag` selects the state and the
current frame buffer. `dds3DrawFade` uses the adjacent two 0xB0-byte
packets, one for each frame buffer. The two arrays start at `0x556CA0`
and `0x5570C0` and end at the untouched `dds3LightColor` at `0x557220`.
The C definitions keep the native 16-byte alignment of the DMA headers
and leave the existing packet writes and links untouched. Without explicit
alignment the stock EE object promises only eight-byte alignment, which
is not the DMA header contract. The object owns
zero-fill only; no code or initialized-data credit changes.

## Current solid-filter parameters (kernel/dds3FilterBlurStorage, 24 bytes)

The swap and fade paths publish the same six-word parameter record at
`0x00556C50`. The shared type retains the native packed ABGR word and its
unsigned alpha byte, signed blend word, and two signed XY corners. The
rectangle helper writes those two rows directly before the existing
filter-provider call. The old compiler requires positional braces for
the union in the three existing initialized filter presets.

Only this solid-filter record moves out of the raw zero-fill segment.
The distortion and ripple/rectangle blur records, the latter's +0x30
view, and the next raw alignment bytes keep their exact placement.

## eglLinkSprite (kernel/dds3KernelDraw, 0x168)

All 90 retail words remain exact. The four XY edges and four UV edges use
unsigned 32-bit shifts and additions, then pass the same signed coordinate
words to the textured-quad provider. This states the native register-width
arithmetic without shifting negative signed coordinates or overflowing
signed addition. High-bit casts use the pinned EE compiler's word
interpretation. Colors, corner order, texture-provider calls and the fresh
ordering-table callback are unchanged.

The complete owner and linked retail image remain byte-identical. This is
an arithmetic source correction, not a new exact match.
