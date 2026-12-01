# Matching notes: kernel/dds3TitleMain

## dds3Titlemain (kernel/dds3TitleMain, 0xD20)

840 of 840 words match in ordinary C at 0x00227930 (3,360 bytes).
All 29 linked dispatch entries are unchanged, including mode 28's no-op.
Movie and fade providers can replace the title work. Sample the pad after
drawing in mode 7, then read the current work and its timer. Modes 7, 13
and 25 share the timer increment and store after their distinct providers
and threshold checks.

Mode 12 updates the post-movie work: reset the timer, cursor and other
fields and enter mode 18 with no intervening callback. The emitted store
order remains native. Modes 11, 20 and 23 stop the movie and share
the timer reset and next-mode update on current work. Mode 18 and mode 22
retain separate main-menu entry/continuation behavior. No alternate provider
declaration, fixed register, or empty compiler operand is used.

### Recovering the title owner

The lower text boundary is 0x00226408, the first title cursor routine after
the six sound shims. The upper boundary remains 0x00229030. The native
boundary scan groups titleAllocWork through titleExit across the old cut:
both use the actual name at 0x0053DD98. This is corroboration, not proof of
the unique historical source layout, since a named external string could
also explain the common address.

The normal compiler packs the renderer's menu literals, the texture path,
the texture-loader table, the process name, the movie diagnostic and the
main dispatch table in one read-only input beginning at 0x0053DCD0. In a
separate main object the unshared diagnostic cannot be its first literal
at 0x0053DDA8: the actual switch table requires 16-byte object alignment.
The title start also agrees with the transition from sound to title
small data at 0x0054FD28. The original four pointer rows stay at 0x00342FD0,
with all ten relocated entries intact. The source retains the existing eight named
menu arrays so generation recognizes that the title unit defines them;
ordinary literal emission was a separate boundary probe.

A control restores the real data but retains the old text split: the
otherwise-identical native image differs in the title movie gate's branch
annul bit. With all real title providers in the common owner, that branch
matches as well. The regroup preserves the provider bodies, both tables,
the text and data of neighbors, and the complete retail executable.
