# Matching notes: field/fldSnow

## fldSnowInit (field/fldSnow, 0x1B4)

109 of 109 instruction words match at 436 bytes. Independent complete-owner
verification gives 9 match, 0 differ, including owned data. The former draft
emitted 444 bytes with 28 matching words.
Native instruction bytes exclude the four-byte alignment after the return.

The two area cases have independent floor locals. The floor-zero path and
completed area-0x18 path branch forward to common seed allocation; only the
remaining area-0x1F floors pass through the final height-step assignment.
This ordinary forward-branch shape reproduces every native branch and
allocation instruction. It avoids duplicating the allocation/lock sequence.

Coordinate chains preserve equal X/Z initialization. Resetting the mode
before those coordinates retains the first-area store order. At area 0x18,
ordinary local defaults for the downward speed and height limit preserve the
native mode, speed and height-step publication; there is no fixed register
or empty operand. Life and width defaults precede floor-specific overrides.
The area/floor branches, early exits, allocation, lock and seed calls and
literal ownership are unchanged. The private actual-body check exercised
131,072 provider/state traces at each of O0 and O2 with UBSan; the complete
owner and linked retail image are unchanged. The separate SnowTask remains
on assembly.

Integrated retail SHA1/byte comparison and no-op rebuild, 436 tooling tests,
inline-asm gate, all 142 guarded owners / 492 drafts with stable inputs,
7 IRX checks and reconciled reports pass. Source commit
`996fef5f597220ca8af9a8e0cd99a87f0118a3a8`; exact-source
[CI 41433004720](https://github.com/Megami-Decomps/smt3-decomp/actions/runs/41433004720)
attempt 1 passed build and Pages deployment.

### Guarded snow update and rendering reconstruction

`fldSnowTask` remains guarded with its assembly fallback. The reconstruction
now emits the native 1280-byte extent with 256 of 320 instruction words matching,
versus 1316 bytes and 117 matching words before this revision. This is not an
exact match and earns no matching credit.

The two ordinary seed pointers no longer impose unsupported volatile accesses.
Each draw-loop iteration still reloads the global seed-buffer base after any
render callback; the per-iteration item pointer remains valid only within that
iteration. The actual 12.0f corner radius supplies both signed corner coordinates,
initialized before the camera loads as in retail. A separate speed scalar
serves the later particle-update phase. This ordinary separation improves the
previous native-size draft from 240 to 256 matching instruction words.
A distinct drift scalar supplies the actual 0.125f multiplier. The two temporary
stack objects follow native direction-vector then sprite order. Coordinate
addition retains its original floating-point grouping, and unsigned color
composition preserves every bit, including signed alpha converted to unsigned.
No new compiler constraints, type views, or flags are added.

Full-owner verification retains all nine exact peers. Normal, SKIP_ASM, and
NON_MATCHING/SKIP_ASM plain/dumped compiler outputs agree byte-for-byte. Host
comparison covers 8192 complete-call scenarios with 700-element seed pools,
mode changes, null buffers, signed velocities/lifetimes/alpha, and callbacks
mutating the spawn inputs, global seed-buffer base, mode and rendering threshold.
Optimized and address/undefined-sanitized runs agree with the previous guarded
body. Remaining differences include the random-coordinate float allocation,
camera setup schedule and packed-color schedule. The update speed/drift
registers now agree with retail.
