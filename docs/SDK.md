# SDK and sound-library code

## Retained LIBPRESS code in MOVIE

`config/overlay_sdk_functions.json` records the PsyQ 4.4 `LIBPRESS.LIB/LIBPRESS`
member retained in USA retail `MOVIE.OVL`. Its five export spans occupy
`+0x13F0..+0x18C0`, covering 1,232 bytes.

| Export | MOVIE offset | Bytes |
|---|---|---:|
| `DecDCTReset` | `0x13F0` | 52 |
| `DecDCTBufSize` | `0x1424` | 12 |
| `DecDCTin` | `0x1430` | 124 |
| `DecDCTout` | `0x14AC` | 32 |
| `DecDCToutCallback` export span | `0x14CC` | 1,012 |

The final export span contains seven unnamed internal helpers and eight bytes
of original section alignment. The 24-byte C view at `+0x1824`,
`movieGetPointedWordGuess`, describes one of those SDK helpers. Its progress
ownership is the SDK export span. This migration adds 1,208 net matched bytes.

`tools/match_overlay_sdk.py` pins the archive and original object hashes,
resolves all 90 retained relocations through the piecewise text placement,
and verifies every resulting instruction against retail. It also verifies
the original 80-byte read-only section. Two initialized data words differ
from the SDK object. The writable section supplies relocation address bindings.
Data progress follows the reconstructed retail data objects.

The retained code belongs to `overlay_code`, `overlay_movie`, `overlays` and
`sdk_library`. The SDK category combines the MAIN library region and these
MOVIE spans. The ownership audit rejects overlapping game-C credit, including
short helpers whose instruction shapes also occur in other code.

```sh
python tools/match_overlay_sdk.py --analysis-root D:/Claude/SF3/analysis
python tools/match_overlay_sdk.py --verify
```

The first command verifies local retail files against the original SDK archive.
CI uses the second command to validate the authored manifest and placements.

## Memory-card SDK objects in MOVIE

The memory-card objects, SDK C and retained BIOS exports add 6,592 verified code bytes
beyond the LIBPRESS spans.

| Archive member | MOVIE text interval | Bytes | Resolved relocations |
|---|---|---:|---:|
| `LIBMCRD.LIB/LIBMCRD` retained exports and private routines | `+0x18F0..+0x1A08`, `+0x1D24..+0x1D8C`, `+0x2034..+0x28CC`, `+0x2B28..+0x2C58`, `+0x2DC8..+0x2FD8` | 3,416 | 241 |
| `LIBMCRD.LIB/INIT` | `+0x18C0..+0x18F0` | 48 | 3 |
| `LIBMCRD.LIB/USERFUNC` | `+0x30B0..+0x31C0` | 272 | 26 |
| `LIBCARD.LIB/PATCH` | `+0x4384..+0x4554` | 464 | 24 |
| `LIBMCRD.LIB/BIOS` retained exports | `+0x31C0..+0x3820` | 1,632 | 245 |
| `LIBCARD.LIB/CARD` | `+0x3830..+0x3870` | 64 | 2 |
| Seven `LIBCARD.LIB` BIOS API objects | offsets below | 112 | 0 |

`USERFUNC` contains four exports. `PATCH` contains three exports and a
152-byte private text prefix, recorded as an original object text span.
The original object verifies that prefix's full extent and relationship to
the exports. It is not assigned an invented SDK function symbol.

The BIOS member retains 15 complete export spans across three original text
intervals. Its original 48-byte `_card_open` and 32-byte `_card_close` exports
are absent and receive no credit. Piecewise placement binds its remaining
internal references, with six external calls bound to known MAIN SDK entries.
Its 64-byte BSS section supplies relocation addresses only.

The seven 16-byte API objects export `_card_info` at `+0x3820`, `_card_load`
at `+0x3870`, `_new_card` at `+0x4310`, `_card_write` at `+0x4320`,
`InitCARD2` at `+0x4330`, `StartCARD2` at `+0x4560`, and `_card_read` at
`+0x4570`. Each complete original object has zero relocations and verifies
byte-for-byte. Zero relocation counts are checked explicitly.

`CARD` calls `_new_card` and `_card_write` through named exports in the same
retail overlay. The verifier resolves these through registered object and
symbol identities, then checks the targets' pinned original exports and full
extents before returning any linked results. Arbitrary addresses, private text
prefixes and exports in another overlay cannot supply these bindings.

The manifest covers 55 original SDK spans and four SDK C routines in MOVIE,
totaling 7,824 code bytes. The original-object spans have 631 verified text relocations.
Each archive and original object is fingerprinted.
`USERFUNC` also has a verified 32-byte read-only section. Its 16-byte data
and 80-byte BSS sections supply relocation addresses only. `PATCH` has a
16-byte BSS binding. These bindings add no data credit. Absent or empty
sections are supported without inventing retail data objects.

