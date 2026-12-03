# ByteMatch tracker setup

The [SF3 project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
is registered with ByteMatch. Its retail version `SCUS_946.40_MAIN` has a main
code category, aggregate overlay code/data categories, and one category for
each of six standalone overlays and four unique FOG level overlays. The main
executable and standalone `BIN/*.OVL` targets are identified by pinned SHA-256
values in `config/bytematch.json` and the [overlay scopes](OVERLAYS.md). The
[FOG scope](FOG_LEVEL_OVERLAYS.md) pins all 19 retail container placements and
the four unique module payloads.

The main-code category covers `0x80010000` through `0x8010B510` (exclusive),
1,029,392 retail bytes, minus the non-code ranges in
`config/main_code_exclusions.json`: the embedded player-animation HOG archive at
`0x800C6168`-`0x800F2980` (182,296 bytes; see "Main-code exclusions" below), so
the denominator is 847,096 bytes. Its 346 reconstructed C routines match 31,456 bytes.
The six standalone overlay-code intervals cover 220,888 file bytes; 164 verified
overlay function placements match 14,496 bytes from C. Four FOG level overlay
intervals add 5,528 scoped code bytes, including five exact C functions / 288 bytes.
Reused C bodies in distinct
retail overlay files are counted at each verified file placement. The
overlay-data category covers
the standalone overlays' id word, .rdata and .data (20,644 bytes, all rebuilt from C; see
"Standalone overlay data" below) plus the FOG level-module non-code bytes. All uncovered
scoped bytes remain in their denominators. Prototype matches are research
evidence and receive no ByteMatch credit.

The file categories follow the SF1 tracker pattern. Each category shows its
supported code and file-backed data; the aggregate categories show those same
units by code/data type. The FOG level modules have code-only partial scopes.
`GENERIC.OVL` appears in 16 FOG containers but is counted once. Overall totals
count each unique scoped unit once.

| Category | Total code | Exact C code | File-backed data |
| --- | ---: | ---: | ---: |
| `main_code` | 847,096 (was 1,029,392) | 31,456 | 0 |
| `overlays` | 226,416 | 14,784 | 20,664 |
| `overlay_code` | 226,416 | 14,784 | 0 |
| `overlay_data` | 0 | 0 | 20,664 |
| `level_overlay_code` | 5,528 | 288 | 0 |
| `overlay_init` | 64,560 | 4,392 | 2,072 |
| `overlay_menu` | 35,048 | 2,924 | 2,424 |
| `overlay_menu2` | 33,880 | 2,824 | 2,300 |
| `overlay_movie` | 16,960 | 1,056 | 4,992 |
| `overlay_title` | 24,376 | 1,752 | 3,528 |
| `overlay_title2` | 46,064 | 1,548 | 5,348 |
| `overlay_generic` | 8 | 8 | 0 |
| `overlay_africa1` | 60 | 60 | 0 |
| `overlay_africa2` | 1,984 | 32 | 0 |
| `overlay_jungle3` | 3,476 | 188 | 0 |

The PS-X payload begins at `0x80010000`. The SF2 prototype linker map ends
its core `.text` with a 16-byte `FlushCache` function immediately before
`.rdata`. That function's bytes occur once in the SF3 retail executable, at
`0x8010B500`. The following bytes are padding and read-only data, so the
exclusive SF3 core code end is `0x8010B510`. The SHA-256 of this exact range
is in `config/bytematch.json` and is rechecked against the local retail EXE
when generating a report.

Unrecovered code is represented as target-only objdiff units. Their provisional
function boundaries come from direct `JAL` targets within the range, plus
unit boundaries around verified functions. This gives a full byte denominator;
the current function count is an estimate, not a confirmed symbol inventory.

## Standalone overlay data

`config/overlay_data_objects.json` (same format as SF2) records, per standalone
`BIN/*.OVL`, its runtime load address and data sections, and one data object per
section rebuilt from `src/data/overlay/*.c` by `tools/match_overlay_data.py`
(pinned gcc 2.7.2, `-G0`, linked at load address + file offset; CI runs
`--verify` against the tracked fingerprints, locally `--target-exe` also compares
the retail overlay bytes). `tools/overlay_progress.py` partitions each overlay's
reviewed non-code ranges (`config/overlay_data_scope.json`) into these objects
and gaps; a recovered data unit earns `matched_data` only with its exact
compiled bytes.

