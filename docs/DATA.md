# MAIN executable data tracking

## Opaque US read-only span

The 144 bytes at `[0x8010C260,0x8010C2F0)` are **reproduced but not
identified**. The user accepted them as opaque storage after a bounded
search for an owner found none. Padding is possible but not proven.

- **Reproduction (verified):** `src/data/opaque_8010C260.c` declares one
  144-byte zero array. The pinned compiler places it in `.rdata`, and its
  bytes, length and address match retail. It receives ordinary data credit
  under the extra `main_data_accepted_opaque` category. The denominator
  is unchanged.
- **Identification (unknown):** the source does not describe the original
  declarations, their boundaries or their purpose. The name is a
  placeholder. `data_progress.ACCEPTED_OPAQUE` allows this one exact zero
  object and rejects any other row marked `accepted_opaque`.

`tools/match_data.py` links the switch table, this object and the animation
strings in that order in `local/build/data/camera_strings/module.elf`. The
42-entry table ends at `0x8010C260`; `D_8010C2F0` begins the strings. The
entire read-only section `[0x8010C1B8,0x8010CB30)` is fingerprinted and
compared directly with retail when `--target-exe` is supplied. This is a
native partial link, not a bootable executable.

### Reference search before acceptance

A December 2026 scan of the US executable and its six overlays found
no reference to the interval:

- No 32-bit value in `[0x8010C260,0x8010C2F0)` occurs at any byte
  offset, aligned or not.
- No `lui` of `0x8011` (or `0x8010` before `ori`) in any register is
  followed within 256 instructions by an immediate that completes an
  address in the interval. The earlier scan stopped at 32 instructions.
- The only switch reference to `0x8010C1B8` is at `0x80039C7C`. The bound
  check at `0x80039C64` is `sltiu 42`, so the index cannot run past
  the table into the interval.
- The first animation string is reached only through its
  `gGabeAnimFiles` pointer.

The SF2 December `SYPHON.MAP` lists only group sections, with no symbol
or object in the equivalent interval. A computed access remains possible.

### Cross-build evidence for the 144 bytes

The camera switch and animation filenames identify the same interval in
six authenticated SF3 builds. The 42 case targets in each PAL build are
each US target plus `0xD0`. The next `0x840` bytes starting at
`DETH90.HAN` match the US strings in all five builds.

| Build | First zero after the switch | First animation string |
| --- | --- | --- |
| US | `8010C260` | `8010C2F0` |
| PAL English | `8010C380` | `8010C410` |
| PAL French, Italian, Spanish | `8010C14C` | `8010C1DC` |
| PAL German | `8010BFB0` | `8010C040` |

The start address changes modulo 16 while the length stays fixed. Ordinary
alignment to the next 8- or 16-byte boundary cannot explain the interval.
A scan of each executable and its six standalone overlays found the switch
base and the pointer to the first string, with no direct reference into the
gap. The scan checked aligned pointers and same-register LUI pairs within
32 instructions. Indirect access through a computed offset remains possible.

Two SF3 development builds preserve filenames inside this interval.
The August build at `8010E0F8` and the NTSC demo at `8010CA6C` contain
80 zero bytes, `s/path.c`, 32 zero bytes, `h/object.h`, 32 zero bytes
and a second `h/object.h`. Each string occupies 12 bytes with padding.
All 42 case targets move by `+0xE04` and `+0x6F8` respectively. The same
`0x840` bytes of animation strings follow both 180-byte intervals.

The October build at `8010C380` and Spanish demo at `8010AC1C` instead
have 144 zero bytes. Their switch targets move by `+0xD0` and `-0x574`.
The filenames establish three zero-filled runs in the earlier layouts.
Their absence in retail leaves the individual declarations unresolved.

Four SF2 development executables have a longer interval in the equivalent
position. The December and January builds with symbol maps place its start
at `80102BEC` and `8010726C`. Each development interval contains 80 zero bytes, the
word-aligned `s/path.c` filename, 32 zero bytes, `h/object.h`, another 32
zero bytes and a second `h/object.h`. Five path assertions reference the
first filename. Removing the three 12-byte literals leaves exactly the
144 zero bytes seen in US and PAL SF2 retail and all six SF3 builds.

With the pinned GCC 2.7.2 compiler at `-O2 -G8`, an unused 80-byte
constant and three unused constants of 32, 16 and 32 bytes produced
identical linked code and read-only data in test cases. Only the object
symbols distinguished those declarations.