The `LIBMCRD` member contributes the complete `MemCardStart` (112 bytes), `MemCardStop` (64 bytes),
`MemCardCallback` (20 bytes) and `MemCardSync` (284 bytes) exports.
`MemCardStop` references BSS, MAIN `VSyncCallbacks` and the registered original
BIOS `_card_stop` export in MOVIE. Its four operands verify independently.
The 104-byte `MemCardExist` and `MemCardAccept` wrappers each have nine
relocations. Both pass their immediate successor as the callback to
`UserFuncOpen`. Original and native control flow, return delay slots and
registration operands establish each boundary. The two callbacks remain
uncredited. The 656-byte read-only section supplies literal ranges `[0,40)`,
`[252,450)` and `[644,650)` plus two independently relocated tables. Only
word offsets 4, 8, 12 and 16 of the writable section supply bindings.

`MemCardReadData`, `MemCardWriteData`, `MemCardReadFile` and `MemCardWriteFile`
each register the immediately following callback. The four callbacks extend
to the next named export. Each file callback checks a 23-entry bound and
jumps through its own table. All 46 original table relocations must resolve
inside the associated callback and match the retail pointers. The tables
and strings add no code or data credit.

The 48-byte `INIT` export `MemCardInit` calls MOVIE's `InitCARD` and `StartCARD`
and MAIN's `_bu_init`. The first two routines rebuild from the SF2 SDK C port
at commit `b449fb44`, contributing 144 and 72 bytes through their return delay
slots. The eight alignment bytes after the compiled `StartCARD` are excluded.
The native `_patch_card_info` callee is now verified as assembly below.
`MemCardCreateFile` at `+0x2C58` rebuilds all 252 bytes with GCC 2.8.1
without assigning registers. Its path and error helpers are verified above;
`_card_create2` at `+0x3C50` is now rebuilt SDK C (below). Four alignment bytes are excluded.
`MemCardFormat` at `+0x2D54` differs from the archive implementation.
The SF2 `77f5c047` C wrapper rebuilds all 116 bytes with SF3 bindings,
including the busy string, state, private error mapper and the rebuilt
`_card_format2` at `+0x3880`. The 12-byte alignment overrun is excluded.
The public overlay SDK check rebuilds these four C routines without private inputs.

`MemCardStart` registers a private 172-byte VSync callback at MOVIE
`+0x2ED0..+0x2F7C`. The pinned original object's consecutive HI/LO expressions
at `+0x50/+0x54` must resolve to that exact private entry. The following original
JAL must call canonical `VSyncCallbacks`, with slot 7 supplied in its delay slot.
The complete original caller export must be retained and verified. The private
routine has a checked 24-byte frame, complete neighboring returns and a common
return/NOP, with every instruction structurally reachable. Both original and
retail code are checked for escaping control flow and outside direct references
to its interior. Original J/JAL targets are resolved from original relocation
expressions, independently of retail operands.

An original `MemCardOpen` JAL also establishes the following private leaf's
entry at source `+0x1B3C`. The path helper ends at `+0x1B98`, excluding
eight object alignment bytes. `MemCardReadFile` calls it at MOVIE `+0x24B0`.
`MemCardUnformat` ends at `+0x2E7C` before the private error mapper called
at `+0x29BC`. The
`referenced_private_function` span kind requires this closed evidence schema;
it does not permit arbitrary private slices. Existing complete private-prefix
and whole-section rules remain unchanged. The start/callback pair adds 284
bytes and 16 strictly resolved operands through BSS, retained text and the
registered original USERFUNC/BIOS exports. No data or padding credit is added.

## Library region in MAIN

The last 101,264 bytes of MAIN core `.text`, `0x800F2980`-`0x8010B510`, are
Sony library code linked from the PsyQ SDK and SCEA's 989 Sound driver. They
contribute to both `main_code` and `sdk_library`. `config/sdk_ranges.json`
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

## Private CD and controller functions in MAIN

The four routines at `0x800F9DD8..0x800FA338` come from the beginning of
`LIBCD.LIB/CDREAD`. The original `CdRead` and `CdReadSync` exports call the
private read routine, which registers its callbacks. That first range occurs
inside the coarse `strrchr` interval inferred from the SF2 prototype map.

The five callback entries at `0x80109908..0x80109F2C` come from
`LIBPAD.LIB/PADIF`. The SDK object and the packed game both install those
addresses in the existing `padIntFunc` table. The final 12 bytes of archive
alignment and the table's data are excluded from these code totals.

