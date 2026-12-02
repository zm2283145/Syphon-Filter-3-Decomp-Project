# SF3 decomp pickup

Updated 2026-12-02 after the user's explicit resumption. Work in the currently
assigned isolated SF3 checkout, not another AI's or the original worktree.
`D:\Claude\SF3\AI-Continuation` is the preserved prior continuation checkout.
The remote is `https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project.git`.
Use the Git CLI for GitHub work; push confirmed exact matches to `origin/main`.
The original checkout at `D:\Claude\SF3` has separate unfinished user work.
Do not overwrite or import it without reviewing its state.

**Resumed at the user's request.** This source snapshot completes the preserved
R189 wrappers. Its previous published parent is
`896a1473356b52293d86efa6c7f0a2e65ae1e5c2`; that was a pause/handoff commit
with the same manifest as matching checkpoint
`b725c401c588ee70561976bff92416898074fdd1`, not an additional matching round.
Reconcile actual local and remote Git refs before working; an older D-drive
pickup note or private stash is not evidence of publication.

## Current verified state

- Retail executable: `D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40`.
  Its SHA-256 is pinned in `config/bytematch.json`. Retail disc image:
  `D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin`, pinned in
  `config/level_overlay_scope.json`. Neither binary is committed.
- `config/shared_functions.json` has **327 exact C functions / 30,760 bytes**.
  **326 / 30,708 bytes** lie in the main executable's ByteMatch code scope;
  one 52-byte shared function lies in an overlay.
- The six standalone retail overlays have **164 exact C placements / 14,496
  bytes**. The tracker has **490 exact physical placements / 45,204 bytes**
  overall. Its full code denominator is **1,255,808 bytes**; data scope is
  **20,664 target-only bytes**.
- Six standalone overlay categories and four FOG level-overlay categories
  are in the retail `SCUS_946.40_MAIN` report. `overlays`, `overlay_code`,
  `overlay_data`, and `level_overlay_code` are aggregate views. Overall totals
  count each unique scoped unit once.
- The 19 retail `FOG/*.FOG` containers have four unique level-overlay modules:
  `GENERIC.OVL` 8 code bytes, `AFRICA1.OVL` 60, `AFRICA2.OVL` 1,984, and
  `JUNGLE3.OVL` 3,476. These **5,528 bytes are target-only**. Sixteen
  `GENERIC.OVL` copies and the copied standalone overlays are recorded as
  provenance without duplicate ByteMatch coverage. FOG post-code tails and
  `JUNGLE3` pre-code bytes remain unclassified. Level `.BIN` entries are
  structured resources, with no proven code scope.
- Prototype and demo executables are cross-build references. Reverse and
  track **retail overlays only**; do not award ByteMatch credit to prototype
  or demo overlays.

## Latest shared-engine matches

The last main-code round imported and independently rebuilt `CameraDisplay`
(76 bytes), `EGSHogGetBlockByName` (332), `EGSTextureCreate` (100), and
`LevelGetGameObjectMatrix` (140) from SF1 C, plus `ResetProbTimers` (32),
`CdLastPos` (12), `SpriteFootFxTextureGet` (36), and `NPCDisableGenerator`
(40) from SF2 C. Each complete
function matches SF3 retail and all four supplied other SF3 executables;
the SF2 sourced functions also match SF2 January and retail. Source commits,
addresses, SHA-256 values, and per-build external addresses are pinned in
`config/shared_functions.json`.

Check sibling repositories after every round:

- SF1: `D:\Claude\SF1\SF1-Continuation-0351fc6`
- SF2: `D:\Claude\SF2\AI-Continuation`

Read sibling changes without updating their worktrees; inspect public commits
from the owned checkout or exchange material findings with the coordinated
SF1/SF2 agents. Do not treat a name or a partial instruction
shape as a match: require complete function boundaries, unique attribution
where needed, pinned source provenance, and exact pinned-toolchain builds.