* Load addresses: INIT `0x8015E978`; MENU, MENU2, MOVIE `0x80146950`; TITLE,
  TITLE2 `0x80150950` (every in-overlay `jal` target lands on a function
  prologue at that base).
* Sections: the overlay id word `[0,4)` (bytes 4-7 are alignment padding before
  the 8-aligned `.rdata`, as in the SF2 prototype maps, and are not counted),
  `.rdata` `[8, code_start)` (INIT has no id word: `[0, code_start)`), `.data`
  `[code_end, last nonzero word)`. The zero tail stays unclassified: without an
  SF3 map, BSS and trailing zero data cannot be separated.
* Objects are split at code references, pointer targets and string literals.
  Names come from the SF2 overlay data (SF2 SYPHON.MAP / SF2 `overlay_data_objects.json`)
  where the SF2 object aligns uniquely with SF3 bytes (pointers compared through
  their targets): `mMapPlayerPointerOffsets`, `mMainLinks`, `controllerAssignments`,
  `mPresetControllerConfiguration`, `mFileHeader`, `LoadLevFileBlock`,
  `mBorderPaletteColors`, `gParticleTextureFnames`, `gBulletTextureFnames`; the
  rest are `D_<address>` placeholders.

| Overlay | id word | .rdata | .data | Total |
| --- | ---: | ---: | ---: | ---: |
| INIT | - | 1,216 | 856 | 2,072 |
| MENU | 4 | 1,136 | 1,280 | 2,420 |
| MENU2 | 4 | 1,064 | 1,228 | 2,296 |
| MOVIE | 4 | 824 | 4,160 | 4,988 |
| TITLE | 4 | 1,368 | 2,152 | 3,524 |
| TITLE2 | 4 | 2,416 | 2,924 | 5,344 |

All 20,644 bytes match (the old 20,664-byte denominator included the 5 x 4
padding bytes after the id words).

The same manifest covers the FOG level modules and the DLF.RFF object modules:

* FOG modules (GENERIC, AFRICA1, AFRICA2, JUNGLE3, ARENA1; runtime base
  `0x80150950` from `config/level_overlay_functions.json`): id word `[0,4)`,
  `.rdata` `[8, code_start)` and `.data` `[code_end, meaningful_end)` (before the
  0xCD sector padding); 688 bytes in 14 objects (`level_overlay_data`; the 5 x 4
  id-word padding bytes leave the denominator as for the BIN overlays).
* OBJ_*.BNR modules with a nonzero tail after their code (GEN 44, INTR 60,
  PARA 72, SCEN 1,584, SNKF 80, SNOW 64, VEH 128 = 2,032 bytes; nominal load
  address 0, as in SF2): data from the code end up to the last nonzero word, in the
  module's own `overlay_obj_*` category (`overlay_data` aggregate). The trailing
  zero suffix stays excluded.

Overlay data in all: 23,364 bytes in 38 objects, all rebuilt from C.

## CI behavior

On pushes and pull requests, `.github/workflows/bytematch.yml` rebuilds the
main, standalone and module-separated FOG overlay C routines, checks report provenance, and runs
`python tools/matching.py --verify` against the rebuilt exact matches.
Only then does CI upload the metadata artifact
`SCUS_946.40_MAIN_report`. The workflow includes no game data or upload
token. ByteMatch accepts history from successful default-branch push runs.