Each name containing `_text_` identifies a private function by its original
member offset. The verifier pins each archive and member, resolves all 250
relocations in the retained text, and follows control flow through every
instruction and delay slot. It counts 1,376 private CD bytes and 1,572
private controller bytes.

## PsyQ 4.5 signatures

Keep `SF_PSYQ_LIB` on 4.4. For US report generation and staging, set
`SF_PSYQ45_LIB` to the private directory containing `LIBC.LIB`, `LIBAPI.LIB`
`LIBGTE.LIB` and `LIBCD.LIB` (default `local/inputs/psyq45/LIB`). `tools/sdk_tags.py`
pins the 4.5 archives from `FoxdieTeam/psyq_sdk` revision
`c2ef6aec5823c6ca3a2ceef4ee370495e92fa4d2`, `psyq_4.5/lib`.

The eight-byte signatures at `0x80103CAC`, `0x80103FAC` and `0x80109798`
precede `puts`, `_96_remove` and `InitGeom`. Each is unrelocated. The full
32-, 32- and 144-byte members link exactly, including the five `InitGeom`
relocations. Only the signatures enter `main_data_sdk`; existing export
credit is unchanged. For the combined US link, the private build checks
each body, patch expression, import and export against the existing 4.4
input before using the pinned 4.5 signature. Each member occupies one ELF
section. The function starts eight bytes into it, with relocations moved
by the same amount. The final comparison checks the whole section against
retail and checks the signature and function hashes independently.
CI replays the three pairs using the pinned metadata without SDK files.

### LIBCD BIOS private entry

The 4.5 `LIBCD.LIB` BIOS private routine `[0x80105BF0,0x80106154)` earns
1,380 SDK bytes. The pinned member's first 4,356 bytes link through
`CD_initvol` with 350 resolved relocations, 102 in the private routine.
`CD_sync`, `CD_ready` and `CD_cw` call offset zero. The five original
switch relocations at `.rdata+432` reproduce `jtbl_8010ED80`. Both original
and linked control flow reach all 345 words, including delay slots. The
four apparent branches in the embedded animation HOG are not instructions.

The 608-byte read-only section and all 800 initialized bytes (46 pointer
relocations) agree with existing data. `CD_intstr` independently binds
the 48-byte BSS base `0x80146210`. No data or public export is counted
again. Stop before `CD_initintr` at object offset `0x1104`: SF3 places
`CD_init` there instead. The remaining ordinary SDK provider stays on 4.4.

## US MAIN SDK alignment

The original MAIN hash still includes all nine intervals identified by
`sdk_alignment` in `config/main_code_exclusions.json`. Each starts after
`jr ra` and its delay slot and ends at another independently linked symbol.
The verifier checks both owners and the zero hashes, and rejects incoming
direct transfers from code or aligned pointers from the payload.

* The original P06, P00, VMODE, MTX_07 and PADIF members include 44
  unrelocated trailing zeros in total. Their complete spans link exactly.
* The retained LIBCD SYS runs are separate. `CdStatus` to `SetVideoMode`
  spans 1,304 bytes (1,300 code + 4 fill). `CdIntToPos` to `ApplyMatrixSV`
  spans 400 (388 + 12). The last BIOS export to `DeliverEvent` spans 236
  (228 + 8). `CdGetDiskType` to `memcmp` spans 372 (360 + 12), not the
  GNU assembler's 368-byte standalone section.

The latter four symbol distances agree with the SF2 January map as
documented in SF2 round 193. The native SF3 boundaries and reference
checks establish the exclusions, not SF2 addresses. No code or data
credit is awarded for these 80 bytes.

## Credit from the original library objects

The release is PsyQ **Runtime Library 4.4** (the SF2 data agent showed 4.3 is a strict
subset and lacks several modules present here). `config/sdk_functions.json` lists 276
library routines (70,304 bytes) with library, module, symbol, retail address, size and
retail SHA-256. `tools/match_sdk.py` (shared design with SF2, `tools/psyq_lib.py` parses
the LIB/OBJ format) reads the 275 archive-backed routines from LIB files supplied outside the
repository (`SF_PSYQ_LIB`, default `../../sdk/4.4/lib`, i.e. `D:\Claude\SF3\sdk\4.4\lib`
next to the worktrees) and places it at its address: non-relocated bytes must equal
retail, relocated words keep their instruction bits, calls between listed routines must
reach their retail addresses; only relocation fields take the linked values from the
image, as a linker would. Nothing from the SDK is committed.

* `tools/matching.py` links the routines while generating the report (the LIB files must
  be present locally) and credits each as a recovered `core/<name>` unit (source path
  `config/sdk_functions.json`) in `main_code` and `sdk_library`.
