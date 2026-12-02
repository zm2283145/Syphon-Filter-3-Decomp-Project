# Retail MENU2 exact C credits

The USA retail `BIN/MENU2.OVL` file (37,600 bytes, SHA-256
`c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292`)
has thirty-one complete functions rebuilt exactly from the same natural C sources
used for separately verified retail `MENU.OVL` bodies:

| SF2 provisional label | `MENU2.OVL` offset | Exact C bytes | Distinct report unit |
| --- | ---: | ---: | --- |
| `MenuFunction_00458` | `0x430` | 72 | `MENU2_MenuFunction_00458_0430` |
| `MenuFunction_03A6C` | `0x3D14` | 72 | `MENU2_MenuFunction_03A6C_3D14` |
| `MenuFunction_00EEC` | `0x1128` | 64 | `MENU2_MenuFunction_00EEC_1128` |
| `MenuFunction_06F4C` | `0x6CF0` | 44 | `MENU2_MenuFunction_06F4C_6CF0` |
| `MenuFunction_01BCC` | `0x1E00` | 40 | `MENU2_MenuFunction_01BCC_1E00` |
| `MenuFunction_01D20` | `0x1ED8` | 52 | `MENU2_MenuFunction_01D20_1ED8` |
| `MenuFunction_01634` | `0x1830` | 48 | `MENU2_MenuFunction_01634_1830` |
| `MenuFunction_021D4` | `0x2360` | 64 | `MENU2_MenuFunction_021D4_2360` |
| `MenuFunction_01BF4` | `0x1E28` | 64 | `MENU2_MenuFunction_01BF4_1E28` |
| `MenuFunction_04014` | `0x42A8` | 68 | `MENU2_MenuFunction_04014_42A8` |
| `MenuFunction_030C8` | `0x33D4` | 80 | `MENU2_MenuFunction_030C8_33D4` |
| `MenuFunction_014D4` | `0x16D0` | 92 | `MENU2_MenuFunction_014D4_16D0` |
| `MenuFunction_01F44` | `0x20D0` | 96 | `MENU2_MenuFunction_01F44_20D0` |
| `MenuFunction_00980` | `0xC60` | 96 | `MENU2_MenuFunction_00980_0C60` |
| `MenuTransform_0954` | `0x90C` | 96 | `MENU2_MenuTransform_0954_090C` |
| `MenuTransform_09B4` | `0x96C` | 96 | `MENU2_MenuTransform_09B4_096C` |
| `MenuTransform_0628` | `0x5E0` | 100 | `MENU2_MenuTransform_0628_05E0` |
| `MenuTransform_068C` | `0x644` | 100 | `MENU2_MenuTransform_068C_0644` |
| `MenuTransform_07C0` | `0x778` | 100 | `MENU2_MenuTransform_07C0_0778` |
| `MenuTransform_06F0` | `0x6A8` | 100 | `MENU2_MenuTransform_06F0_06A8` |
| `MenuTransform_0A14` | `0x9CC` | 96 | `MENU2_MenuTransform_0A14_09CC` |
| `MenuTransform_0C44` | `0xBFC` | 100 | `MENU2_MenuTransform_0C44_0BFC` |
| `MenuFunction_00B80` | `0x4A0` | 100 | `MENU2_MenuFunction_00B80_04A0` |
| `iMenuSelectSlider` | `0x1B2C` | 164 | `MENU2_iMenuSelectSlider_1B2C` |
| `iMenuDeleteSlider` | `0x1C54` | 144 | `MENU2_iMenuDeleteSlider_1C54` |
| `MenuStoreAndBeginMode` | `0x6620` | 64 | `MENU2_MenuStoreAndBeginMode_6620` |
| `Menu_iExecuteQuery` | `0x22D8` | 136 | `MENU2_Menu_iExecuteQuery_22D8` |
| `MenuFunction_00F2C` | `0x1168` | 96 | `MENU2_MenuFunction_00F2C_1168` |
| `iMenuChangeSlider` | `0x1BD0` | 132 | `MENU2_iMenuChangeSlider_1BD0` |
| `MenuFunction_03FB0` | `0x4244` | 100 | `MENU2_MenuFunction_03FB0_4244` |
| `MenuFunction_05004` | `0x4E34` | 148 | `MENU2_MenuFunction_05004_4E34` |

All placements fall inside the separately pinned MENU2 code range
`[0x430, 0x8888)`. The `00458`, `03A6C`, `01F44`, `00980`, `0954`, `09B4`,
`0628`, `068C`, `07C0`, `06F0`, `0A14`, `0C44`, `00B80`, `iMenuDeleteSlider`,
`MenuFunction_00F2C`, and `iMenuChangeSlider` complete bodies are byte-identical
at their stated MENU and MENU2 file offsets. The other fifteen
complete bodies are unique to MENU2
among the retail overlays: their complete bodies preserve the MENU instruction
shape, with only data or JAL address fields changed. Rebuilding the natural C
sources using MENU2's pinned bindings yields 2,824 exact MENU2 code bytes.
Distinct report units use file identity and offset so the two files are
tracked independently. The slider selection body's internal J26 pins an
inferred link address; the runtime loader and original SF3 symbol spelling
remain untraced. Cross-build evidence is in `docs/OVERLAY_SLIDER_MEMCARD.md`
and `docs/TITLE_CHEAT_MENU_STORE.md`.
The new query match is documented in `docs/D6_OVERLAY_MATCHES.md`.
The four older SF2 matches are documented in `docs/OLDER_OVERLAY_MATCHES.md`.

```powershell
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
```