The artifact format and push-run behavior follow the
[official ByteMatch guide](https://bytematch.dev/docs/getting-started).
The README badge uses `matched_code_percent`.

## Updating the report

1. Build authored SF3 C and verify its bytes against the local retail
   executable and overlays:

   ```sh
   python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/match_overlays.py --verify --analysis-root analysis
   python tools/match_init_overlays.py --analysis-root analysis
   python tools/verify_overlay_scope.py --extracted analysis/retail/extracted
   ```

   Local rebuilds can opt in to speed: `SF_MATCH_JOBS=N` builds N source files of
   `match_shared.py` at a time (keep it small on a shared machine), and
   `SF_MATCH_CACHE=1` reuses compiled objects from `local/build/compile_cache`
   keyed by the preprocessed source, every compiler/assembler/linker input and the
   matcher tool bytes. Every function is still linked and compared with its
   committed fingerprint. Both switches are forwarded into WSL; CI does not set them.

   Routines that were hand-written assembly in the original (GTE code, non-ABI
   register interfaces, trapping add/sub, no compiler frame) may be matched as
   assembly sources under `src/asm/` (one routine per file). Their ledger rows carry
   `hand_written_assembly: true` and the per-routine `hand_written_evidence`, take no
   compiler settings, and are assembled with GNU as (`-march=r3000 -mabi=32 -EL
   -no-pad-sections`) and linked/verified like C. They count in `main_code` and are
   also shown on their own in the `main_asm` category, so the C-matched share is
   `main_code` minus `main_asm`.

   For recovered FOG C, verify all 19 original containers and the actual
   main/INIT loading chain, then compile each unique module separately:

   ```powershell
   python tools\match_level_overlays.py --image "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --target-exe "D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40"
   ```

   Both input arguments are required together; omitting both is the
   source-only CI fingerprint rebuild, not fresh original-image proof.

2. Generate target-only ELF units for uncovered code/data and matched
   base/target ELF units for recovered C. The tool runs objdiff and stages
   the report:

   ```sh
   python tools/matching.py --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/bytematch.py --ci
   ```

3. Commit the metadata report, build summary, and provenance under
   `config/progress/SCUS_946.40_MAIN/` with the source changes. Confirm the
   ByteMatch site displays the new commit and byte total after the successful
   default-branch run.

The staging validator checks target and overlay file hashes, scoped-range
hashes, category totals, unit source paths, and source/provenance digests. It
rejects binary payloads in the report. CI reproduces both matching builds
before publishing the metadata artifact.
The raw scope and progress JSON files use enforced LF checkout bytes through
`.gitattributes`; source digests normalize CRLF, but their raw provenance
hashes do not. Do not edit stored hashes to conceal an EOL mismatch.

## Main-code exclusions

`config/main_code_exclusions.json` lists ranges inside the core code range that
are not code; `tools/matching.py` emits no objdiff unit for them and
`bytematch.py` verifies each range's SHA-256 against the retail EXE and
subtracts it from the `main_code` total (the provenance pins the file's hash).

| Range | Bytes | Content | Evidence |
| --- | ---: | --- | --- |
| `0x800C6168`-`0x800F2980` | 182,296 | player-animation HOG (166 blocks, `CLIMBA.HAN` ... `WKRHL2.UPR`, data to `0x800F2964`) + 28 zero bytes | HOG header/block table at `0x800C6168` (`docs/formats/tools/hog.py`); the last game function returns at `0x800C6160` (`jr ra` + delay slot); the SDK starts at `0x800F2980`; no J/JAL target or recovered function inside |

Effect on the percentages (user decision 2026-12-03): the `main_code`
denominator falls from 1,029,392 to 847,096 bytes and the overall code
denominator by the same 182,296 bytes; matched byte counts are unchanged, so
the main-code percentage rises from 31,456 / 1,029,392 = 3.06% to
31,456 / 847,096 = 3.71% at the counts quoted above. These bytes were never
matchable as code. Only this archive is excluded; other data inside `.text`
stays in the denominator unless a further decision moves it.

## Data, SDK and level-script categories

Besides code, the report tracks (see [DATA](DATA.md), [SDK](SDK.md) and
[LEVEL_SCRIPTS](LEVEL_SCRIPTS.md)):

| Category | Content |
| --- | --- |
| `main_data` | MAIN `.rdata` + `.data` + `.sdata`, 93,384 bytes (`main_rdata`, `main_idata`, `main_sdata` split it by section) |
| `level_overlay_data` | non-code bytes of the four unique FOG level modules, 424 bytes |
| `sdk_library` | Sony SDK library code at `0x800F2980`-`0x8010B510`, 101,264 bytes (subset of `main_code`) |
| `level_script` | the 19 FOG `<LEVEL>.SS` script bytecode files, 145,916 bytes |

Data credit comes only from `config/data_objects.json` objects rebuilt by
`tools/match_data.py`; code totals and the `matched_code_percent` badge are
unchanged by the data units.
