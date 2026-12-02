# Retail TITLE operation queue

Four contiguous functions from the SF2 operation queue compile exactly to
SF3 USA retail TITLE and TITLE2 with the pinned PSX profile. The same source
file is linked separately against each retail overlay; every function has a
distinct physical `report_unit`.

| Function | Bytes | TITLE offset | TITLE2 offset |
| --- | ---: | ---: | ---: |
| `iOperationPush` | 108 | `0x189C` | `0x283C` |
| `iOperationPop` | 120 | `0x1908` | `0x28A8` |
| `iOperationFlush` | 60 | `0x1980` | `0x2920` |
| `iOperationNext` | 96 | `0x19BC` | `0x295C` |

Each file contains a complete 384-byte code block: TITLE `[0x189C, 0x1A1C)`
has SHA-256
`8c8186697bc421e4412d32643568e66bcbf8942cc101726701e28ed8932dcce1`;
TITLE2 `[0x283C, 0x29BC)` has SHA-256
`85f474e08f3397f46716523dcefd308e13c4b115c89ed8579a0bba63d9a68dad`.
Both fall within the pinned retail code ranges. `iOperationPush` is
byte-identical in the two retail files; the other bodies differ only at
decoded data addresses or internal J26 targets. SF3's queue data pointer is
read from `0x8015E5F0` in both files. The success/failure callback words are
`0x8015742C`/`0x80157430` in TITLE and
`0x8015CCDC`/`0x8015CCE0` in TITLE2.

The internal jumps in Pop and Next independently imply
`runtime_address = file_offset + 0x80150950` for these loaded overlays.
That mapping permits exact linking of the jumps; the runtime loader has not
been traced. SF2's published C supplies the operation logic and provisional
names, while the SF3 retail bodies determine addresses and physical bounds.

The reference verifier pins all ten TITLE/TITLE2 file hashes. October
retains the complete block in both TITLE files with only address and jump
fields changed. August has a related but differently compiled Push body; the
demos have no strict retail Push shape. Only the eight retail functions
(768 bytes) receive ByteMatch credit.

```powershell
python tools/match_title_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/match_title2_peers.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_title_operation_references.py --analysis-root D:\Claude\SF3\analysis
```
