# Retail matches from older SF2 overlays

Five published SF2 natural C routines rebuild as ten complete SF3 USA
retail functions, with distinct tracker credit for each physical MENU,
MENU2, TITLE, and TITLE2 placement. Four routines match with the pinned PSX
compiler; `iRemoveWindows` matches with the pinned CDK compiler.

| Function | Retail file + offset | Bytes | Body SHA-256 |
| --- | --- | ---: | --- |
| `iMenuChangeSlider` | MENU + `0x1C30` | 132 | `2a25a160add33eb528ec5a324b1b7bc67f77b39eb9b1236eeb42a23b55594e69` |
| `iMenuChangeSlider` | MENU2 + `0x1BD0` | 132 | `2a25a160add33eb528ec5a324b1b7bc67f77b39eb9b1236eeb42a23b55594e69` |
| `MenuFunction_03FB0` | MENU + `0x4304` | 100 | `cdf48a77cacac147380fced5129083ea0f853544fa7f384c682f0d7e691cf34b` |
| `MenuFunction_03FB0` | MENU2 + `0x4244` | 100 | `f13cd59fd2ac387df427433f1a7032a4c139a510cacf7ae509790b0476a84907` |
| `MenuFunction_05004` | MENU + `0x51D0` | 148 | `25345f80d234b67ab1be4ee042bf2416c669010e1511dc065ce2581cf6fe1a9e` |
| `MenuFunction_05004` | MENU2 + `0x4E34` | 148 | `7b277db4087ec40ab6b389057e3acb18d1b922146ba6d7f60bd6b0716f913e8e` |
| `iTitleInit` | TITLE + `0x1314` | 136 | `e9f232d97f8f294a81a30ac1c060b9b6547f38973ae782c7a595d4252d35b2d8` |
| `iTitleInit` | TITLE2 + `0x233C` | 136 | `e9f232d97f8f294a81a30ac1c060b9b6547f38973ae782c7a595d4252d35b2d8` |
| `iRemoveWindows` | TITLE + `0x1018` | 160 | `ce16f653ad33fe3e9dea619411b00992fe5fc6c7ed7c9758f576011f6827d56c` |
| `iRemoveWindows` | TITLE2 + `0x1F7C` | 160 | `ce16f653ad33fe3e9dea619411b00992fe5fc6c7ed7c9758f576011f6827d56c` |

Slider change differs from SF2 only at its two decoded call fields;
the retail MENU copies are identical. The two-record comparison and name
extension routines differ only in data or call addresses. `iTitleInit`
uses a SF3 clear size of `0x1D524` rather than SF2's `0x1F1D4` and is
byte-identical between retail TITLE files. Window removal differs from SF2
only at its data pointer and call fields and is also byte-identical between
retail TITLE files. Original SF3 names and types remain provisional.

The reference verifier pins all participating build file hashes and checks
every fixed instruction. Slider change, candidate comparison, and window
removal retain complete shapes in all four other SF3 builds.
Title initialization retains its shape in August and October. The name
extension routine has a strict counterpart in October and PAL S demo; the
August and NTSC demo files differ in more than address fields. Prototype and
demo files receive no tracker credit. The ten retail placements add
**1,352 exact C bytes**. The 96-byte entry parser at MENU `0x1188` and
MENU2 `0x1168` is already credited as `iMenuSetupTextPointers` in each file;
SF2's `MenuFunction_00F2C` is a provisional offset alias for the same body.

```powershell
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_older_overlay_references.py --analysis-root D:\Claude\SF3\analysis
```