This comparison suggests the gap could contain several source files'
constants. It cannot establish the original US SF3 declarations or even
their boundaries, so the single reproducing array is not a claim about them.

## MAIN layout

SF3 has no linker map. The MAIN executable (`SCUS_946.40`, PS-X payload
`0x80010000`-`0x801DC000`) is partitioned as follows; the boundaries are
reconstructed from the startup code and the SF2 prototype `SYPHON.MAP`.

| Range (exclusive end) | Bytes | Content | ByteMatch |
| --- | ---: | --- | --- |
| `0x80010000`-`0x8010B510` | 1,029,392 | core `.text` (incl. the 182,296-byte animation HOG at `0x800C6168`) | `main_code` (846,432 bytes after all code exclusions) |
| `0x8010B510`-`0x8010EF00` | 14,832 | `.rdata`: string literals, jump tables, const tables | `main_data`, `main_rdata` |
| `0x8010EF00`-`0x80121938` | 76,344 | `.data`: initialized globals and tables | `main_data`, `main_idata` |
| `0x80121938`-`0x801221D8` | 2,208 | `.sdata`: gp-relative small initialized globals | `main_data`, `main_sdata` |
| `0x801221D8`-`0x80146950` | 149,368 | `.sbss`/`.bss` (zero in the file) | not data; excluded |
| `0x80146950`-`0x80170728` | 171,480 | overlay load region (zero in the file) | excluded |
| `0x80170728`-`0x8018B338` | 109,584 | embedded HUD TIM HOG + padding | excluded (archive) |
| `0x8018B338`-`0x801AB4A0` | 131,432 | embedded effect TIM HOG + padding | excluded (archive) |
| `0x801AB4A0`-`0x801DC000` | 199,520 | embedded XLOAD bundle HOG (nests the TITLE HOG and an INIT.OVL copy) + padding | excluded (archive) |

