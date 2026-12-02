# Retail MENU2 exact C credits

The USA retail `BIN/MENU2.OVL` file (37,600 bytes, SHA-256
`c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292`)
has five complete functions rebuilt exactly from the same natural C sources
used for separately verified retail `MENU.OVL` bodies:

| SF2 provisional label | `MENU2.OVL` offset | Exact C bytes | Distinct report unit |
| --- | ---: | ---: | --- |
| `MenuFunction_00458` | `0x430` | 72 | `MENU2_MenuFunction_00458_0430` |
| `MenuFunction_03A6C` | `0x3D14` | 72 | `MENU2_MenuFunction_03A6C_3D14` |
| `MenuFunction_00EEC` | `0x1128` | 64 | `MENU2_MenuFunction_00EEC_1128` |
| `MenuFunction_06F4C` | `0x6CF0` | 44 | `MENU2_MenuFunction_06F4C_6CF0` |
| `MenuFunction_01BCC` | `0x1E00` | 40 | `MENU2_MenuFunction_01BCC_1E00` |

All placements fall inside the separately pinned MENU2 code range
`[0x430, 0x8888)`. The first two complete bodies are byte-identical at their
stated MENU and MENU2 file offsets. The other three are unique to MENU2
among the retail overlays: their complete bodies preserve the MENU instruction
shape, with only data or JAL address fields changed. Rebuilding the natural C
sources using MENU2's pinned bindings yields 292 exact MENU2 code bytes.
Distinct report units use file identity and offset so the two files are
tracked independently. Neither a runtime load address nor original symbol
spelling is inferred.

```powershell
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
```
