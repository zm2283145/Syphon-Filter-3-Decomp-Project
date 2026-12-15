# Retail TITLE2 multiplayer controller choice

SF3 USA retail `BIN/TITLE2.OVL` contains a complete 72-byte body at file
`[0xAF0C, 0xAF54)` with SHA-256
`128fa7179f1c67ed484125ed793be6f44eafde97404110e552a23ad402696f6c`.
It lies inside the pinned retail TITLE2 code interval `[0x978, 0xBD68)` and
is unique among the six retail overlays. The pinned PSX GCC 2.7.2 build of
the `title2_modify_mp_controller` unit in `src/overlays/title2.c` reproduces all 72 bytes.

SF2's published `iModifyMpController` source provides the provisional name
and natural C. The complete SF2 and SF3 bodies have identical instructions
except for three relocation words: the current-item global address and the
controller-programming callee. SF3 retail resolves these to `0x8015CCD4`
and `0x8015C0DC`. The function only programs a mask when the selected item
equals eight. Choice one maps to `0x2000`; other choices map to `0x8000`.

The same full control-flow body occurs in four SF3 reference builds. Their
file and body hashes are pinned in the verifier; they receive no retail
matching credit.

| Build | TITLE2 file offset | Current-item address | Callee address |
| --- | ---: | ---: | ---: |
| USA retail | `0xAF0C` | `0x8015CCD4` | `0x8015C0DC` |
| August prototype | `0xAFE4` | `0x8015EF4C` | `0x8015E354` |
| October prototype | `0xAEEC` | `0x8015CDDC` | `0x8015C1E4` |
| NTSC demo | `0x7D2C` | `0x8015A008` | `0x8015992C` |
| PAL S demo | `0x7C98` | `0x80157E80` | `0x801577A0` |

The SF1 `overlay_movie.c` addition at origin/main `622fe0a` publishes five
MOVIE functions; SF3 already tracks exact retail matches for all five.
That source adds no new SF3 bytes in this round.

```powershell
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title2_mp_controller_references.py --analysis-root D:\Claude\SF3\analysis
```
