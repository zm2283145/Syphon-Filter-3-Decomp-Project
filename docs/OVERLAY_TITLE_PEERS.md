# Retail TITLE overlay matches from SF2

Four published SF2 `TITLE.OVL` C routines and five additional SF3 routines
have unique, complete native bodies in SF3 USA retail `BIN/TITLE.OVL`. The SF3 file SHA-256 is
`3f4f177aa5ac49b280a1347798e7c6e58be56d845356920f05736cb41fe1c2c4`.
Only genuine data-address and JAL fields change between the SF2 and SF3
retail bodies; every fixed instruction and branch remains the same.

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

The adapted natural C compiles with the project's pinned CDK profile to all
420 retail target bytes. `iInitializeChooser` writes 1 to the same mode word
used by `iInitializeSave`; its 20-byte body lies between a preceding return
and the next function entry. Its label follows the SF2 working decomp and is
not established as an original SF3 symbol. Addresses in
`config/overlay_title_peers.json` are
nominal link anchors; the file offsets and hashes identify the retail code.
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
External names and C types are minimum views, and callee C is not credited.
No match for `TITLE2.OVL` is counted here.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title_save_references.py --analysis-root D:\Claude\SF3\analysis
```
