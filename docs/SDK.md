# Sony SDK library code in MAIN

The last 101,264 bytes of MAIN core `.text`, `0x800F2980`-`0x8010B510`, are
Sony library code linked from the PsyQ SDK and SCEA's 989 Sound driver. They
are tracked as the ByteMatch category `sdk_library` (a subset of
`main_code`; the `main_code` totals are unchanged). `config/sdk_ranges.json`
holds the library runs and the 393 identified functions; the agent-facing
copy is `agents/_claims/SDK-RANGES.txt` on the build host.

## Identification

Every SF2 prototype `SYPHON.MAP` (disc4) function from `Gssub_make_matrix`
(`0x800E9928`, the first library function after the game's data-in-text) to
the end of `.text` was searched in SF3 retail `.text` with relocation-masked
signatures (J/JAL targets, `lui` immediates and non-stack load/store and
`addiu`/`ori` offsets masked; `li` immediates kept):

* 344 functions are unique masked matches;
* 39 short or duplicated bodies (BIOS call stubs, 16-32 byte wrappers) were
  placed at the hit nearest the position predicted by their unique
  neighbours (the link order is the same as in SF2);
* 6 were placed by contiguity; 4 are absent or rewritten in SF3
  (`GetClut`, `SetSprt`, `snd_SetMIDIRegister`, `CdDiskReady`);
* the 2,260 bytes not covered by a prototype name all sit inside 989snd
  runs: newer 989snd routines (for example `snd_GetDopplerPitchMod` at
  `0x800FB514`, already matched in this repo).

Nothing before `0x800F2980` matches a prototype library function, and
everything from there to the end of `.text` does, so the range is one
contiguous block.

| Library | Bytes |
| --- | ---: |
| 989SND (SCEA 989 Sound, `snd_*`) | 29,420 |
| LIBCD (incl. streaming `St*`) | 14,040 |
| LIBPAD | 11,368 |
| LIBGPU | 10,808 |
| LIBSPU | 10,152 |
| LIBGS | 7,656 |
| LIBGTE | 7,516 |
| LIBC2 | 4,072 |
| LIBETC | 3,160 |
| LIBAPI | 2,720 |
| LIBSN | 296 |
| LIBDS | 56 |

## Version

`.rdata` carries the library RCS ids `sys.c 1.140 1998/01/12` (LIBGPU),
`intr.c 1.75 1997/02/07` (LIBETC) and `bios.c 1.86 1997/03/28` (LIBCD), and
`.data` the banner "Library Programs (c) 1993-1997 Sony Computer Entertainment
Inc." The SF2 prototype, SF2 retail and SF3 August builds carry the same ids,
so all three games link the same early-1998 PsyQ runtime (libgpu 1.140 is the
PsyQ 4.3-era LIBGPU). The exact release number is not proven by these strings.

## Matching the SDK

Library objects were not compiled with the game's compiler settings (several
are hand-written assembly, e.g. LIBGTE and the BIOS stubs), so they are best
matched from the original library objects. That needs, supplied by the user
(nothing is downloaded): the PsyQ 4.3 (or the release whose LIBGPU contains
`sys.c 1.140`) `LIB` folder - `LIBAPI.LIB`, `LIBC2.LIB`, `LIBCD.LIB`,
`LIBDS.LIB`, `LIBETC.LIB`, `LIBGPU.LIB`, `LIBGS.LIB`, `LIBGTE.LIB`,
`LIBPAD.LIB`, `LIBSN.LIB`, `LIBSPU.LIB` - and the matching SCEA 989snd
library. Until then SDK functions can still be matched from C like any other
routine (36 small ones already are); they count in both `main_code` and
`sdk_library`.

SDK library data (for example `rsin_tbl`, `SQRT`, `GEnv`, `_spu_*`) lives in
the normal `.rdata/.data/.sdata` ranges and is tracked there (docs/DATA.md).