The three contiguous initialized sections contain 93,384 physical bytes.
Removing [136 bytes of alignment](#us-initialized-section-alignment) and adding
392 initialized bytes embedded in text and 24 [SDK signature bytes](SDK.md#psyq-45-signatures)
brings the MAIN data scope to 93,664 bytes. Each object earns credit when its source reproduces its
entire retail allocation.

## Boundary evidence

* `.rdata` start: the last core function (`FlushCache`, 16 bytes) ends at
  `0x8010B510`; the following bytes are padding and read-only data, exactly as
  in the SF2 prototype (`.text` then `.rdata`).
* `.rdata`/`.data`: the 48 bytes at SF2 `.data` start (`0x801058F0`,
  `d0 ff ff ff 9c ff ff ff e0 ff ff ff ...`) occur in SF3 at `0x8010EF00`,
  right after the last libgpu/libcd `.rdata` strings (`"wait (dmaf clear/W)"`)
  and their alignment padding.
* `.data`/`.sdata`: the startup code at `0x800FB3E4` sets `gp = 0x80121938`.
  In the SF2 prototype `_gp` equals the `.sdata` start (both `0x80117F74`).
* `.sdata` end: the startup BSS clear loop (`0x800FB438`) starts at
  `0x801221D8` and stops at `0x80146950`.

The region after the overlay load area holds three HOG archives (format:
`docs/formats/tools/hog.py`), appended to the load image and used in place
from the heap (`0x80015B34` stores the base `0x80170728`):

| Address | Archive | Blocks | Last data byte |
| --- | --- | ---: | --- |
| `0x80170728` | HUD TIMs (`AMGA.TIM` ... `WEPTRIM.TIM`) | 97 | `0x8018B334` |
| `0x8018B338` | effect TIMs (`90SIDE.TIM` ... `YELOSHOT.TIM`) | 118 | `0x801AB46A` |
| `0x801AB4A0` | XLOAD bundle (`BEEPSX.VB/VH`, `GLOBAL.DAT`, `INIT.OVL`, ..., `ZZZZLOAD.TXT`); block `0x801C6250` is the TITLE HOG (`LOAD.TIM`, `MINIGAME.TIM`, ...) | 8 | `0x801DBF83` |

The rest of the range is zero padding. These are assets (documented by the
assets agent, not tracked by ByteMatch), so they are excluded from the data
denominator; each archive's range, size, SHA-256 and header evidence is pinned
as its own `excluded` row in `config/main_data_scope.json`.

Embedded archives are excluded from both the code and the data denominators
(user decision 2026-12-03); compiled data tables stay tracked as data. A scan of
MAIN, the six `BIN/*.OVL` files and the four unique FOG level modules for HOG
headers finds exactly these five HOGs (four top-level plus the nested TITLE
HOG) and nothing in the overlays.

A fourth embedded HOG holds 166 player animations (`CLIMBA.HAN` ...
`WKRHL2.UPR`). Its terminal offset at `0x800C6414`, relative to the data
start at `0x800C6B1C`, puts the end at `0x800EF7D4`. Using the next SDK
function as the end of the last block would include unrelated tables.
The existing `main_code` exclusion through `0x800F2980` is unchanged.

| US range (exclusive end) | Evidence after the final animation |
| --- | --- |
| `0x800EF7D4`-`0x800F13C4` | `InitCasRetailTables` walks 149 actions at 48-byte intervals. Their indices cover 0 through 148 once each. |
| `0x800F13C4`-`0x800F1640` | `iSndRegisterXA` selects SCN1 or SCN2 and registers TRSH separately. The three records start at `0x800F13C4`, `0x800F14E8` and `0x800F159C`. |
| `0x800F1640`-`0x800F2960` | `InitCasRetailTables` walks 153 animation records at a 32-byte stride before the signed `-1` index at `0x800F2960`. |

These observations establish references, not reconstructed table contents.
They grant no new code or data credit. The SDK starts at `0x800F2980`.

## Overlay data

The six `BIN/*.OVL` files keep their existing file-backed non-code ranges
(20,664 bytes, `overlay_data`). The four unique FOG level modules add their
pre-code header bytes and post-code bytes before the `0xCD` sector fill
(424 bytes) to `overlay_data` and a new `level_overlay_data` category.

## Reconstructing data

`config/data_objects.json` lists reconstructed data objects (name, section,
address, size, retail SHA-256, source file under `src/data/`). Run

```sh
python tools/match_data.py --verify [--target-exe .../SCUS_946.40]
```

Each source file is compiled with the project compiler (`gcc-2.7.2-cdk`,
`-O2 -G8`) and maspsx, linked at its first object's address, and must emit
exactly the listed bytes (all its `.rdata/.data/.sdata` in one output
section). Only exact objects receive `matched_data` credit; `matching.py`
writes matched base/target data ELFs for them and the remaining bytes stay
target-only.

## What is reconstructed

`src/data/` holds the reconstructed objects. Kinds, in order of certainty:

* **Prototype-identical objects**: SF2 `SYPHON.MAP` data symbols whose bytes
  occur exactly once in SF3 data (animation sequences `seq_*`, joystick maps,
  edge-grab tables, LIBGTE `rsin_tbl`/`rcossin_tbl`/`ratan_tbl`/`SQRT`,
  LIBSPU/LIBCD tables, ...). Name from the map; extent to the next map symbol.
* **Prototype pointer tables**: same layout as the SF2 object with pointer
  slots relocated (`gDispatchFunctions`, `gCASAnimSeqList`, `gGabeAnimFiles`,
  `ssCmdArray`, `ssCondArray`, ...). Pointer targets are linker symbols named
  after matched functions or by address.
* **SF3 counterparts**: same size and relative position as an SF2 object with
  at least 75% identical words (`mEdgeDetectionInfo`, `mGameCameraParams`,
  several `seq_*`); contents are the SF3 values.
* **String literals** (`strings_<address>.c`) and **code-address tables**
  (`jtbl_<address>.c`, switch tables and function-pointer arrays) with
  placeholder `D_`/`L_`/`jtbl_` names.

Element types are storage widths (`unsigned int`/`short`/`char`) unless the
layout is known; the original struct declarations are still to be written.
Unidentified data is not dumped as anonymous byte arrays: it stays unmatched.

## US music table and CD error buffer

The old prototype-based split started `xDir`, `mExciteLevelModTable` and
`cdError` four bytes early. The linked US callers give these boundaries:

| Start | Owner | Native evidence |
| --- | --- | --- |
| `0x80117D7C` | Four consecutive four-byte bone tables | `WhichBoneIsHit` uses `mBoneHitTorso`, `mBoneHitRight`, `mBoneHitLeft` and `mBoneHitFrontBack` at successive four-byte intervals. |
| `0x80117D8C` | `xDir` | `DamageShowObjectBulletHole` passes this direction vector. |
| `0x80117D9C` | `mExciteLevelModTable` | `SoundProcessThreat` uses indices 0 through 10, including the shoot bonus at +10. |
| `0x80117DA8` | `cdError` | `CheckStreamRequests`, `UnpauseTerrain` and MOVIE all address this buffer. |
| `0x80117DD0` | `ssCondArray` | `ssEvaluateIf` indexes this independently linked handler table. |

These eight addresses are each `0x2CD4` above the corresponding SF2 US
binding at `1a7b9297`. The 40-byte interval from `cdError` to `ssCondArray`
also agrees with the prototype map (`0x8010E3E4` to `0x8010E40C`). This is
an allocation boundary, not a claim that every byte is written at runtime.
Only the last four bytes of the buffer were previously unaccounted for.

## US PsyQ scalar exports

Five named exports fill 18 bytes between previously matched objects. The
addresses below are storage addresses, not proof of the original C types.
Use `tools/psyq_lib.py` on the private 4.4 archives to inspect the named
members' `.data` exports and `.text` patches. The manifest pins each scalar
separately. No adjacent export or section alignment earns additional credit.

| Address | Export | Independent placement evidence |
| --- | --- | --- |
| `0x8011AA04` | `_qin` | LIBGPU SYS +376, between `GEnv` and `_qout`. The retained queue code has 21 HI/LO pairs for +376 and 20 for +380. All 82 patch words agree using `0x800F3A80` as the offset origin for this run only, not the base of the complete SYS member. |
| `0x8011AA3C`, `0x8011AA40` | `GsADIVZ`, `GsADIVW` | LIBGS GLOBAL +0 and +4. The unrelocated 16-byte section occurs once and places `GsADIVH` at +6. |
| `0x80120CE8` | `_stacksize` | LIBSN SNDEF +0. The eight-byte section occurs once and places `_ramsize` at +4. |
| `0x80121114` | `_spu_env` | LIBSPU S_INI +108, after the 48-byte voice center-note table and before `_spu_isCalled`. `_SpuInit` +208/+212 constructs the address and stores zero there. |

## US initialized-section alignment

`config/main_data_scope.json` retains the original physical section boundaries
and hashes. Its 24 `alignment` rows are complete, previously unmatched gaps.
They remove 124 `.rdata` bytes and 12 `.data` bytes without awarding credit.
`tools/data_progress.py` checks their exact owner-relative positions, zero
hashes and adjacency to the existing allocations. No existing object's
word-rounded extent changes. The US data denominator goes from 263,066 to
262,930, with 262,786 matched bytes in both reports.

The historical C builds emit these `.align 3` switches. Each row has one
unrelocated four-byte word after the listed `R_MIPS_32` entries, rounding
the table to eight bytes **relative to the input section**, not necessarily
at an eight-byte retail address. `tools/match_shared.py` checks the object
relocation sequence and linked fill in addition to the retail table hash.

| Source function | Table start | Entries | Fill start |
| --- | --- | ---: | --- |
| iGameCameraSetMode | `8010C134` | 15 | `8010C170` |
| PLAYERObjDispatch | `8010CB90` | 45 | `8010CC44` |
| PlayerEdgeGrabCASAnimCB | `8010CC48` | 69 | `8010CD5C` |
| PlayerUseCAS | `8010CD60` | 17 | `8010CDA4` |
| iSniperUpdateMode | `8010D01C` | 9 | `8010D040` |
| iAddTargetCursor | `8010D300` | 5 | `8010D314` |
| iPlaceTargetCursor | `8010D318` | 5 | `8010D32C` |
| InterfaceUpdate | `8010D330` | 15 | `8010D36C` |
| iAnimateMenu | `8010D370` | 25 | `8010D3D4` |
| sf_func_8008022C | `8010D580` | 9 | `8010D5A4` |

The first eight entries of `jtbl_8010D2E0` belong to `iInterfaceUpdatePointers`;
the final five belong to `iAddTargetCursor`. `iAnimateMenu` has another 25
entries at `8010D3D8`. Only the internal gap counts as alignment here, not
the isolated build's overrun at `8010D43C`.

For PsyQ, `tools/match_sdk.py` checks each full private 4.4 member data
section at its unique US location. It rejects symbols in the gaps and checks
the exact relocation offsets, label expressions and linked targets. The
following addresses are hexadecimal; offsets and lengths are decimal.
The reference column identifies the native low-half instruction for the
table or final string. Section ends round to 16 bytes relative to the
member; internal switch tables align to eight. No alignment is inferred
from an unreferenced zero run alone.

| Member | Base / bytes | Native reference and extent | Unowned offsets, end exclusive |
| --- | --- | --- | --- |
| LIBGS GS_123 | `8010E3A8` / 144 | `800F29EC`, 35 cases | 140-144 |
| LIBC SPRINTF | `8010E438` / 224 | `800F3424`, 45 cases at +40 | 220-224 |
| LIBETC INTR | `8010E798` / 112 | `800F7CF4`, string +80 through NUL at +104 | 108-112 |
| LIBPAD PADENTRY | `8010E808` / 32 | `800F888C`, five cases | 20-32 |
| LIBCD CDREAD | `8010E858` / 80 | `800FA210`, string +48 through NUL at +65 | 68-80 |
| LIBCD ISO9660 | `8010E8A8` / 496 | `800FAF4C`, string +460 through NUL at +489 | 492-496 |
| LIBCD TYPE | `8010EB30` / 32 | `80101E14`, `CD001` at +16 through NUL at +21 | 24-32 |
| LIBETC INTR_DMA | `8010EBA0` / 48 | `80103E84`, string +28 through NUL at +42 | 44-48 |
| LIBCD BIOS | `8010EBD0` / 608 | `80106138` string +420, `80105E44` five cases +432, `80106F28` final string +584 through NUL at +595 | 428-432, 596-608 |
| LIBSPU S_SVA | `8010EE70` / 64 | `80108AEC`, `80108BCC`, two seven-entry tables | 28-32, 60-64 |
| LIBSPU SPU | `8010EEB0` / 80 | `8010A340`, string +52 through NUL at +71 | 72-80 |
| LIBGTE RATAN | `80119D5C` / 2,064 | `800F307C`, `800F3104`, 1,025 halfwords in a 2,052-byte allocation | 2,052-2,064 |

The PADENTRY and BIOS relocation origins are local to the switch labels,
not proof of a contiguous text member. The BIOS data also matches the
4.5 member with switch origin `80105BF0` instead of `80105BF8`. Both RATAN
versions match the entire section. SF1 `2687a1d1` independently distinguishes
the 1,025 entries from the assembler tail.

**Accepted opaque, semantics unknown:** `[8010C260,8010C2F0)` (144 bytes;
[see above](#opaque-us-read-only-span)). `CAMERAObjDispatch`
ends its 42-entry table exactly at the start, with no assembler overrun.
The last non-null `gGabeAnimFiles` pointer selects the string at the end.
SF2 `8305c483` `src/data/rdata_80109558.c` explicitly borrows this SF3 split,
so it is not independent evidence of ownership or alignment.

## Display defaults embedded in text

SF2 `c98527cc` identifies three display words after a return and its
delay slot. SF3 matches those first 12 bytes and has an additional
writable word before the next owned routine at `0x8001D7B0`. No direct
branch, jump or call enters the 16-byte interval in the US executable.

| US address | Initial value | Evidence |
| --- | --- | --- |
| `0x8001D7A0` | 110 | `EGSDisplaySetFlashTime` writes `gFlashIntensity[0]` at `0x80016E5C`. The sector sorter reads it at `0x8001EA0C`. |
| `0x8001D7A4` | `0x000F0F0F` | The save and load routines read and write `gAmbientLight` at `0x800B0A6C` and `0x800B0D38`. |
| `0x8001D7A8`, `0x8001D7AC` | Zero | The display code clears each word at `0x800134C0` and `0x800134C8`. |

`src/data/display_globals.c` reproduces the two initialized defaults.
The two zeroed slots follow the same accounting as the runtime pointer
at `0x8001CD9C`. They receive no code or initialized-data credit.

## Normalization table embedded in text

The complete `_nrm_dat` table at `0x800C1184..0x800C1304` is reconstructed
as 192 constant unsigned halfwords in `src/data/nrm_dat.c`. Entry `n-64` is
`floor(32768 / sqrt(n))`, for `n=64..255`. Exact integer arithmetic
`isqrt((1 << 30) // n)` independently regenerates every value. The compiled
384-byte object matches retail and the entire table at mapped SF2 prototype
address `0x800BC288`.

For positive squared lengths, `LOSVectorNormal` normalizes into the mantissa
range 64..255, subtracts 64 and reads a signed halfword at twice the resulting index.
All factors are positive and fit that load. The preceding function returns at
`0x800C117C` with its delay slot at `0x800C1180`; the next function starts at
`0x800C1304`. The canonical data build emits only a 384-byte read-only section.

The source object must match the full symbol, address, extent and fingerprint
of its existing named initialized-data exclusion. Duplicate exclusion symbols
are rejected. No code or data denominator changes. Runtime work buffers and
the particle code reservation have no initialized-data symbol and remain
ineligible for this data credit.
