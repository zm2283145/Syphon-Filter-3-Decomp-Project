# Retail TITLE cheat and MENU mode start

SF2 commit `1def553` adds natural C for `iTitleCheat` and a longer
`MenuFunction_06848`. SF3 USA retail retains the complete TITLE cheat body
and the store-and-two-calls tail of the SF2 MENU function. SF3's MENU tail is
a separate complete 64-byte function, so it has a neutral authored label.

| SF3 retail function | File and offset | Bytes | Body SHA-256 |
| --- | --- | ---: | --- |
| `iTitleCheat` | `TITLE.OVL` + `0x5B64` | 148 | `59220f948f4d2f6600f1bb25d0f4ea863b483b66ad8b323fc227611793f8299b` |
| `MenuStoreAndBeginMode` | `MENU.OVL` + `0x6A30` | 64 | `963aae97ba5066aa43fc1ea4c4755382479cf1d65611ec878581fcc197c6e8f6` |
| `MenuStoreAndBeginMode` | `MENU2.OVL` + `0x6620` | 64 | `e8df842519ec6164a7f8030673b12d317e8ad91be7150975d219e6837e935885` |

All three complete C bodies rebuild exactly with the pinned PSX GCC 2.7.2
profile and occur uniquely in their respective retail overlays. The TITLE
body changes the SF2 cheat flag mask from `0x18` to the observed SF3 `0x06`.
Its other SF2 differences are data and jump addresses. Two internal J26
instructions pin the inferred SF3 TITLE link address `0x801564B4`; loader
behavior and original SF3 symbol spelling remain unproved.

The MENU function starts at a new prologue and ends at a return delay slot.
Its retail source and saved data words are `0x8014F6B0` and `0x8011747C`,
and its calls target `0x800A6E9C` and `0x801477EC`. MENU2 has the same fixed
body at its own offset, with source word `0x8014F1D8` and second call
`0x801477CC`. The longer SF2 selection logic is absent from these SF3 bodies;
the neutral name describes only the reconstructed 64-byte routines.

The complete fixed bodies occur in the matching TITLE or MENU files of
August, October, NTSC demo, and PAL S demo. The reference verifier pins all
15 complete file and body hashes. Only the three SF3 USA retail placements
receive ByteMatch credit, for **276 exact C bytes**.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title_cheat_menu_store_references.py --analysis-root D:\Claude\SF3\analysis
```
