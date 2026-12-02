# ByteMatch tracker setup

The [SF3 project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
is registered with ByteMatch. Its retail version `SCUS_946.40_MAIN` has three
categories: `main_code`, `overlay_code`, and `overlay_data`. The main executable
and six `BIN/*.OVL` targets are identified by pinned SHA-256 values in
`config/bytematch.json` and the [overlay scopes](OVERLAYS.md).

The main-code category covers `0x80010000` through `0x8010B510` (exclusive),
or 1,029,392 retail bytes. Its 295 reconstructed C routines match 28,736 bytes.
The six overlay-code intervals cover 220,888 file bytes; 14 verified overlay
function placements match 660 bytes from C. One 96-byte C body appears in
both retail `MENU.OVL` and `MENU2.OVL` and is counted in each file. The
overlay-data category covers
20,664 file-backed non-code bytes, with no matched source yet. All uncovered
scoped bytes remain in their denominators. Prototype matches are research
evidence and receive no ByteMatch credit.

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

## CI behavior

On pushes and pull requests, `.github/workflows/bytematch.yml` rebuilds the
main and retail overlay C routines, checks report provenance, and runs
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
