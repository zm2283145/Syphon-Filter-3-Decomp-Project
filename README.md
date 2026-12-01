# Syphon Filter 3 Decomp Project

[![ByteMatch](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=Main%20core%20matched&measure=matched_code_percent)](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)

Early research toward a Syphon Filter 3 PlayStation decompilation. This
repository records disc triage and uses the existing Syphon Filter 1 and 2
research to identify Syphon Filter 3 code. Seventy-nine reconstructed C
routines compile to **6,032 exact bytes** in the USA retail executable. This is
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

## First matching C

The [shared-code report](docs/SHARED_CODE.md) lists seventy-nine routines, addresses,
source provenance, and byte-match evidence across SF1, SF2, and SF3. The
recovered C is under `src/recovered/`, with bounded structure views under
`include/sf3/`. Function names come from the earlier prototype maps; local
variable and structure field names are authored reconstructions.

On Windows with Ubuntu 24.04 WSL, or on Linux with `cpp` and
`binutils-mipsel-linux-gnu` installed, reproduce the pinned PS1 build:

```sh
python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
```

Without a local game executable, `python tools/match_shared.py --verify`
rebuilds and checks all seventy-nine functions against the committed retail code hashes.
Toolchain downloads and build output stay under ignored `local/`.

## ByteMatch tracker

The registered [ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
tracks the USA retail executable's main code as `SCUS_946.40_MAIN`.
[The tracker setup](docs/BYTEMATCH.md) documents the code boundary and CI
report. The current report counts 5,980 exact C bytes across seventy-eight functions
in the 1,029,392-byte core range. One other matched routine is in an overlay
outside this version. Other prototype byte similarities remain research leads.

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
fourteen C bodies and PS1 build support are adapted from the current SF1 decomp,
thirty-one more bodies from SF2, and thirty-four were reconstructed here using the SF2
prototype map. The sibling source commits are recorded in
`config/shared_functions.json`.

## Repository policy

Disc images, game executables, assets, original maps, and generated analysis
stay local. The root `.gitignore` permits only authored source, configuration,
documentation, tests, and tools.
Do not force-add game data.
Confirmed source-only matching rounds are synchronized to remote `main`, not
left on separate published work branches.
