# Retail MENU shared-function matches

The published SF2 source for `MenuSetPendingStateIfActive` supplies a natural
C form. The complete SF3 USA retail `BIN/MENU.OVL` body is uniquely located
at file offset `[0x51AC, 0x51D0)` and is 36 bytes. Its fixed instructions
preserve the conditional test, constant 10, branch target, and return;
only the LUI/LW/SW fields for game data differ from SF2.

The SF3 body loads its active word from `0x801223F4` and conditionally stores
10 to `0x8014F9E4`. These addresses were decoded from the retail instructions;
the C identifiers and word types are authored minimum views. The independent
CDK build matches the complete 36-byte body, SHA-256
`15da1c17edcb748929ae8cb8c4a307767bb190e16297035d3ae83205e85eaa67`.
The retail `MENU.OVL` file SHA-256 is
`59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97`.
No runtime overlay load address is claimed by the nominal linker anchor.

Three more complete SF2 retail MENU functions have unique strict native
counterparts in SF3 retail. The SF2 published natural C compiles exactly for
the complete SF3 bodies after binding SF3's independently decoded data and
call addresses:

| SF2 provisional label | SF3 retail `MENU.OVL` offset | Exact C bytes | Changed fields |
| --- | ---: | ---: | --- |
| `MenuFunction_01BCC` | `0x1E28` | 40 | one data address, one JAL |
| `MenuFunction_01D20` | `0x1F44` | 52 | two JAL targets |
| `MenuFunction_00EEC` | `0x1148` | 64 | one JAL target |

The SF2 labels are provisional offset-based names, not proven original SF3
symbols. The three source files preserve the SF2 natural algorithms while
using actual SF3 retail bindings. `MenuFunction_01D20` uses the project's
pinned PSX compiler profile; the other three MENU functions use pinned CDK.
All four complete MENU functions total 192 exact C bytes. Physical retail
verification checks each function occurs exactly once among the six overlay
files; no code is credited to their callees.

The newer SF2 retail overlay source supplied three more complete SF3 retail
MENU matches. Their source algorithms are retained with independently decoded
SF3 data and call addresses:

| SF2 provisional label | SF3 retail `MENU.OVL` offset | Exact C bytes | Compiler profile |
| --- | ---: | ---: | --- |
| `MenuFunction_01634` | `0x1890` | 48 | pinned PSX |
| `MenuFunction_01494` | `0x16F0` | 64 | pinned PSX |
| `MenuFunction_021D4` | `0x23F8` | 64 | pinned CDK |

The previously omitted `MenuFunction_01BF4` is also a complete 64-byte match
at SF3 retail `[0x1E50, 0x1E90)`, directly after `MenuFunction_01BCC`.
Its callback pointer uses a relocated LUI/ADDIU pair, which a narrower
screen missed; the full native body and the adapted PSX C were then checked.
The complete target SHA-256 is
`5f6c13dca0ded6135711ab60026319c0bc7b22adefbbcea3f3c58bb778141341`.

All eight complete retail MENU functions now total **432 exact C bytes**.
The four new bodies are each unique among the six retail overlays; no SF2
prototype or demo file receives ByteMatch credit.

Three older SF2 public routines also have complete SF3 retail MENU bodies
after independently checking one game-specific literal or field offset:

| SF2 provisional label | SF3 retail `MENU.OVL` offset | Exact C bytes | SF3 adaptation |
| --- | ---: | ---: | --- |
| `MenuFunction_00458` | `0x478` | 72 | second call uses 27 rather than SF2's 23 |
| `MenuFunction_03A6C` | `0x3DD4` | 72 | second call uses 27 rather than SF2's 23 |
| `MenuFunction_06F4C` | `0x7100` | 44 | object field offset `0x49` rather than `0x48` |

All three adapted C bodies are exact under the existing pinned compiler
profiles. The two 72-byte bodies also occur byte-identically in the separate
retail `MENU2.OVL` at offsets `0x430` and `0x3D14`; this manifest credits only
the `MENU.OVL` intervals. The eleven MENU functions total **620 exact C
bytes**.

