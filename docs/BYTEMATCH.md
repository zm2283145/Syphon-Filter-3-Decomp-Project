# ByteMatch tracker setup

The [SF3 project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
is registered with ByteMatch. Its planned version is `SCUS_946.40_MAIN`,
covering core code in the USA retail `SCUS_946.40` executable. Overlays and
data are outside this initial version. The executable's SHA-256 is recorded
in `config/bytematch.json`.

The first objdiff report covers `0x80010000` through `0x8010B510`
(exclusive), or 1,029,392 retail bytes. Eleven reconstructed C routines match
704 bytes within that range. A twelfth verified routine (52 bytes) lives in an
overlay and is excluded from this version. Other SF1 and SF2 code intervals
remain research leads and do not count as decompilation progress.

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

On pushes and pull requests, `.github/workflows/bytematch.yml` rebuilds all
shared C routines, checks report provenance, and runs
`python tools/matching.py --verify` against the rebuilt main-code matches.
Only then does CI upload the metadata artifact
`SCUS_946.40_MAIN_report`. The workflow includes no game data or upload
token. ByteMatch accepts history from successful default-branch push runs.

The artifact format and push-run behavior follow the
[official ByteMatch guide](https://bytematch.dev/docs/getting-started).
The README badge uses `matched_code_percent`; it may have no value before
the first report is ingested.

## Updating the report

1. Build authored SF3 C and verify its bytes against the local retail
   executable:

   ```sh
   python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
   ```

2. Generate target-only ELF units for unrecovered code and matched base/target
   ELF units for recovered C. The tool runs objdiff and stages its report:

   ```sh
   python tools/matching.py --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/bytematch.py --ci
   ```

3. Commit the metadata report, build summary, and provenance under
   `config/progress/SCUS_946.40_MAIN/` with the source changes. Confirm the
   ByteMatch site displays the new commit and byte total after the successful
   default-branch run.

The report staging validator checks the target executable hash, code-scope
hash, objdiff totals, unit source paths, and source/provenance digest. It
rejects binary payloads in the report. CI must also reproduce the matching
build before publishing every report, as SF1 does today.