At the last sibling check, SF1 `origin/main` was `4ed5220` and SF2 was
`681a49d`. SF1's three newly published frame callers are already present
as exact SF3 C functions. SF2's `NPCDisableGenerator` is now imported and
verified in both SF2 builds and all five SF3 builds. SF2's newer
`EGSGeometry_ReverseTransformVector` is already tracked in SF3; its
`EGSDisplayNoSort`, `EGSGeometry_ReverseTransformPoint`, and `GameCameraDisplay`
(32 bytes each) are now integrated from the preserved unchanged R189 C.
The earlier full327 build was interrupted, and its isolated receipts did
not establish publication. The resumed batch independently re-grounded all
three before reading C, then verified private and public C in all five SF3
inputs, disc4, January and SF2 retail. The complete327 retail rebuild and
tracker gates retain all324 old rows/C and430 distinct full ELF hashes.
Only96 new main bytes receive credit.

The original local stash `18d707a76f7e251d6eb09c7386e4354b97bc7cd8` and
`local/analysis/round189_*` evidence in the prior continuation remain untouched.
The legitimate transfer is preserved under the active checkout's ignored
`local/analysis/r189-transfer`; all31 payloads were independently hash-verified.
Imported scripts and stale documentation/report patch sections were not run
or blindly applied. Fresh evidence is in `resume-r189-native-proof.json`,
`resume-r189-private-timing.json`, `resume-r189-public-timing.json` and
`resume-r189-finish-result.json`, under `local/analysis`.
`EGSDisplayNoSort`'s late generic hit receives no credit. The reverse-matrix136
provider and `CameraDisplay`76 retain their old canonical credit; only new
wrappers are counted. Authored views/declarations do not establish original
types, layout, formal returns or ABI.

## Reproduce this tracker

Run from the assigned writable checkout. WSL Ubuntu 24.04 provides the
pinned PS1 compilers and MIPS binutils, bootstrapped under ignored `local/`.

```powershell
python tools/verify_level_overlays.py "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --out local/level_overlays
python tools/match_shared.py --verify --target-exe D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40
python tools/matching.py --target-exe D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40
python tools/matching.py --verify
python tools/bytematch.py --ci
python -m unittest discover -s tests -v
```

`matching.py --target-exe` also needs build outputs for all recovered overlay
sources. The full command sequence is in `.github/workflows/bytematch.yml`;
run those overlay matchers first in a fresh checkout. Local extracted BIN
overlays are under `D:\Claude\SF3\analysis\retail\extracted\BIN`. The FOG
verifier extracts one canonical sector payload per unique module to ignored
`local/level_overlays`. It checks all 19 physical placements and exact hashes.
`tools/verify_overlay_scope.py --extracted D:\Claude\SF3\analysis\retail\extracted`
checks the six standalone overlays. The committed ByteMatch report and CI
contain metadata only, never game bytes.

## Continue bounded rounds

1. Begin the retail FOG level overlays with `AFRICA2.OVL` and `JUNGLE3.OVL`.
   Resolve runtime load addresses and identify function boundaries before
   adding C matches. Keep `GENERIC` and copied overlays from being counted
   twice. The manifest and format investigation are in
   `config/level_overlay_scope.json` and `docs/FOG_LEVEL_OVERLAYS.md`.
2. Continue main executable matching from new SF1/SF2 decomp commits. The
   eight earlier published functions and the three resumed wrappers above are
   integrated. Do not replay the old stash or count canonical callees again.
   Search for further complete, distinct bodies; SF1's main decomp agent now
   concentrates on new US retail matches, with regional checking separate.
3. Investigate FOG header and tail ownership before classifying more bytes
   as data. The current partial code scopes deliberately exclude uncertain
   bytes and have no FOG C credit.
4. After any change, rebuild the retail report, run the verification commands,
   commit and push confirmed matches with Git CLI, and check the GitHub
   ByteMatch workflow and live tracker totals.

An older stopped handoff remains in `D:\Claude\SF3\AI-Handoff`; it describes
an earlier checkpoint and should not supersede this document.

Preserve the original user's modified `config/shared_functions.json`,
`include/sf3/recovered.h` and untracked
`src/recovered/sprite_recenter_multi.c` in the original D-drive checkout.
Do not reset, clean, stash, rebase or overwrite either original or other-AI work.
Push only verified source/metadata to the personal-account repository's `main`,
nonforce, after exact originals, pinned-toolchain and report/provenance gates.
Keep sanitized ancestry; never restore unsafe binary-bearing history, publish
private holds/assets/generated binaries or retry held variants by changing
flags/types/tooling. Local receipts and local commits alone are not syncing.
