# Retail TITLE2 overlay matches

Sixteen C routines have separate, complete native bodies in the USA retail
`BIN/TITLE2.OVL` file. Shared TITLE functions are linked against their own
TITLE2 addresses. `iSetupMpPlayer` adapts published SF2 C; the two mode-pop
wrappers and four contiguous operation queue functions compile exactly at
distinct physical offsets. `iModifyMpController` and `iTitleRestart` add two
further complete matches. The TITLE2 file SHA-256 is
`e26d0786c2f67950faf0de9055738e155776e2f03697b958023974ac230d0efe`.
The TITLE2 target bodies have the same fixed instructions and branches as
the TITLE counterparts, with changes confined to decoded data addresses and
JAL targets.

| Function | TITLE2 file offset | Exact C bytes | TITLE2 target SHA-256 |
| --- | ---: | ---: | --- |
| `iInitializeSave` | `0x76D0` | 44 | `9bd00aba1cecb934bbe287edf44aa35122c51cf46e7f30cfe3ed8a06e5356a01` |
| `iExecuteLevel` | `0x4C0C` | 64 | `0c648298fbbf1827494209038d1dae2acd4c9e1daab6f6b3f2c3d91dfee1fbd5` |
| `iCardWaitForCompletion` | `0x37C4` | 72 | `19e8b7727ac6c7884f4561fe0e219b323a19318c10c7c645351011e2c9ef7228` |
| `iSetupMpPlayer` (provisional SF3 label) | `0xB0FC` | 72 | `9e5194db0e6f7f0ce8cc435715a8bdfca07ed244a878908ffc186d9f73997aef` |
| `Title2PopModeWrapper_4AC4` (neutral label) | `0x4AC4` | 32 | `09791e45dbb6bbac6dae7899e00007fbba1651167cdaebd8d588d334448af651` |
| `Title2PopModeWrapper_4D10` (neutral label) | `0x4D10` | 32 | `09791e45dbb6bbac6dae7899e00007fbba1651167cdaebd8d588d334448af651` |
| `iOperationPush` | `0x283C` | 108 | `03de40297f998ec98a94560bad83b3680af1e53d464253b333d28d6a396da233` |
| `iOperationPop` | `0x28A8` | 120 | `d6bfba8b07c05f6333028021e24d126fade12a43dbb497e92878dd398c4d1354` |
| `iOperationFlush` | `0x2920` | 60 | `46840f65a38a371656f8ce1f5952354cb5a528d7163192323e1663ca2e31b6e7` |
| `iOperationNext` | `0x295C` | 96 | `edc17e8bd01fe4a327d4b6cd96a4b89a7007a21f0535c37f969c1066e48ff093` |
| `iModifyMpController` | `0xAF0C` | 72 | `128fa7179f1c67ed484125ed793be6f44eafde97404110e552a23ad402696f6c` |
| `iTitleRestart` | `0x29BC` | 156 | `d5ef959f6415cb731f0cfd8f5ae6cc050e920ddbca651ce82098a039cb49db05` |
| `iSetupNamer` | `0x55B4` | 72 | `08a480d130ebfdca50fea17d10455f025151f2491547ec84a782dcd3b9486ead` |
| `iCardWriteFile` | `0x38CC` | 92 | `cf79776a859718a73608af46813685057801b3041294bf92ea3324f7d7c24c14` |
| `iTitleInit` | `0x233C` | 136 | `e9f232d97f8f294a81a30ac1c060b9b6547f38973ae782c7a595d4252d35b2d8` |
| `iRemoveWindows` | `0x1F7C` | 160 | `ce16f653ad33fe3e9dea619411b00992fe5fc6c7ed7c9758f576011f6827d56c` |

The first three authored C files are separately linked with independently
decoded TITLE2 bindings. The `iSetupMpPlayer` body multiplies its input index
by 50 and copies 100 bytes; SF2's published routine indexes 20-byte entries.
The adapted C compiles exactly under the pinned CDK/PSX profiles. These are
**1,388 TITLE2 file bytes** beyond the TITLE file's own matches; the
two overlay files are separate ByteMatch targets. Original source types and
runtime load addresses remain unproven. The physical retail verifier checks
that each complete body occurs at its pinned retail placement. The two
32-byte wrappers are byte-identical but separate function entries; both call
decoded target `0x80152B8C`. Their specific original mode names are not
established by these bodies alone.
The four contiguous operation queue functions add 384 exact TITLE2 bytes;
`docs/TITLE_OPERATION_QUEUE.md` records the block boundaries, data bindings,
internal jump evidence, and cross-build checks.
The controller choice and restart bodies are documented in
`docs/TITLE2_MP_CONTROLLER.md` and `docs/TITLE_RESTART.md`.
The two further TITLE2 matches are documented in `docs/D6_OVERLAY_MATCHES.md`.
The two byte-identical older TITLE matches are documented in
`docs/OLDER_OVERLAY_MATCHES.md`.

```powershell
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
```
