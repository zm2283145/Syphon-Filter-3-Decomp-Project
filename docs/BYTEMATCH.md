# ByteMatch tracker setup

The [SF3 project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
is registered with ByteMatch. Its planned version is `SCUS_946.40_MAIN`,
covering core code in the USA retail `SCUS_946.40` executable. Overlays and
data are outside this initial version. The executable's SHA-256 is recorded
in `config/bytematch.json`.

Twelve shared C routines now compile to 756 exact SF3 retail bytes and are
rechecked in CI. There is still no full main-code scope or objdiff report.
Other SF1 and SF2 code intervals found in SF3 remain research leads and must
not be reported as decompilation progress.

## CI behavior

On pushes and pull requests, `.github/workflows/bytematch.yml` rebuilds the
twelve shared functions and runs `python tools/bytematch.py --ci`. It checks for
a staged, genuine objdiff
`report.json` and matching provenance. While no report exists, the check
succeeds with `ready=false` and uploads nothing. When a validated report
is present, CI uploads only the metadata artifact
`SCUS_946.40_MAIN_report`. The workflow includes no game data or upload
token. Before any report can be uploaded, CI runs the same PS1 matching
rebuild and verification command used in SF1. That command must be supplied
with the first matching build; a staged report alone cannot pass the upload
step. ByteMatch accepts history from successful default-branch push runs.

The artifact format and push-run behavior follow the
[official ByteMatch guide](https://bytematch.dev/docs/getting-started).
The README badge uses `matched_code_percent`; it may have no value before
the first report is ingested.

## Enabling a genuine report

1. Establish the retail main-code start and exclusive end from executable
   evidence. Hash that exact range and set `code_start`,
   `code_end_exclusive`, and `code_sha256` in `config/bytematch.json`.
2. Build authored SF3 C for the PlayStation and create objdiff base and
   target objects for the scoped code. Keep unrecovered code in the scoped
   denominator. Implement `tools/matching.py --verify` to rebuild and
   independently check the report in CI. Set `matching_build_ready` to
   `true` only after this command and the report can be verified.
3. Generate a local objdiff report and stage it using the retail executable
   kept outside Git:

   ```sh
   python tools/bytematch.py --stage-report local/build/objdiff/report.json --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/bytematch.py --ci
   ```

4. Commit the metadata report and provenance under
   `config/progress/SCUS_946.40_MAIN/` with the source and build changes.
   Confirm the ByteMatch site displays the new commit and byte total after
   the successful default-branch run.

The report staging validator checks the target executable hash, code-scope
hash, objdiff totals, unit source paths, and source/provenance digest. It
rejects binary payloads in the report. CI must also reproduce the matching
build before publishing its first report, as SF1 does today.
