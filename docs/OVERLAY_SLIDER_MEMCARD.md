# Retail MENU slider and MOVIE memory-card stop

SF2's published C for three routines at commit `3e4a01b` adapts to five
complete SF3 USA retail code placements. The pinned PSX/CDK rebuilds match
every instruction byte. These are separate physical ByteMatch units:

| Function | Retail file and offset | Bytes | Body SHA-256 |
| --- | --- | ---: | --- |
| `iMenuSelectSlider` | `MENU.OVL` + `0x1B8C` | 164 | `64425c15e93b471ae0b8523859cdea49bff20c2a15ab9da2ec640b88ce8eb1b5` |
| `iMenuSelectSlider` | `MENU2.OVL` + `0x1B2C` | 164 | `f19c29e21e2780d28a3318eb12aa75b93472f5ac4a9c06395923f6eaec644a0f` |
| `iMenuDeleteSlider` | `MENU.OVL` + `0x1CB4` | 144 | `356d1eb3b2492d8f8602d9a7166b0ebb9cf7a59758f1563f333b6a3b464ff75a` |
| `iMenuDeleteSlider` | `MENU2.OVL` + `0x1C54` | 144 | `356d1eb3b2492d8f8602d9a7166b0ebb9cf7a59758f1563f333b6a3b464ff75a` |
| `MemCardStop` | `MOVIE.OVL` + `0x1960` | 64 | `37be561bfeb004a9bd4be3f2bf88ea9aaa9f0dbf83dc97093472c4dca081c53a` |

`MemCardStop` is PsyQ `LIBMCRD` library code (relocation-masked equal to the 4.4
object) and is no longer credited as C; its reference-shape notes below are history.
The slider selection bodies differ from SF2 only at two internal J26 fields.
These pin inferred link addresses `0x801484DC` and `0x8014847C` for MENU and
MENU2. The deletion bodies are byte-identical across the two retail files;
their display word is loaded from `0x80122720`, and all four deletion calls
target `0x800129C8`. The MOVIE body waits for its volatile card-sync word at
`0x8014BF70` to clear, then calls `0x800F7A54` and `0x80149D8C`. All
external addresses are decoded from the retail instructions. Original SF3
symbol names and source types remain provisional.

The two slider bodies keep their complete fixed instruction shapes in both
MENU files of August, October, NTSC demo, and PAL S demo. `MemCardStop` keeps
its fixed shape in August and October MOVIE. Their complete file and body
hashes are pinned in the reference verifier. The demos lack this strict
MOVIE body. The other builds are reference evidence only; the five retail
placements contribute **680 exact C bytes**.

```powershell
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_overlays.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_overlay_slider_memcard_references.py --analysis-root D:\Claude\SF3\analysis
```
