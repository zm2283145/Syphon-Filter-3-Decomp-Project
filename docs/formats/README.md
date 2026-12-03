# Asset formats - Syphon Filter 3

SF3 (US retail SCUS-94640, single disc) keeps the SF2 formats. This page lists what is
different; everything else links to the SF1 documents (https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats) and the SF2 difference
documents (https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats). SF3 has no symbol map of its own; function names come from the SF2
prototype `SYPHON.MAP`. Assets are not part of ByteMatch tracking. `docs/formats/tools/` is
the same stdlib-only tool set as in the SF1/SF2 repos.

```
python docs/formats/tools/psxdisc.py "Syphon Filter 3 (USA).bin" extract local/assets/sf3
python docs/formats/tools/fog.py local/assets/sf3/FOG/AFGHAN1.FOG -x local/assets/sf3/fogx
python docs/formats/tools/rff.py local/assets/sf3/fogx/AFGHAN1/DLF.RFF -x local/assets/sf3/rffx   # also splits OBJ_*.BNR
```

## Verified unchanged (parsed every block of the extracted levels)
| Format | Evidence |
|---|---|
| FOG header, 28-byte entries ([SF2 FOG.md](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats/FOG.md)) | all FOG/FOG2 files list cleanly |
| HOG, chained SLF.RFF, SBNK/MMID banks ([SF2 SOUND.md](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats/SOUND.md)) | AFGHAN1 SLF: VB HOG + SBNK/MMID HOG + music section |
| DLF.RFF incl. +0x6C/+0x70 BNR HOG ([SF2 RFF.md](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats/RFF.md), [SF2 BNR.md](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats/BNR.md)) | AFGHAN1: 8 `OBJ_*.BNR` (adds `OBJ_FIRE`, `OBJ_FNPC`, `OBJ_VEH`) |
| EMD world sectors ([SF1 EMD.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/EMD.md)) | 198 sectors / 2502 subsectors parse, all indices in range |
| GMD / HMD ([SF1 MODELS.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/MODELS.md)) | perm HOG models, MPLAYER/MINIGAME HMDs |
| HAN / UPR / LWR ([SF1 ANIM.md](https://github.com/zm2283145/Syphon-Filter-Decompilation/blob/main/docs/formats/ANIM.md)) | level HAN HOG and the 166 player anims embedded in the EXE decode exactly |
| VRAM pages / VLF / TIM | unchanged |

## Differences / new files
| Path | Notes |
|---|---|
| `FOG\*.FOG` | 18 members: SF2's 17 + `TITLE2.OVL`; many levels share `GENERIC.OVL` as level overlay |
| `FOG2\ARENA01..20.FOG` | multiplayer arenas moved to their own directory; use `MENU2.OVL` instead of `MENU.OVL` |
| `BIN\MENU2.OVL`, `BIN\TITLE2.OVL` | new code overlays (title/menu split for the extra modes) |
| `MINIGAME\*.HOG` | mini-game characters, same layout as `MPLAYER\<NAME>1.HOG` (`AMODEL.TIM`, `MODEL.HMD`, `MODELX.HMD`; `MODELX` may be empty) |
| `MPTITLE.HOG`, `MPTITLE2.HOG` | multiplayer menu TIMs at the disc root; `MPTITLE2` TIMs carry flags `0x80000009` (bit 31 set - not a Sony flag; meaning unknown) |
| `MOVIE1.HOG` | single movie HOG (Form 2, sector offsets - [SF2 MISC.md](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/main/docs/formats/MISC.md)) |
| `SCENES1.XA`, `TRASH.XA` | standard XA |
| `DUMMY.DAT` | 27 MB disc filler: text "This is a DUMMY ..." then 0xCD bytes |
| `SCUS_946.40` | embeds 5 HOGs like SF2: anims (file 0xB6968), HUD TIMs (0x160F28), effect TIMs (0x17BB38, 118), XLOAD bundle (0x19BCA0), TITLE (0x1B6A50, adds `MINIGAME.TIM`, `SINGLE.TIM`) |

## Coverage
| Format | SF3 |
|---|---|
| containers (FOG/HOG/RFF/BNR) | high |
| textures / models / animations / world | high (unchanged formats, verified by parsing) |
| level tables BIN/DAT | as SF1 (partial) |
| sound (SBNK/MMID) | medium (as SF2) |
| .SS scripts | see agent "data" |