* CI (`python tools/match_sdk.py --verify`) validates SDK placement and rebuilds SDK-scoped C against the committed hashes. This requires the pinned compiler and assembler only.
* Library routines are never credited as game C: `tools/audit_main_library.py` (CI test
  `tests/test_audit_main_library.py`) fails any MAIN row with a PsyQ name, address or run.
* The complete PsyQ 4.4 export spans for `AddPrim`, `GetTPage`, `TransMatrix`
  and `GetVideoMode` match the packed US executable. Each SDK row credits
  instructions through the return delay slot. The verifier checks the original
  archive and retail zero fill after that boundary and excludes those bytes.
* The 360-byte retail `CdGetDiskType` differs from PsyQ 4.4's `LIBCD/TYPE`.
  Its SDK manifest row points to C adapted from SF2. The build compiles those
  source rows with the pinned project toolchain, checks their whole symbols in
  CI, and compares them directly to the packed executable during local builds.
  Twelve native padding bytes before `memcmp` receive no credit.
* The 989snd sound driver
  (29,420 bytes) follows the game-code reconstruction policy from 2026-12-03.

SDK library data (for example `rsin_tbl`, `SQRT`, `GEnv`, `_spu_*`) lives in
the normal `.rdata/.data/.sdata` ranges and is tracked there (docs/DATA.md).

## MOVIE newer-revision LIBMCRD / LIBCARD routines (SDK C, match-ovl r22)

Five MOVIE C routines and one assembly routine differ from the pinned 4.4 archives
(no byte-identical 4.4 object: the MemCardAccept callback differs from the 4.4 member by one
immediate, `slti 17` against `slti 9`; the MemCardExist callback, `MemCardGetDirentry`,
`_card_format2` and `_card_create2` are restructured or absent). They are rebuilt as SDK C
(`source_functions`, category sdk_library, never game C) from the SF2 project's matched
sources at the same MOVIE offsets, with GCC 2.8.1 (`-mno-split-addresses` except
for `MemCardGetDirentry`) for C:

| Routine | MOVIE offset | Bytes | Module id | Assembler flag |
|---|---|---:|---|---|
| `MemCardExistCallback` | +0x1A08 | 796 | `MOVIE_LIBMCRD_C` | `--gas-reorder` |
| `MemCardAcceptCallback` | +0x1D8C | 680 | `MOVIE_LIBMCRD_C` | `--gas-reorder` |
| `MemCardGetDirentry` | +0x28CC | 604 | `MOVIE_LIBMCRD_C` | `--gas-reorder` |
| `_card_format2` | +0x3880 | 976 | `MOVIE_LIBCARD_C` | `--unaligned-load-delay` |
| `_card_create2` | +0x3C50 | 1,716 | `MOVIE_LIBCARD_C` | `--gas-indexed-loads` |
| `_patch_card_info` | +0x4340 | 68 | `MOVIE_LIBCARD_ASM` | hand-written assembly (`src/asm`) |

The SF2 C keeps the SDK register allocation with register hints and empty asm constraints.
Data symbols use the new `data_bindings` row key: a byte inside a registered module section
binding (`module_id`, `section`, `offset`), or a declared private object of the newer object
(`private` section, `address`, `size`) that must lie outside every registered binding and
outside the overlay code. The MemCardAccept callback's switch table is linked at its retail
`.rdata` address (`rdata_address`/`rdata_sha256`); local verification compares the compiled
table with the retail bytes. The three assembler modes are ports of the SF2 adapter flags. `_patch_card_info` is hand-written
assembly (no frame, `$ra` saved in PATCH `.bss`, BIOS B0:57, FlushCache); source rows may name
`src/asm/*.s` files only with `hand_written_assembly: true`.

Rows marked `"register_pinned": true` (the five MOVIE `MOVIE_LIBMCRD_C` / `MOVIE_LIBCARD_C` reconstructions) keep the original SDK object's register allocation through register hints and empty asm constraints; they are SDK C (register-pinned), not natural C, and stay in the SDK lane outside the game forced-C totals (owner/orchestrator ruling 2026-12-13).

The two callbacks immediately follow `MemCardExist` and `MemCardAccept`,
which materialize their addresses at MOVIE +0x19C4 and +0x1D48. TITLE
and TITLE2 call `MemCardGetDirentry` at +0x2F54/+0x2FF8 and +0x3F0C/+0x3FB0
respectively. The format, create and patch calls are at MOVIE +0x2D88,
+0x2CF0 and +0x3038. Local verification walks all six control-flow graphs,
including the 51 linked switch destinations. The 4,772 bytes of pinned SDK C
and 68 bytes of SDK assembly exclude the 12 zero bytes after `_card_create2`.
