# Syphon Filter 3 Decomp Project

**100% of the tracked US PlayStation code matches the original game.**
That covers 3,227 function placements in the main executable and overlays
(modules the game loads as needed). **All eligible native units link in
the US and five PAL builds. This is not a bootable game.**

[![US code matched](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=US%20code%20matched&measure=matched_code_percent)][progress]
[![US native data matched](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=US%20native%20data%20matched&measure=matched_data_percent)][progress]
[![US code linked](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=US%20code%20linked&measure=complete_code_percent)][progress]
[![US native data linked](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project.svg?version=SCUS_946.40_MAIN&label=US%20native%20data%20linked&measure=complete_data_percent)][progress]

[View live progress on ByteMatch][progress] · [By source file](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project/SCUS_946.40_MODULES) · [Full retail report](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project/SCUS_946.40_RETAIL) · [Latest US totals](config/progress/SCUS_946.40_MAIN/build.json) · [Regional versions](docs/REGIONAL_VERSIONS.md)

## Reading the progress bars

- **Matched (striped):** a function or data object reproduces the original
  bytes on its own. During that check, other functions can stand in as addresses.
- **Linked (solid):** the whole unit also matches when built together with
  its dependencies at the original addresses. Linked bytes are part of the
  matched total, not extra credit.

The default US report covers 3,222 eligible functions (1,147,004 code bytes)
and 115,430 initialized data bytes, including 144 bytes of
[accepted opaque storage](docs/DATA.md#opaque-us-read-only-span).
All 4,655 units link. Including the inherited `OBJ_SCEN` file, the link
covers 99.74% of tracked code and 98.65% of 117,014 native data bytes.
The [full retail view](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project/SCUS_946.40_RETAIL)
keeps that file and all 19 interpreted scripts (145,916 exact bytes).
Each PAL retail view also keeps 144 unmatched bytes without link credit.

The **By source file** view groups native units into larger tiles. It
counts linked bytes even in a partly linked file, but counts the file as
complete only when every unit links. SDK entries without a source file
stay separate. Use the default view to inspect individual overlay banks.

Every tracked US data byte is now reproduced, including scripts. The
144 opaque bytes match retail, but their original declarations and purpose
are unknown, and they may be padding. The
inherited `OBJ_SCEN` module is present on disc; we have not established
that SF3 runs it. Progress measures tracked code and data, not game assets
or playability.

## Getting started

Browse [recovered code by subsystem](docs/SOURCE_LAYOUT.md), [data](src/data/) and
[headers](include/sf3/). For a first build, use Python 3 on Linux or Windows
with Ubuntu 24.04 in WSL. Install `cpp` and `binutils-mipsel-linux-gnu`
in Linux, then run from the repository root:

```sh
python tools/match_shared.py --verify
python tools/match_data.py --verify
```

These checks use recorded fingerprints. Tool downloads and build products
stay in `local/`. See [the full build workflow](.github/workflows/bytematch.yml)
and [linking and report verification](docs/BYTEMATCH.md#combined-us-links)
for the remaining steps. For direct comparison, supply your own disc and
SDK inputs. Never commit images, game executables, assets, original maps,
libraries or generated binaries.

The primary version is US retail (`SCUS_946.40`). English, French, German,
Italian and Spanish PAL releases have [separate records](docs/REGIONAL_VERSIONS.md).
Their builds run manually; US results do not carry over.

## Research and credits

This project builds on the team's Syphon Filter 1 and 2 work. SF1 supplied
disc inspection and PS1 build support; SF2 supplied the original report
gate and the model for tracking linked units. Both contributed shared
engine code and prototype symbol names. [Source provenance](config/shared_functions.json)
records the origins of individual routines. Some names and structure fields
are reconstructions, not original source names.

[Disc and prototype research](docs/INITIAL_FINDINGS.md) · [Demos](docs/DEMOS.md) ·
[Shared code](docs/SHARED_CODE.md) · [Overlays](docs/OVERLAYS.md) ·
[Level modules](docs/FOG_LEVEL_OVERLAYS.md) · [SDK](docs/SDK.md) ·
[Contributor handoff](docs/COPILOT_HANDOFF.md)

[progress]: https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project?version=SCUS_946.40_MAIN
