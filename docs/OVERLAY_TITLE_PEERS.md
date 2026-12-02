# Retail TITLE overlay matches from SF2

Twenty C routines adapted from SF2 or reconstructed for SF3 have complete
native bodies in SF3 USA retail `BIN/TITLE.OVL`. The SF3 file SHA-256 is
`3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4`.
Most preserve SF2's fixed instructions and branches after SF3 address
binding; a few require explicitly documented SF3 constant changes.

| Function | SF3 retail file offset | Exact C bytes | SF3 target SHA-256 |
| --- | ---: | ---: | --- |
| `iInitializeSave` | `0x4E68` | 44 | `7a225fa02ad0a6fc84184d6cc0fb6fb02cee88f98c7ddc4152391355bc3da730` |
| `iStartFirstLevel` | `0x385C` | 44 | `a84876d9de342b2500c79a5ea7d10b51a484b79066946692b8b94ab80b6d3e52` |
| `iExecuteLevel` | `0x3FE8` | 64 | `c34cb1a0a1fc3d10512e778bddabb6b05b4400c2690889c0cf8538ae186bc6b5` |
| `iCardWaitForCompletion` | `0x27F0` | 72 | `5971f44d6db1cf1945262c15028fb952680180c44b718967f0b11c85c70b6bc2` |
| `iInitializeChooser` (provisional SF3 label) | `0x4F0C` | 20 | `0c93387fd670b00e6dd91516f5bfc056f204964cf14223ea44365bda2f18efb8` |
| `TitlePopModeWrapper_3EA0` (neutral label) | `0x3EA0` | 32 | `09f1a0dff9027dbb613901f2cd158da5e6c2b52b235d1ae2e734a17bf3c39493` |
| `iUpdateIntro` (provisional SF3 label) | `0x531C` | 44 | `8fd6bb1f5e18559639b5699007f08cfc6db8e7b3ff03d02e90c86aaaf25d7d59` |
| `iUpdateDemo` (provisional SF3 label) | `0x5564` | 44 | `b3f9daa2e93530fc1508995c615ca19ea59e6a871adca1aa11c65db5c00ccb78` |
| `iSaveGameComplete` (provisional SF3 label) | `0x25E0` | 56 | `98fce63c88df31b8746c287b9b0466ec041d0567d95d9691d05296b25cf8fc1b` |
| `iOperationPush` | `0x189C` | 108 | `03de40297f998ec98a94560bad83b3680af1e53d464253b333d28d6a396da233` |
| `iOperationPop` | `0x1908` | 120 | `80c2279fc402daaf70adf797408a396e42dd3fcecf29175c45ef6dc579dcb89f` |
| `iOperationFlush` | `0x1980` | 60 | `66a2b33bc903e57987495a9f49afc3a7dfcb47ef4b6bdc4da1a8f4742bf7cda3` |
| `iOperationNext` | `0x19BC` | 96 | `c6654e54fe051d8047f8db42d0534a4ed02fa55b5a083ad71e72b5adf3f7e1e4` |
| `iTitleRestart` | `0x1A1C` | 156 | `b2fa72f4fcebcb50a0b99581732a8da5df489c2d5cc8a86e3b1893e3d9e69201` |
| `iTitleCheat` | `0x5B64` | 148 | `59220f948f4d2f6600f1bb25d0f4ea863b483b66ad8b323fc227611793f8299b` |
| `iSetupNamer` | `0x4AE0` | 72 | `c4d16db611f573ad71399eb0e81514afd7aa02b9a940d58c114fc6956a8c50f3` |
| `iCardWriteFile` | `0x28F8` | 92 | `edfe0569ffb43263c7d648ed4fe4c5d58a714205b42444df7f4986a37b1a1023` |
| `TitleSaveScreen` | `0x6428` | 108 | `83edfff7ffbe719e99c5cbf882bdbf026856e8029ba0330363e443bf34be942a` |
| `iTitleInit` | `0x1314` | 136 | `e9f232d97f8f294a81a30ac1c060b9b6547f38973ae782c7a595d4252d35b2d8` |
| `iRemoveWindows` | `0x1018` | 160 | `ce16f653ad33fe3e9dea619411b00992fe5fc6c7ed7c9758f576011f6827d56c` |

The adapted natural C compiles with the project's pinned CDK/PSX profiles to all
1,676 retail target bytes. `iInitializeChooser` writes 1 to the same mode word
used by `iInitializeSave`; its 20-byte body lies between a preceding return
and the next function entry. Its label follows the SF2 working decomp and is
not established as an original SF3 symbol. Addresses in
`config/overlay_title_peers.json` are nominal link anchors unless marked as
inferred from internal jumps; the file offsets and hashes identify the retail code.
The 32-byte wrapper calls the decoded target `0x80151B64`. Its neutral label
avoids assigning one of several SF2 title mode names without caller proof.
The two update routines each test the previously pinned `movieOpenFlag` at
`0x8014AF10`; if zero, they call decoded targets `0x8015450C` and
`0x80151B64`, respectively. Their fixed instructions match the SF2 title
update shape. Their SF2 labels are plausible by callee and order but remain
provisional for SF3.
`iSaveGameComplete` follows the SF2 working 56-byte C routine: it verifies
file buffers, then calls the mode pop and cheat save functions on success.
The SF3 retail body differs from SF2 only at its three JAL targets. August
and October TITLE preserve the complete fixed body at their own offsets,
while neither demo nor any TITLE2 has this strict body shape. The separate
reference verifier checks all ten file hashes and those occurrences; only
retail TITLE receives tracking credit.
The four contiguous operation queue functions add 384 exact TITLE bytes.
Their source, data bindings, internal jump evidence, and cross-build
comparison are recorded in `docs/TITLE_OPERATION_QUEUE.md`.
The following 156-byte `iTitleRestart` body is documented in
`docs/TITLE_RESTART.md` and also matches the separate retail TITLE2 file.
The 148-byte `iTitleCheat` body is documented in
`docs/TITLE_CHEAT_MENU_STORE.md`; SF3's cheat mask differs from SF2's.
The three further SF2 leads and their distinct retail TITLE/TITLE2 placements
are documented in `docs/D6_OVERLAY_MATCHES.md`.
The two older TITLE functions are documented in `docs/OLDER_OVERLAY_MATCHES.md`.
External names and C types are minimum views, and callee C is not credited.
No match for `TITLE2.OVL` is counted here.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title_save_references.py --analysis-root D:\Claude\SF3\analysis
```