A further 68-byte nine-entry byte/word comparison loop occurs uniquely at
MENU offset `0x4368`. Its fixed native instructions match the corresponding
SF2 working decomp routine; the SF3 retail table addresses are `0x8014FB68`
and `0x80116E3C`. Authored natural C using the pinned PSX compiler matches
all 68 bytes. The `MenuFunction_04014` label is provisional for SF3. The
manifest now verifies **12 MENU functions / 688 exact C bytes**.

Three further SF2 working decomp routines have complete retail MENU bodies:

| Provisional label | MENU offset | Exact C bytes | Retail adaptation |
| --- | ---: | ---: | --- |
| `MenuFunction_030C8` | `0x346C` | 80 | heap word, slot offset, loop callee |
| `MenuFunction_014D4` | `0x1730` | 92 | six calls and menu ID word |
| `MenuFunction_01F44` | `0x2168` | 96 | state word and loop callee |

Their full fixed instruction sequences preserve the SF2 routines. Each target
has its own pinned retail hash and exact natural C rebuild. The 96-byte
`MenuFunction_01F44` body also occurs byte-identically in retail MENU2 at
`0x20D0`, tracked as a separate physical unit. The MENU manifest now verifies
**15 functions / 956 exact C bytes**.

The coordinate transform `MenuFunction_00980` has a complete 96-byte retail
body at MENU `0xCA8`. SF3's arithmetic magic constants decode to divisors
`87` and `-86`; the function applies biases `-18` and `-76` before packing
the two halfwords. The adapted natural C compiles exactly under the pinned
CDK profile. This body is byte-identical in retail MENU2 at `0xC60`, with
independent physical credit. MENU now verifies **16 functions / 1,052 bytes**.

Two adjacent 96-byte transforms at MENU `0x954` and `0x9B4` are also exact
CDK C matches. Their decoded `(x divisor, x bias, y divisor, y bias)` tuples
are `(119, -33, -115, 35)` and `(104, -199, -103, 154)` respectively.
Each body has a clear entry after the prior return and ends in its own return.
Both are byte-identical at separate MENU2 offsets `0x90C` and `0x96C`.
Neutral `MenuTransform_*` labels avoid assigning unproven original names.
MENU now verifies **18 functions / 1,244 exact C bytes**.

Three more complete 100-byte transforms at MENU offsets `0x628`, `0x68C`,
and `0x7C0` have exact natural C rebuilds. Their decoded tuples are
`(129, -27, -127, -47)`, `(186, -1, -182, 12)`, and
`(51, -51, -52, -8)`. The complete bodies also occur byte-identically at
MENU2 `0x5E0`, `0x644`, and `0x778`. Each placement has its own pinned file
offset and report unit. MENU now verifies **21 functions / 1,544 exact C bytes**.

`MenuTransform_06F0` is another complete 100-byte exact CDK C match at retail
MENU `0x6F0`, with a byte-identical retail MENU2 placement at `0x6A8`.
The decoded arithmetic is `x / 185` and `y / -188 + 11`. The same complete
body occurs once in each MENU file in every available reference build:

| Build | MENU offset | MENU2 offset |
| --- | ---: | ---: |
| Retail | `0x6F0` | `0x6A8` |
| August | `0x70C` | `0x6C4` |
| October | `0x6F0` | `0x6A8` |
| NTSC demo | `0x6E0` | `0x6C0` |
| PAL demo | `0x6C0` | `0x6A0` |

`MenuTransform_0A14` is a separate complete 96-byte exact C match at retail
MENU `0xA14` and MENU2 `0x9CC`. Its low half is `input[2] / 175 - 13`;
its high half is `input[0] / 197 - 4`. This body also occurs once per MENU
file in all five builds:

| Build | MENU offset | MENU2 offset |
| --- | ---: | ---: |
| Retail | `0xA14` | `0x9CC` |
| August | `0xA30` | `0x9E8` |
| October | `0xA14` | `0x9CC` |
| NTSC demo | `0xA04` | `0x9E4` |
| PAL demo | `0x9E4` | `0x9C4` |

