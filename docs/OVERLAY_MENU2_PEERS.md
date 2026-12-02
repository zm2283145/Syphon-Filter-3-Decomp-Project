# Retail MENU2 duplicate-body credits

The USA retail `BIN/MENU2.OVL` file (37,600 bytes, SHA-256
`c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292`)
has two complete functions byte-identical to separately verified retail
`MENU.OVL` bodies:

| SF2 provisional label | `MENU2.OVL` offset | Exact C bytes | Distinct report unit |
| --- | ---: | ---: | --- |
| `MenuFunction_00458` | `0x430` | 72 | `MENU2_MenuFunction_00458_0430` |
| `MenuFunction_03A6C` | `0x3D14` | 72 | `MENU2_MenuFunction_03A6C_3D14` |

Both placements fall inside the separately pinned MENU2 code range
`[0x430, 0x8888)`. The complete bodies occur only at their stated MENU and
MENU2 file offsets among the six retail overlays. Rebuilding the same
natural C source for this separate physical file yields 144 additional exact
MENU2 code bytes. The report units use the file identity and offset so the
two files are tracked independently; neither a runtime load address nor
original symbol spelling is inferred.

```powershell
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
```
