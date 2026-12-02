# Retail TITLE and MENU matches from SF2 d6b2022

Four SF2 published natural C routines have seven complete, independent SF3
USA retail overlay placements. All seven rebuild byte for byte under the
pinned PSX GCC profile. Each physical file and offset has its own tracker
`report_unit`.

| Routine | Retail file + offset | Bytes | Complete body SHA-256 |
| --- | --- | ---: | --- |
| `iSetupNamer` | `TITLE.OVL` + `0x4AE0` | 72 | `c4d16db611f573ad71399eb0e81514afd7aa02b9a940d58c114fc6956a8c50f3` |
| `iSetupNamer` | `TITLE2.OVL` + `0x55B4` | 72 | `08a480d130ebfdca50fea17d10455f025151f2491547ec84a782dcd3b9486ead` |
| `iCardWriteFile` | `TITLE.OVL` + `0x28F8` | 92 | `edfe0569ffb43263c7d648ed4fe4c5d58a714205b42444df7f4986a37b1a1023` |
| `iCardWriteFile` | `TITLE2.OVL` + `0x38CC` | 92 | `cf79776a859718a73608af46813685057801b3041294bf92ea3324f7d7c24c14` |
| `TitleSaveScreen` | `TITLE.OVL` + `0x6428` | 108 | `83edfff7ffbe719e99c5cbf882bdbf026856e8029ba0330363e443bf34be942a` |
| `Menu_iExecuteQuery` | `MENU.OVL` + `0x2370` | 136 | `7c716842345b90cd740ceecf811081046844a0a32d8eaaee985f6e48a5fd5bcb` |
| `Menu_iExecuteQuery` | `MENU2.OVL` + `0x22D8` | 136 | `d98c3b54601d9ca182e3b9e7c27183512332934b08968437e46fbd77cbf475f1` |

`iSetupNamer` copies eight four-byte filename letter entries and clears the
title mode stack depth. `iCardWriteFile` queues card operations or restarts
the title flow. `Menu_iExecuteQuery` saves menu selection, prepares the query,
and invokes its callback according to query mode. These full bodies keep the
same fixed instructions as the SF2 functions; data, call, and internal jump
fields are independently bound from SF3 retail. The internal jumps in the
MENU query and card-write routines support the inferred overlay link base
`0x80150950`; runtime loader behavior remains untraced.

`TitleSaveScreen` differs in two behavioral constants from SF2: SF3 compares
title mode against 16 rather than 15 and sets interface mode 10 rather than
9. The adapted C matches the complete 108-byte SF3 retail TITLE body.
There is no strict corresponding body in retail TITLE2.

August and October contain the same fixed shapes for all seven functions at
their own file offsets. Both demos retain the MENU query body in MENU and
MENU2; their TITLE files do not have strict counterparts to these three
TITLE functions. The reference verifier pins every participating full file
hash and checks all fixed instruction words. Prototype and demo files are
comparison evidence only. The seven retail placements contribute **708
exact C bytes**.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_menu2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_d6_overlay_references.py --analysis-root D:\Claude\SF3\analysis
```