`tools/verify_menu_overlay_references.py` checks each full file hash,
unique body offset, and body hash for the first two routines. The extra builds are
reference evidence only; ByteMatch credits the four retail placements. MENU
now verifies **23 functions / 1,740 exact C bytes**.

`MenuTransform_0C44` adds a complete 100-byte exact CDK C body at retail
MENU `0xC44` and byte-identical MENU2 `0xBFC`. Its arithmetic is
`input[0] / 155 + 65` in the low half and `input[2] / -153 + 53` in the
high half. The same complete body appears once in each MENU file in the
other four builds: August `0xC60/0xC18`, October `0xC44/0xBFC`, NTSC demo
`0xC34/0xC14`, and PAL demo `0xC14/0xBF4`. The reference verifier now checks
all three transform bodies in all five builds. Only retail receives ByteMatch
credit. MENU now verifies **24 functions / 1,840 exact C bytes**.

The SF2 `MenuFunction_00B80` C reconstructs a full 100-byte SF3 retail body
at MENU `0x4E8` and a byte-identical MENU2 body at `0x4A0`. Only the loaded
state global address changes from the SF2 body; SF3 retail uses
`0x8012D79C`. All fixed instructions are unchanged in August, October,
NTSC demo, and PAL demo as well, with each build's own load offset. The
reference verifier checks each full file hash and complete body, masking
only that one proven relocation word when comparing the five builds.
These extra builds receive no tracker credit. MENU now verifies
**25 functions / 1,940 exact C bytes**.

SF2's newly published slider functions also compile exactly in both SF3
retail MENU files. `iMenuSelectSlider` contributes 164 bytes at MENU `0x1B8C`
and MENU2 `0x1B2C`; `iMenuDeleteSlider` contributes 144 bytes at MENU
`0x1CB4` and MENU2 `0x1C54`. The deletion bodies are byte-identical across
the two files, while selection differs only at internal jump targets. The
complete routines preserve their fixed instruction shape in August, October,
and both demo builds. The two new MENU placements raise its manifest to
**27 functions / 2,248 exact C bytes**. Details and reference hashes are in
`docs/OVERLAY_SLIDER_MEMCARD.md`.

A separate complete 64-byte SF3 retail function at MENU `0x6A30` shares
the store-and-two-calls suffix of SF2's new `MenuFunction_06848`. Its first
instruction is a function prologue and it ends at the return delay slot;
the preceding SF2 selection logic is absent. The neutral authored name is
`MenuStoreAndBeginMode`. The corresponding MENU2 function is at `0x6620`.
Both compile exactly, and all four other SF3 builds retain the fixed body.
Only retail receives tracker credit. MENU now verifies **28 functions /
2,312 exact C bytes**. See `docs/TITLE_CHEAT_MENU_STORE.md`.

SF2's published `Menu_iExecuteQuery` C also compiles to a complete SF3
retail MENU body at `0x2370` and a separate MENU2 body at `0x22D8`, each
136 bytes. The fixed control flow is shared with SF2; data addresses and
internal jump targets are bound to SF3 retail. The query's full shape appears
in August, October, and both demo builds. Only retail receives tracker credit.
MENU now verifies **29 functions / 2,448 exact C bytes**. See
`docs/D6_OVERLAY_MATCHES.md`.

Three older SF2 C routines also compile exactly to retail MENU functions:
the 132-byte slider change at `0x1C30`, 100-byte two-record comparison at
`0x4304`, and 148-byte name extension at `0x51D0`. Their separate MENU2
bodies receive their own credit. The 96-byte parser at `0x1188` is the
already credited `iMenuSetupTextPointers`, also published by SF2 under the
provisional offset label `MenuFunction_00F2C`; it adds no new credit. MENU now
verifies **32 functions / 2,828 exact C bytes**. See
`docs/OLDER_OVERLAY_MATCHES.md`.

```powershell
python tools/match_menu_pending.py --verify --analysis-root D:\Claude\SF3\analysis
python tools/verify_menu_overlay_references.py --analysis-root D:\Claude\SF3\analysis
python tools/verify_overlay_slider_memcard_references.py --analysis-root D:\Claude\SF3\analysis
```
