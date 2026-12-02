# Retail TITLE restart in both overlays

The complete 156-byte `iTitleRestart` body immediately follows the matched
operation queue in both SF3 USA retail TITLE overlays:

| File | Offset and interval | Body SHA-256 | Compiled C bytes |
| --- | --- | --- | ---: |
| `BIN/TITLE.OVL` | `0x1A1C`, `[0x1A1C, 0x1AB8)` | `b2fa72f4fcebcb50a0b99581732a8da5df489c2d5cc8a86e3b1893e3d9e69201` | 156 |
| `BIN/TITLE2.OVL` | `0x29BC`, `[0x29BC, 0x2A58)` | `d5ef959f6415cb731f0cfd8f5ae6cc050e920ddbca651ce82098a039cb49db05` | 156 |

Both placements lie inside pinned retail code intervals and have distinct
ByteMatch `report_unit` values. Each complete body is unique among the six
retail overlays. The SF2 published natural C compiles exactly to both SF3
retail bodies after binding SF3's decoded external addresses. The function
flushes pending operations, repeatedly pops title modes while the selected
memory-card bit is set, then clears both card callbacks. Its original SF3
symbol name and source declarations remain provisional.

The bodies contain an internal J26 whose target is function entry + `0x1C`.
That jump pins the inferred link addresses `0x8015236C` in TITLE and
`0x8015330C` in TITLE2. The runtime loader has not been independently traced.
SF3 August and October retain the same complete instruction shape in both
TITLE files, with only data addresses and jump fields changed. The two demos
do not contain the strict 156-byte shape. Only the two USA retail placements
receive matching credit.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title_restart_references.py --analysis-root D:\Claude\SF3\analysis
```
