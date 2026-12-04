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
| FOG header, 28-byte entries ([FOG.md](FOG.md)) | all FOG/FOG2 files list cleanly |
| HOG, chained SLF.RFF, SBNK/MMID banks ([SOUND.md](SOUND.md)) | AFGHAN1 SLF: VB HOG + SBNK/MMID HOG + music section |
| DLF.RFF incl. +0x6C/+0x70 BNR HOG ([RFF.md](RFF.md), [BNR.md](BNR.md)) | AFGHAN1: 8 `OBJ_*.BNR` (adds `OBJ_FIRE`, `OBJ_FNPC`, `OBJ_VEH`) |
| EMD world sectors ([EMD.md](EMD.md)) | 198 sectors / 2502 subsectors parse, all indices in range |
| GMD / HMD ([MODELS.md](MODELS.md)) | perm HOG models, MPLAYER/MINIGAME HMDs |
| HAN / UPR / LWR ([ANIM.md](ANIM.md)) | level HAN HOG and the 166 player anims embedded in the EXE decode exactly |
| VRAM pages / VLF / TIM | unchanged |

## Differences / new files
| Path | Notes |
|---|---|
| `FOG\*.FOG` | 18 members: SF2's 17 + `TITLE2.OVL`; many levels share `GENERIC.OVL` as level overlay |
| `FOG2\ARENA01..20.FOG` | multiplayer arenas moved to their own directory; use `MENU2.OVL` instead of `MENU.OVL` |
| `BIN\MENU2.OVL`, `BIN\TITLE2.OVL` | new code overlays (title/menu split for the extra modes) |
| `MINIGAME\*.HOG` | mini-game characters, same layout as `MPLAYER\<NAME>1.HOG` (`AMODEL.TIM`, `MODEL.HMD`, `MODELX.HMD`; `MODELX` may be empty) |
| `MPTITLE.HOG`, `MPTITLE2.HOG` | multiplayer menu TIMs at the disc root; `MPTITLE2` TIMs carry flags `0x80000009` (arena pictures) or `0x84000009` (`MG*` character pictures): bits 31 / 26 are not Sony flags and the libgs/libgpu loaders only read bits 0-3; everything else is a standard 8-bit TIM (all 33 convert with `tim.py`). No code testing those bits was found in `TITLE2.OVL` (the only module naming `MPTITLE2`) or the EXE - most likely a converter-tool marker |
| `MOVIE1.HOG` | single movie HOG (Form 2, sector offsets - [MISC.md](MISC.md)) |
| `SCENES1.XA`, `TRASH.XA` | standard XA |
| `DUMMY.DAT` | 27 MB disc filler: text "This is a DUMMY ..." then 0xCD bytes |
| `SCUS_946.40` | embeds 5 HOGs like SF2: anims (file 0xB6968), HUD TIMs (0x160F28), effect TIMs (0x17BB38, 118), XLOAD bundle (0x19BCA0), TITLE (0x1B6A50, adds `MINIGAME.TIM`, `SINGLE.TIM`) |

## One-command extraction
```
python docs/formats/tools/extract_all.py "Syphon Filter 3 (USA).bin" -o local/export [--levels A,B] [--all-anims]
```
Detects the game from the executable, unpacks the disc, every FOG / RFF / HOG, and writes an
organised tree: `common/png` (all TIMs, including the HOGs embedded in the executable),
`common/sound`, and per level `world.gltf` (textured), `models/*.gltf`, `characters/*.gltf`
(skinned; the player with every animation), `sound/<bank>/*.wav`, `music/*.mid`, `png/menu`,
`level.json` (and SF1 `mission.json`), plus `mplayer/` characters for SF2/SF3.
Each step is logged to `extract_log.txt`; a failing step is logged and skipped. STR movies and
XA audio stay in `disc/` (standard Sony formats). Checked on the extracted retail discs (LONDON1: world 28 987 triangles / 50 textures, 43 objects, 8 characters (incl. NPC.HOG), banks, MIDI, level.json; 14 MPLAYER / MINIGAME characters).
Give an already extracted disc folder instead of the image to skip the ISO step. Output goes
only to `-o` - keep it in an ignored folder such as `local/`.

## Coverage

All documents in this directory are standalone (SF3-verified). "Extractor-ready" = the layout
is known well enough to convert the data offline and a tool in `docs/formats/tools/` does it
(or the format is a Sony standard).

| Format | Doc | SF3 confidence | Extractor-ready | Tool |
|---|---|---|---|---|
| FOG container | [FOG.md](FOG.md) | high | yes | `fog.py` |
| HOG archive (also embedded in the EXE: `hog.py --scan`) | [HOG.md](HOG.md) | high | yes | `hog.py` |
| SLF / VLF / DLF images (+ BNR HOG) | [RFF.md](RFF.md) | high | yes | `rff.py` |
| BNR object-code modules | [BNR.md](BNR.md) | high (container); payload is MIPS code | yes (split) | `rff.py -x` |
| VRAM pages / TIM | [VRAM.md](VRAM.md), [TIM.md](TIM.md) | high | yes | `vram.py`, `tim.py` |
| EMD world sectors / object EMDs | [EMD.md](EMD.md) | high | yes: textured glTF / OBJ+MTL (per-sector VRAM pages, vertex colours) | `gltf.py`, `models.py` |
| GMD / HMD models (levels, MPLAYER, NPC.HOG, MINIGAME) | [MODELS.md](MODELS.md) | high (skeleton resolved) | yes: skinned glTF + skeleton + textures; GMD / object EMD glTF | `gltf.py`, `models.py` |
| HAN / UPR / LWR animations (incl. EXE-embedded HOG) | [ANIM.md](ANIM.md) | high | yes: glTF animations on the HMD skeleton | `gltf.py`, `anim.py` |
| Level BIN / DAT (+ DAT section stream: briefing, objectives, use/lock/object/NPC strings, sounds, movies) | [LEVEL.md](LEVEL.md) | high (object parameter words medium) | yes (JSON) | `level.py` |
| SBNK / MMID sound banks, VB | [SOUND.md](SOUND.md) | high (a few header words open) | yes: WAV per sample (loops, unity note) + JSON sounds/programs/tones, MIDI per stream | `rff.py` (split), `sound.py` |
| MOVIE*.HOG (STR) | [MISC.md](MISC.md) | high | yes (sector offsets) | `psxdisc.py` |
| DISK*.INF / GLOBAL.DAT tables | [MISC.md](MISC.md) | high (weapon ammo / damage / rate / noise / flash fields traced; a few flags open) | yes (JSON, incl. weapon table and bitfields) | `extract_all.py` | one-command extraction of a whole disc (see above) |
| `ovltext.py` | SF1 briefings / objectives from the level-spec overlays (SF1 only) |
| `level.py` |
| Text / fonts | [TEXT.md](TEXT.md) | medium | yes | `hog.py`, `tim.py` |
| `.SS` level scripts | [../LEVEL_SCRIPTS.md](../LEVEL_SCRIPTS.md) (data agent) | - | see that doc | - |
| STR / XA | - | Sony standard | yes | - |