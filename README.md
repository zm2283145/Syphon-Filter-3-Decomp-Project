# Syphon Filter 3 Decomp Project

[![ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=Retail%20code%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)

Early research toward a Syphon Filter 3 PlayStation decompilation. This
repository records disc triage and uses the existing Syphon Filter 1 and 2
research to identify Syphon Filter 3 code. The 451 reconstructed C
routines account for **45,452 exact retail code bytes** across the executable
and its overlays. This is
an incremental matching build, not a bootable game or a completion percentage.

## Initial findings

- The supplied August 2001 PAL prototype contains 30 distinct project source
  path strings in its main executable. These are useful for identifying original
  modules, but are not source files or a function symbol table.
- No named `.MAP` or `.SYM` file was found on either supplied SF3 prototype disc.
  The disc and raw-image scans found no obvious embedded ELF or debug section.
- Exact code intervals from named SF1 and SF2 prototype linker maps occur in all
  three SF3 executables. The SF2 map offers more initial matches than the SF1 map.
- The October review prototype is much closer to USA retail than the August
  prototype in executable size; all three require separate analysis.

See [the initial investigation](docs/INITIAL_FINDINGS.md) for input hashes,
methods, counts, examples, and limits.
The [demo investigation](docs/DEMOS.md) covers the two supplied playable demos.
The [AI pickup handoff](docs/AI_HANDOFF.md) records the latest verified state
and the next executable and overlay tasks.

## First matching C

The [shared-code report](docs/SHARED_CODE.md) lists 329 reconstructed routines,
and the [retail overlay reports](docs/OVERLAYS.md) record 119 more. The
[FOG level overlay report](docs/FOG_LEVEL_OVERLAYS.md) adds three authored routines.
The reports provide addresses,
source provenance, and byte-match evidence across SF1, SF2, and SF3. The
recovered C is under `src/recovered/`, with bounded structure views under
`include/sf3/`. Mapped function names come from the earlier prototype maps;
FOG function labels, local variables and structure fields are authored views.

On Windows with Ubuntu 24.04 WSL, or on Linux with `cpp` and
`binutils-mipsel-linux-gnu` installed, reproduce the pinned PS1 build:

```sh
python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
python tools/match_overlays.py --verify --analysis-root analysis
python tools/match_init_overlays.py --analysis-root analysis
```

Without a local game executable, the same commands without `--target-exe` and
`--analysis-root` rebuild and check the C against committed retail fingerprints.
Toolchain downloads and build output stay under ignored `local/`.

## ByteMatch tracker

The registered [ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
tracks the USA retail main executable, six standalone overlays, and four
unique FOG level overlay modules as `SCUS_946.40_MAIN`.
[The tracker setup](docs/BYTEMATCH.md) documents per-file overlay categories and CI.
The main-code category counts 30,856 exact C bytes across 328 functions in
1,029,392 bytes. Overlay code counts 14,596 exact C bytes in 226,416 scoped bytes;
FOG level overlays contribute 100 matched bytes in their 5,528-byte partial scope. Overlay
data tracks 20,664 file-backed non-code bytes with zero matched source bytes.
Prototype byte similarities remain research leads.

## Reproduce the local research

Python 3 and the standard library are sufficient. Supply your own extracted
BIN/CUE images and run `tools/inspect_psx_disc.py` on each BIN:

```sh
python tools/inspect_psx_disc.py "path/to/Syphon Filter 3 (USA).bin" --out analysis/retail
python tools/inspect_psx_disc.py "path/to/August prototype.bin" --out analysis/august
python tools/inspect_psx_disc.py "path/to/October prototype.bin" --out analysis/october
```

To compare named code from an SF1 or SF2 prototype map with an extracted SF3
PS-X executable:

```sh
python tools/compare_mapped_code.py \
  --map "path/to/SYPHON.MAP" \
  --source-exe "path/to/SF2-prototype-executable" \
  --target-exe "analysis/retail/extracted/SCUS_946.40"
```

The disc inspection tool is carried over from the sibling SF1 research project.
The ByteMatch report gate is adapted from the sibling SF2 project. The code
comparison tool and initial report are specific to the SF3 start. In total,
27 C bodies and PS1 build support are adapted from the SF1 decomp, 167 more
bodies from SF2, including `EGSDisplayFlushCamera`72 and
`EGSDisplayGetHMDSector`76,
and 102 were reconstructed here from original maps or actual
SF3 code. The sibling source commits are recorded in
`config/shared_functions.json`.

## Repository policy

Disc images, game executables, assets, original maps, and generated analysis
stay local. The root `.gitignore` permits only authored source, configuration,
documentation, tests, and tools.
Do not force-add game data.
Confirmed source-only matching rounds are synchronized to remote `main`, not
left on separate published work branches.
