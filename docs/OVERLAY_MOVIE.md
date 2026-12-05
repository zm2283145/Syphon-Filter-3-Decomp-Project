# Retail MOVIE overlay: first exact C and data partition

> **Library code removed from authored-C credit.** A relocation-masked comparison
> against the pinned PsyQ 4.4 LIB objects shows 24 credited MOVIE routines (1,412 bytes)
> are Sony library code, not game C. Their rows and sources are removed; overlays have no
> separate SDK view yet, so these bytes are currently unmatched. The routines below that
> are marked SDK remain documented as history only. See
> [COPILOT_HANDOFF.md](COPILOT_HANDOFF.md#movie-psyq-library-routines-removed-from-authored-c-credit).

The USA retail disc contains `BIN/MOVIE.OVL` (23,024 bytes; SHA-256
`6efbb6baaefadb8aec9553df10dc1f3189a79585c099f108ea3a5850cbd3161c`).
Its identity for matching is the filename and file offset. A nominal RAM
address used to link independent C is not a verified runtime load address.

The SF2 December 1999 `SYPHON.MAP` names the complete `DecDCTBufSize` body;
SF2's published retail source supplies its natural C form. SF3 retail has
the same complete 12-byte `LHU V0, 0(A0); JR RA; NOP` body at file offset
`0x1424`, once among its six overlay files. The pinned CDK compiler rebuilds
`src/recovered/movie_overlay.c` to all 12 target bytes. The target slice hash
is `6e858a1dcb7a2a22e0fb2bc4f8208f80ac219e47cce678ed91fbfb091f09a528`.
SF2's prototype map also names `MovieSetStreamBufferNumSectors`, and SF2
retail provides its natural C. The SF3 retail `MOVIE.OVL` function at
`[0xD00, 0xD10)` stores the input count to the independently decoded address
`0x8014AF04` and returns zero. Only its LUI/SW address fields differ from
SF2 retail. The pinned CDK compiler rebuilds the complete 16-byte SF3 body,
SHA-256 `73723b51350b50414da63917a2c9d67f4f02abd9a6fd2e9faa4168694f0af077`.
The field's data owner and overlay runtime load address remain unproven.
SF2's mapped `MovieResync` is a complete 32-byte wrapper directly before
`MovieRewind`. SF2 retail and SF3 retail preserve that boundary at
`[0xF58, 0xF78)`; only the genuine JAL target differs. The SF3 call target is
`0x801029A0`. Independent C rebuilds all 32 bytes exactly, SHA-256
`5de5d461d8ddf97f9787cfb027925e0bfc401b85947f33e6d8dafe8e524a00ae`.
Its authored callee name is descriptive, and no callee C credit is inferred.
The mapped SF2 `DecDCTout` and `DecDCToutCallback` wrappers are contiguous at
SF3 retail offsets `[0x14AC, 0x14CC)` and `[0x14CC, 0x14F0)`. The complete
SF2 retail and SF3 retail bodies share their native control flow and differ
only at their JAL fields. The SF3 callees decode to `0x80147FC0` and
`0x800F79F0` respectively. One natural C module rebuilds both complete
functions exactly (32 and 36 bytes) using the existing CDK profile; these
callee descriptions do not claim original source names or callee C credit.
The mapped `MovieClose` has a complete 92-byte retail SF3 body at
`[0x1390, 0x13EC)` and one following alignment NOP. It checks a byte flag,
calls five decoded targets, clears that flag, and returns zero. The natural C
body compiles exactly with the project's pinned PSX profile. The same C
under the pinned CDK profile was 88 bytes because it scheduled one address
setup into a call delay slot; the PSX profile reproduces the original NOP.
The global and callee names in the C are descriptive minimum views.
The 124-byte `DecDCTin` at `[0x1430, 0x14AC)` updates two flags in the input
header and passes its low halfword to a decoded callee. Its two internal J26
targets independently map file offsets `0x1460` and `0x148C` to runtime
addresses using the same inferred additive base `0x80146950`; the linked
entry is therefore `0x80147D80`. This inference is checked by the complete
CDK rebuild and does not replace a loader trace. The entire body matches,
SHA-256 `fb4e784ae8ca88ff1a1fb4cdd864aef7cbc798b490bd7927836082f094921d7b`.
The authored header view and callee prototype are minimum C representations.
`MovieRewind` at `[0xF78, 0x1010)` is a complete 152-byte routine. It checks
the open flag, resets five byte flags, starts the stream again, then either
clears the decoder on failure or finishes the rewind on success. Its internal
J26s to the common epilogue corroborate the same inferred MOVIE address base.
Natural C with the success branch written first compiles exactly under the
pinned PSX profile; the data and callee names are descriptive views. The full
body SHA-256 is `4b7937c2247ffea01c471965888ed6701bf00bb3d54ef7b9679b6ddd6a98dc36`.
The newer SF2 retail overlay source adds ten further SF3 retail matches. Eight
contiguous 20-byte `funcEvSp*` event callbacks occupy `[0x31C0, 0x3260)`,
each storing the value one to a distinct word at `0x8014C040` through
`0x8014C05C`. `UserFuncComplete` at `[0x31A8, 0x31B8)` returns the
high bit of the word at `0x8014BF00` (16 bytes). `MemCardInit` at
`[0x18C0, 0x18F0)` makes three calls to decoded SF3 targets (48 bytes).
All ten full C bodies compile exactly with the pinned CDK profile; their
external names and types are minimum views.
The adjacent event status functions at `[0x37A8, 0x37E4)` and
`[0x37E4, 0x3820)` each assemble four of those event flags into one return
word, matching the corresponding SF2 routine shape. Their complete 60-byte
bodies uniquely occur at those retail MOVIE offsets and rebuild exactly under
the pinned CDK profile using the event globals already proved by the callback
matches.

`MovieSetDoubleDecodeBuffers` is a separate complete 36-byte body at
`[0xCDC, 0xD00)`. It selects one or two buffers in the decoded word at
`0x8014AEEC`; the pinned PSX compiler produces the exact retail instruction
order. `MoviePause` is a complete 116-byte body at `[0x131C, 0x1390)`. It
tests the open and pause flags, pauses display and stream, then marks the
paused flag. Its internal J26 to file offset `0x1380` corroborates the
inferred MOVIE address base `0x80146950`. The pinned PSX source and decoded
data/call bindings reproduce all 116 bytes. The runtime loader remains to be
traced. `MemCardStop` adds a complete 64-byte body at `[0x1960, 0x19A0)`;
the pinned PSX build matches its volatile wait and two decoded calls exactly.
August and October retain the fixed body, as documented in
`docs/OVERLAY_SLIDER_MEMCARD.md`. Together the twenty-three C routines credit
1,056 retail overlay code bytes, separately
from the main EXE.

The retail code partition is `[0x340, 0x4580)` (16,960 bytes, SHA-256
`c14fd4e2a73ff0e044067f84f0de6e273dc6d9712baf73120c57a223f668ca1f`).
The preceding string and padding end at `0x33F`. At the far end, the last
`JR T2` stub has its delay instruction at `0x4578` and a NOP at `0x457C`;
the data table begins at `0x4580`. The 1,056 matched C bytes lie within this
code range; the rest remains unmatched.

The same SF2 map lists `movie.data` as `0x1040` bytes and `movie.bss` as
`0x430` bytes. The complete SF2 retail initialized data is byte-identical to
SF3 retail `MOVIE.OVL` at `[0x4580, 0x55C0)`, SHA-256
`7da373080711e238009e14644f7dbb19efe85b92b2e0abf193bd38b950930c25`.
The rest of the SF3 file, `[0x55C0, 0x59F0)`, is exactly `0x430` zero bytes.
The combined map, exact data, and suffix evidence supports tracking 4,160
initialized data bytes and excluding the BSS tail from ByteMatch data credit.
Other retail overlay sections still need their own boundary proofs.

`config/overlay_functions.json` pins the retail function and data intervals.
To rebuild the C and verify the physical retail overlay:

```powershell
python tools/match_overlays.py --verify --analysis-root D:\Claude\SF3\analysis
```
