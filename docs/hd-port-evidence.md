# Evidence from the SMT3HD code

*Shin Megami Tensei III Nocturne HD Remaster* for PC (Steam app 1413480) is a
Unity 2019.4.10f1 build compiled with il2cpp (metadata version 24.2). Its game
code is this game's C translated to C#, then compiled to native x64 by il2cpp.
[HD alignment](hd-alignment.md) already uses the translation for names,
parameters and member order. This page covers what the translation's *shape*
proves, the four evidence lists `tools/hd_metadata.c` writes, and which code
rule each one serves.

## What the translation kept

These hold across `Assembly-CSharp.dll`'s 2,103 game classes and 13,083
methods:

- **One class per C source file, all static.** `effPCPMisc` has 371 methods,
  all static. `dds3KernelDraw` has 81 static methods and 238 static fields,
  which are the file's globals (`dds3DrawFlag`, `dds3QuakeFrame`). A class
  name is a unit name, and its methods are the unit's functions.
- **One class per header.** `basic_H`, `camp_H`, `field_H`, `newdata_H`,
  `libsdf_H` and `kernel_H` hold the header's typedefs as nested classes
  (`basic_H.dds3PoseSet_t`, `newdata_H.datUnitWork_t`). The `_t`/`_tag`
  names and the member order are the C ones, padding included:
  `dds3PoseSet_t` ends `flag, r, frameFall, pad`.
- **Anonymous unions and structs became `AnonymousClass`**, `AnonymousClass2`
  and so on, nested in their owner (`sdfGrStdDrawEnv_t/AnonymousClass`).
  **Function-pointer members became delegate types** named `<member>Delegate`
  (`sdfGrOt_t/regFuncDelegate`). Neither naming is a C# programmer's; they
  mark a mechanical translation.
- **Function-scope statics moved to class level as `<function>_<local>`.**
  C# has no function-local statics, so `static u32 serialCounter;` inside
  `dds3SerializeID` became the field `dds3SerializeID_serialCounter`. This
  tree has that variable as a file-scope global named `dds3ObjectIdCounter`
  in `dds3Basic.c`. The field gives both its original name and its owner.
- **The PS2 hardware is modelled, not replaced.** The VU0 macros of
  `libsdf.h` survive as the 84 methods of `libsdf_H.SDF_VU0` (`LOADMATRIX`,
  `COPYMATRIX_A_TO_B`, `SCALE_XYZ`, `APPLYMATRIX`...), and the VU0 registers
  they use are static fields `libsdf_H.sdf_vu0r.mtx_A`, `mtx_B` and `mtx_C`.
  `COPYMATRIX_A_TO_B` compiles to four 16-byte copies from `mtx_A` to
  `mtx_B`. GIF and DMA tag records (`sdfGifTag_t`, `sdfDmaTag_t`,
  `sdfGrTagXYZ2_t`) survive as types.
- **Bodies keep the original's statements**, quirks included.
  `datCalc.datGetBaseMaxHp` computes `(level + param 3) * 6`, capped at 999
  unless flag `0x20` is set, in *both* arms of `if (flag & 4)`, exactly as
  [`datCalc.c`](../src/smt3/newdata/datCalc.c) has it. The duplicated branch is
  the original's, not a matching trick, which is what R36 asks a label to
  claim.

## What it cannot show

The PC build is packed and protected. **1,856 of the 13,083 game methods
(14%)** begin with a jump into the protector's writable, executable section,
so their native bodies cannot be read from the binary
(`config/smt3/hd_protected.txt`). Examples are `dds3KernelDraw.dds3SetQuake`
and five of `dds3AreaBasic`'s twelve methods. Their signatures, names and classes are intact,
because those come from the metadata. Any HD *body* for one of these methods
was not read from the shipped code, so check where it came from before using
it as a lead in [HD alignment](hd-alignment.md)'s body pairing.

## The evidence lists

`tools/hd_metadata.c` writes these into `config/smt3/`. They are generated:
regenerate them, never edit them.

| file | contents | rule it serves |
|---|---|---|
| `hd_sdf_vu0.txt` | the 84 `libsdf.h` VU0 macro names | R18: `SDF_VU0_<name>` in `include/ps2asm.h` is an original inline-asm helper, so a function using it counts. Other emitters are reconstruction aids. |
| `hd_padding.txt` | `<type>\t<member>` for padding the original named | R17: a `pad*` member listed here is genuine; any other one stands for unknown members (R27: name it by offset) |
| `hd_static_locals.txt` | `<function>\t<local>\t<C# type>\t<HD class>`, 145 rows | R2/R12 ownership and R7 names: the global at that address is a `static` local of `<function>`, named `<local>` |
| `hd_protected.txt` | `<HD class>\t<method>` | provenance: no readable HD body |

`tools/rules.sh` reads the first two. The third is a work list: moving a
global into its function as a `static` local is [checked]. ee-gcc emits it as
a local `name.N` symbol, which can move data within the unit, so `ninja` must
stay byte-identical.

## Regenerating the lists

You need your own Steam copy of the remaster and Windows to run it.

1. Build the reader for the running game (MinGW or MSVC):

   ```sh
   x86_64-w64-mingw32-gcc -O2 -o build/hd_memdump.exe tools/hd_memdump.c -lpsapi
   ```

2. Run it, then start the game and wait for the title screen. It only reads
   the process: it waits for `smt3hd.exe`, lets the unpacker settle and
   writes `GameAssembly.dll`'s image with file offsets equal to RVAs.

   ```sh
   build/hd_memdump.exe smt3hd.exe GameAssembly.dll \
       "<steam>/steamapps/common/smt3hd/GameAssembly.dll" build/GameAssembly.flat.dll
   ```

3. Extract the lists. The reader finds il2cpp's `CodeRegistration` and
   `MetadataRegistration` itself; pass `--code-reg`/`--meta-reg` if a future
   build moves them out of its search.

   ```sh
   cc -O2 -std=c99 -o build/hd_metadata tools/hd_metadata.c
   build/hd_metadata build/GameAssembly.flat.dll \
       "<steam>/steamapps/common/smt3hd/smt3hd_Data/il2cpp_data/Metadata/global-metadata.dat" \
       config/smt3
   ```

The dumped image is the publisher's code: keep it under the ignored `build/`
and never commit it. Only the four name lists are tracked.
