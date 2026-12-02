# SF3 retail FOG level overlays

The NTSC-U retail disc has 19 `FOG/*.FOG` level containers. Each begins with a
16-byte header (`0x80000001`, declared logical sector count, two zero words)
and 18 records of 28 bytes at offset `0x10`. A record contains a 20-byte name,
followed by little-endian start sector and sector count. Sector size is 2048
user bytes. The file trailer after the declared logical sectors is `0xCD` fill.

Record 10 in every container is a level overlay. Sixteen records point to
identical `GENERIC.OVL` sector payloads; the other three point to distinct
`AFRICA1.OVL`, `AFRICA2.OVL`, and `JUNGLE3.OVL` payloads. The pinned per-FOG
ISO LBAs, record sectors, sizes, full hashes, and module hashes are in
[`config/level_overlay_scope.json`](../config/level_overlay_scope.json).
Physical raw LBA is FOG ISO LBA plus record start sector. The full sector
payloads include `0xCD` padding; their `meaningful_end` field excludes it.

| Unique module | Retail FOG | Code interval | Code bytes | Post-code before `0xCD` |
| --- | --- | ---: | ---: | --- |
| `GENERIC.OVL` | 16 containers | `[0x28, 0x30)` | 8 | none |
| `AFRICA1.OVL` | `AFRICA1.FOG` | `[0x28, 0x64)` | 60 | 4 zero bytes |
| `AFRICA2.OVL` | `AFRICA2.FOG` | `[0x28, 0x7E8)` | 1,984 | 128 mixed/zero bytes |
| `JUNGLE3.OVL` | `JUNGLE3.FOG` | `[0x40, 0xDD4)` | 3,476 | 108 mixed/zero bytes |

These four unique intervals total **5,528 retail code bytes**. The interval
starts are the first identified MIPS instructions; each interval ends after
its final `jr ra` and delay-slot `nop`. `JUNGLE3.OVL` has 24 bytes between its
40-byte header and first identified instruction. This is a conservative
disassembly-based scope. A loader trace or original section map is still
needed to settle whether the short pre-code and post-code ranges are data,
alignment, or initialized BSS. They have hashes in the manifest but are **not
credited as data**. Nothing here claims a byte-matched C function yet.

Each FOG also carries copied standalone `BIN/MOVIE.OVL`, `MENU.OVL`,
`TITLE.OVL`, `INIT.OVL`, and `TITLE2.OVL` payloads. Their prefixes match the
retail standalone OVL files exactly; the remaining sector bytes are `0xCD`.
Counting these 95 physical copies as new code would duplicate the existing
overlay scope. Record 9 carries a level-specific `.BIN` resource, which has
not been established as executable code and receives no code credit.

SF2 uses the same 28-byte FOG record arrangement and contains named level
overlays (for example `AIRBASE.OVL`). This is a structural comparison, not a
claim that SF2's level-overlay code or runtime addresses match SF3.

## Reproduce and extract locally

```powershell
python tools/verify_level_overlays.py "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin"
python tools/verify_level_overlays.py "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --out local/level_overlays
```

The verifier checks the retail image SHA256, ISO extents, every FOG hash and
record-10 placement, logical sector declarations, `0xCD` trailers, payload
hashes, selected code intervals, and terminal return instructions. Extraction
writes one canonical full-sector payload per unique module to `local/`; no
retail game bytes belong in Git. Existing output files are checked by hash.

ByteMatch now tracks the four unique code intervals as target-only units in
`level_overlay_code` and per-module categories. All 19 FOG placements remain
provenance, with `GENERIC.OVL` counted once in the denominator. The source-only
tracker needs canonical local extracts: run the verifier above with `--out`
before generating a fresh report. The committed report and CI do not contain
game bytes. A level-overlay data scope needs stronger loader or section-map
evidence for the uncertain ranges.
