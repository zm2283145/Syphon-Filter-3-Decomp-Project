# Retail overlay scope

All six standalone US overlays have complete executable coverage: 703
placements totaling 220,848 bytes, including SDK code. Some C routines have distinct exact
placements in both `MENU.OVL` and `MENU2.OVL`, or in `TITLE.OVL` and
`TITLE2.OVL`. Prototype and demo overlays supply comparisons only.
The five FOG scopes are documented separately in
[the FOG investigation](FOG_LEVEL_OVERLAYS.md). US code totals 303,604 /
303,604 on disc: 220,848 standalone, 9,748 FOG and 73,008 BNR. This includes
[3,032 inherited SF2 bytes](formats/BNR.md#sf3-senate2-inherited-sf2-code)
in `OBJ_SCEN.BNR`, not verified as linked or running in SF3.

The USA retail disc has six `BIN/*.OVL` files. The offsets below are offsets
within the extracted files, not runtime addresses. `INIT.OVL`, `MOVIE.OVL`,
and `TITLE.OVL` also occur byte for byte in the main executable's payload;
their embedded payload locations are not assumed to be execution locations.
`MENU.OVL`, `MENU2.OVL`, and `TITLE2.OVL` have no complete embedded copy.

| File | Code start | Code end, exclusive | Gross section bytes | File-backed non-code bytes |
| --- | ---: | ---: | ---: | ---: |
| `INIT.OVL` | `0x4C0` | `0x100F0` | 64,560 | 2,072 |
| `MENU.OVL` | `0x478` | `0x8D60` | 35,048 | 2,424 |
| `MENU2.OVL` | `0x430` | `0x8888` | 33,880 | 2,300 |
| `MOVIE.OVL` | `0x340` | `0x4580` | 16,960 | 4,992 |
| `TITLE.OVL` | `0x560` | `0x6498` | 24,376 | 3,528 |
| `TITLE2.OVL` | `0x978` | `0xBD68` | 46,064 | 5,348 |

Each code start follows a string or pointer table and begins a continuous
MIPS instruction region. Each code end follows the last observed return and
delay slot, including immediately following alignment words. The next bytes
are pointers, structured values, or the `FFFFFFFF` marker. In `MOVIE.OVL`,
the final short `jr $t2` stubs precede the marker and are included in code.
These are file-level code boundaries, supported by instruction decoding and
neighboring content, not a linker map or proof of every individual function.
The SF2 prototype map independently identifies `init.text`, `menu.text`,
`movie.text`, and `title.text` as separate text sections, but it does not give
the SF3 retail offsets.

### Unowned US alignment

The section hashes above still cover all 220,888 bytes. The following 40
bytes are neither executable nor data credit. Each zero run starts **after**
the matched `jr ra` and its delay instruction and ends at the next owned
boundary. The section tails align to eight bytes; the SDK entries align to
16. These are retail file gaps, not lengths copied from compiler fill flags.

| File | Excluded interval | Last function | Delay | Next owner |
| --- | --- | --- | --- | --- |
| INIT | `[100EC,100F0)` | `SysInitMenuSoundBank` | nop | `InitData_100F0` pointers |
| MENU | `[8D5C,8D60)` | `MenuExecute` | nop | `MenuData_08D60` (`FFFFFFFF`) |
| MOVIE | `[13EC,13F0)` | `MovieClose` | restore SP by 24 | LIBPRESS `DecDCTReset` |
| MOVIE | `[4304,4310)` | `_card_create2` | restore SP by 72 | LIBCARD A80 `_new_card` |
| MOVIE | `[4554,4560)` | `_copy_memcard_patch` | nop | LIBCARD A75 `StartCARD2` |
| TITLE | `[6494,6498)` | `TitleSaveScreen` | nop | `TitleData_06498` pointers |

Offsets are hexadecimal. `tools/overlay_alignment.py` requires exact gap
and neighbor identities, checks the retail return, delay and zero bytes,
and rejects local direct transfers or stored pointers into a gap. The
file-to-address biases are INIT `8015E978`, MENU/MOVIE `80146950` and
TITLE `80150950`, not nominal compiler anchors. A separate scan of MAIN,
standalone, FOG and BNR files found no direct jump or pointer into these
gaps in the owning image. Three JALs at MENU `4598`, `4918` and `68F0`
resolve to MENU's matched `MenuFunction_03FB0` at `4304`, **not** MOVIE.
No matching constructed address was found in MAIN or standalone code.
The identical MOVIE offsets in SF2 are corroboration only.

The non-code ranges in `config/overlay_data_scope.json` cover the file prefix
before code and the interval after code through at least the final nonzero
word. `MOVIE.OVL` has stronger evidence for its full `0x1040`-byte initialized
data region, `0x4580` to `0x55C0`: it is byte-identical to the SF2 retail and
December 1999 prototype movie data. The SF2 prototype linker map names a
`0x1040`-byte `movie.data` followed by a `0x430`-byte `movie.bss`; SF3 has
the same `0x430`-byte zero suffix. Other zero-only tails remain unclassified:
they may contain initialized zeros, zero-fill, or padding. Neither their
original section ownership nor runtime load address is established. All six
file hashes and every interval hash are pinned in the two scope manifests.

`EGSFrameLinkParent` already has a 52-byte exact C build in the main matching
manifest. The same 52 bytes occur once in retail `INIT.OVL`, at file offset
`0xE0F8`, inside the pinned code interval. The old executable-payload address
`0x801BCBA8` maps to that occurrence in the embedded copy. It must be counted
once as overlay code, not again as main-core code.

`DecDCTBufSize` adds a separate 12-byte exact C match at `MOVIE.OVL` offset
`0x1424`. Its source and pinned PS1 build are tracked in the overlay matching
manifest. `MovieSetStreamBufferNumSectors` adds 16 bytes at `0xD00`, and
`MovieResync` adds 32 bytes at `0xF58`; `DecDCTout` and
`DecDCToutCallback` add 68 bytes at `0x14AC` and `0x14CC`;
`MovieClose` adds 92 bytes at `0x1390`. All credited functions are inside
the file-offset code scopes above. `DecDCTBufSize`, `DecDCTout` and
`DecDCToutCallback` were later identified as PsyQ `LIBPRESS` code and are no
longer credited (see `COPILOT_HANDOFF.md`).

Two contiguous `INIT.OVL` functions, `iLevelDatGetShort` at `0xBDC` and
`iLevelDatGetLong` at `0xC18`, now add 120 exact C bytes. The December 1999
SF2 linker map names both complete 60-byte routines; their full native bodies
occur once each in SF2 retail and in all five supplied SF3 `INIT.OVL` files.
Their source copies two or four bytes from a cursor stored at input offset 4,
incrementing that cursor once per byte. This is a minimum observed view, not
a claim about the original containing structure. The first natural CDK build
reproduced both complete 60-byte bodies without assembly constraints. See
`config/overlay_init_functions.json` for file hashes and build offsets, and
run `python tools/match_init_overlays.py --analysis-root analysis` to verify
the source and all supplied SF3 overlay files.

The next retail batch adds `EFFECTS4ObjInit` and `VIRTUALObjInit` (20 bytes
each) in `INIT.OVL`. `iMenuSetupTextPointers` matches 96 bytes in each of
`MENU.OVL` and `MENU2.OVL`; the two file placements use one authored C body
and have distinct ByteMatch units. `MenuSetPendingStateIfActive` adds 36 bytes
in `MENU.OVL`. The file-offset evidence, exact C builds, and peer name
provenance are pinned in `config/overlay_retail_round2.json` and
`config/overlay_menu_pending.json`.

`iLeaveLevel` adds another 36-byte source match at retail `TITLE.OVL`
`0x55F0` and `TITLE2.OVL` `0x7F20` (72 file bytes). Both SF2 prototype maps
name and bound this entire routine, and the December 1999 native body differs
from SF3 retail only in the call field to `InterfaceForceOff`. Its authored C
calls `InterfaceForceOff(0, 0)`; the existing pinned PSX compiler reproduces
the complete routine in all five SF3 builds when linked to each build's
independently known callee. The full body occurs once in each corresponding
TITLE file per build. `config/overlay_retail_round3.json` pins all ten
file/offset/hash placements and distinct retail report units. Reproduce with:

```sh
python tools/match_retail_overlays_round3.py --analysis-root analysis
```

The retail TITLE byte-identical file copies inside the main executable are
only link anchors for this check; runtime loading remains unproven.

`iTitleMovieDone` adds 40 exact retail `TITLE.OVL` bytes at `0x3784`.
Both SF2 prototype maps name a complete 40-byte routine. The December 1999
mapped caller invokes `TitleScreenDone` and then `iTitlePushMode(12)`.
The SF3 retail wrapper has the same fixed eight MIPS words; its two genuine
call operands resolve to `0x80154060` and `0x80151AF4`. The authored C uses
role-named external bindings for those two SF3 addresses. Pinned CDK builds
match the complete retail, August, and October TITLE bodies, each unique in
its respective overlay set. The two supplied demos differ in this shape and
are not credited. The callee source and their original SF3 names remain
unrecovered. Verify the three claimed original files and C builds with:

```sh
python tools/match_retail_overlays_round4.py --analysis-root analysis
```

`iModifyMpBool` adds 124 exact retail `TITLE2.OVL` bytes at `0xAA14`.
The December 1999 SF2 map names and bounds the entire 124-byte function,
and the SF2 prototype and retail TITLE files contain the same fixed native
shape. The mapped SF2 callee is `TextSetStringIntensity`. The SF3 function
selects one of two intensity triples for each of two strings, depending on
the input boolean. All three call instructions in each
SF3 version point to the same build-specific callee. The in-function jump
supplies a consistent link address for each build; this does not establish
where the loader places the overlay at runtime. Authored C compiles to the
complete native body in retail, August, October, and both supplied demos
with the pinned PSX compiler. `config/overlay_retail_round5.json` pins every
full file and body hash. Reproduce the native-file checks and five C builds:

```sh
python tools/match_retail_overlays_round5.py --analysis-root analysis
```

`PathSetupEX` and `PathSetupEX_NoMoveInfo` add two adjacent 36-byte exact
matches in retail `INIT.OVL` at `0xAAD0` and `0xAAF4`. The December 1999 SF2
map names and bounds both complete wrappers and identifies their common
callee as `iPathSetupEX`. The SF3 wrappers pass the same first two arguments,
then pass `1` and `0` respectively for the move-info flag; both return the
low byte of the callee result. The authored C reproduces both full bodies
in all five supplied SF3 builds using the pinned PSX compiler and each
build's native callee address. `config/overlay_retail_round6.json` records
full file and body hashes, offsets, and executable link anchors. Verify with:

```sh
python tools/match_retail_overlays_round6.py --analysis-root analysis
```

`FaceListGobjInit` adds 48 exact retail `INIT.OVL` bytes at `0xDE90`, and
`ShadowCreateAndLoadTexture` adds 40 at `0xFB64`. The December 1999 SF2 map
names and bounds both complete functions and identifies their two callees:
face-list bounding-box/fake-face pool initialization, and shadow texture
creation/loading. The authored C follows those call sequences. Each function
compiles byte for byte in all five SF3 builds with the pinned PSX compiler
and that build's actual JAL destinations. SF3 callee names remain role
inferences until independently mapped. The full original file hashes,
complete function hashes, offsets, and executable link anchors are pinned in
`config/overlay_retail_round7.json`. Verify with:

```sh
python tools/match_retail_overlays_round7.py --analysis-root analysis
```

`iFinishHelicopterInit` adds 64 exact retail `INIT.OVL` bytes at `0x7710`,
and `iLightRotatingFlashlightSetup` adds 80 at `0x8274`. Their complete
December 1999 SF2 map entries identify the helicopter rotor attachment and
flashlight initialization/parameter callees. The helicopter function writes
`0xFF` to object byte `0x25`, then attaches rotor parts `46` and `25`.
The flashlight routine initializes its second argument, sets parameters
`100, 14, 4`, then stores its third argument at object offset `0x1C`.
The first argument's role is unknown and unused by this C body. Both authored
functions compile exactly in all five SF3 builds with the pinned PSX compiler
and native call destinations. `config/overlay_retail_round8.json` pins the
original file and function hashes, offsets, and executable link anchors.
Verify with:

```sh
python tools/match_retail_overlays_round8.py --analysis-root analysis
```

`EGSAnimCreateMasterAnim` adds 120 exact retail `INIT.OVL` bytes at `0xE718`,
and `SpriteInitTextureRam` adds 96 at `0xD7EC`. The December 1999 SF2 map
names and bounds both complete functions. The animation routine calls mapped
`FindMasterAnim`, optionally calls `EGSAnimInitBox` when flag `0x01000000` is
clear, stores the object at result offset `0x20`, and returns that result.
Its in-function jump to the epilogue yields a consistent nominal link address
for each SF3 build; it does not prove runtime loader placement. The sprite
routine calls mapped `EGSHogGetBlockByName` and conditionally
`EGSTextureCreate`, returning a byte result. Both authored functions compile
exactly in all five supplied SF3 builds with the pinned PSX compiler and
build-specific native call targets. `config/overlay_retail_round9.json` pins
full original file/function hashes and all placements. Verify with:

```sh
python tools/match_retail_overlays_round9.py --analysis-root analysis
```

`EGSAnimHMDLink` adds 164 exact retail `INIT.OVL` bytes at `0xE3D0`.
The December 1999 SF2 map names and bounds this complete function, and maps
its callee to `EGSAnimCreateHMDCache`. The authored C links the model to the
object's HMD record, updates flag and pointer fields, conditionally creates
the cache, and stores the supplied value. Its complete body compiles exactly
with the pinned PSX compiler in all five supplied SF3 builds, using each
build's native JAL target. `config/overlay_retail_round10.json` pins whole
original file/function hashes, offsets, and executable link anchors. The
callee's original SF3 name and runtime loader placement remain unverified.
Reproduce with:

```sh
python tools/match_retail_overlays_round10.py --analysis-root analysis
```

`PATHObjInit` adds 144 exact retail `INIT.OVL` bytes at `0x84A4`.
The December 1999 SF2 map names and bounds this function and maps its two
callees to `LevelCreateGOBJ` and `PathSetupEX`. The authored C clears an
object byte, creates a level object, initializes linked path fields, and
updates two object flag bytes. It compiles byte for byte in all five SF3
builds with the pinned PSX compiler. Its internal J26 supplies an inferred
link address; the resulting file-to-link base matches the independently
inferred base from `EGSAnimCreateMasterAnim` in every build. For retail,
both give `0x8015E978`. This cross-check does not trace the loader.
`config/overlay_retail_round11.json` pins whole original file/function
hashes, offsets, JAL targets, and link anchors. Verify with:

```sh
python tools/match_retail_overlays_round11.py --analysis-root analysis
```

`EGSAnimSimpleCreate` adds 268 exact retail `INIT.OVL` bytes at `0xE60C`,
immediately before `EGSAnimCreateMasterAnim`. The December 1999 SF2 map
names and bounds the complete function and maps its three callees to
`EGSMemMalloc`, `FindMasterAnim`, and `EGSAnimInitBox`. The authored C allocates
a 28-byte state record, obtains and links the master animation, initializes
state fields, and returns `1` for a null input or `0` after initialization.
There is no allocation failure guard in the matched native body. The C
compiles exactly in all five supplied SF3 builds with native call targets.
Its internal jump independently gives the same file-to-link base as the
earlier INIT functions, `0x8015E978` for retail; loader placement remains
untraced. `config/overlay_retail_round12.json` pins complete original
file/function hashes, placements, call targets, and inferred link anchors.
Verify with:

```sh
python tools/match_retail_overlays_round12.py --analysis-root analysis
```

`EFFECTS2ObjInit` adds 184 exact retail `INIT.OVL` bytes at `0x6DE4`.
The December 1999 SF2 map names and bounds this complete routine and maps
its callees to `LevelCreateGOBJ` and `LevelGetPathInfo`. The authored C
initializes linked effect fields and handles mode `0x52` or `0x53` with
separate flag/path updates. It compiles exactly in all five supplied SF3
builds under the pinned PSX compiler with their native call targets.
Its internal J26 independently agrees with the INIT file-to-link base
inferred from the animation and path routines: `0x8015E978` in retail.
`config/overlay_retail_round13.json` pins full original file/function
hashes, placements, JAL targets, and link anchors. Verify with:

```sh
python tools/match_retail_overlays_round13.py --analysis-root analysis
```

`DOORObjInit` adds 332 exact retail `INIT.OVL` bytes at `0x6BDC`.
The December 1999 SF2 map names and bounds this complete function; the
December prototype and SF2 retail INIT files have the same fixed native
shape at `0x7128` and `0x6BA0`, respectively, when J26 call/jump operands
are excluded. The map identifies the four callees as `LevelCreateGOBJ`,
`PathSetupEX`, `PathSetPositionToPoint`, and `IsWideDoor`. The authored C
initializes door path fields, updates object flags, and applies the common
wide-door setup after the mode-specific branch. It compiles exactly in all
five SF3 builds with the pinned PSX compiler and native call targets.
Two internal jumps independently infer the same INIT file-to-link base
recorded above, `0x8015E978` in retail; loader placement remains untraced.
`config/overlay_retail_round14.json` pins original file/function hashes,
placements, call targets, and link anchors. Verify with:

```sh
python tools/match_retail_overlays_round14.py --analysis-root analysis
```

`GENObjInit` adds 464 exact retail `INIT.OVL` bytes at `0x7248`.
The December 1999 SF2 map names and bounds it, and the SF2 prototype and
retail INIT files have the same fixed native shape at `0x77F8` and `0x7320`
when call/jump address operands are excluded. Mapped callees are
`LevelCreateGOBJ`, `InitBxv`, and `ObjectMakeMinimumBox`. The authored C
handles seven mode-specific branches before the common minimum-box setup.
It compiles exactly in all five SF3 builds with the pinned PSX compiler and
each build's native call targets. Six internal jumps independently agree
with the established INIT file-to-link base, `0x8015E978` in retail, while
runtime loader placement remains untraced. Complete original file/function
hashes, offsets, and call/jump targets are pinned in
`config/overlay_retail_round15.json`. Verify with:

```sh
python tools/match_retail_overlays_round15.py --analysis-root analysis
```

`iObjectHelicopterAttachRotor` adds 144 exact retail `INIT.OVL` bytes at
`0x7680`. The December 1999 SF2 map names and bounds this complete function;
SF2 prototype and retail INIT contain the same fixed native shape at
`0x7BAC` and `0x7758` with JAL operands excluded. Mapped SF2 callees are
`ObjectMatchToRefID` and the game-system frame creation routine. The
authored C locates a rotor object, creates a linked frame when its object ID
differs, then copies a frame dimension and sets rotor flags. It compiles
exactly in all five supplied SF3 builds with their native call targets.
`config/overlay_retail_round16.json` pins full original file/function
hashes, placements, call addresses, and executable link anchors. Verify:

```sh
python tools/match_retail_overlays_round16.py --analysis-root analysis
```

`ObjectMakeMinimumBox` and `ObjectMakeMaximumBox` add two adjacent 188-byte
exact retail `INIT.OVL` matches at `0x5B34` and `0x5BF0` (376 bytes total).
The function names and full boundaries are mapped in the November 1998 SF1
and December 1999 SF2 prototypes. Both native bodies are byte-identical in
SF1 November, SF2 December, SF2 retail, and all five supplied SF3 builds.
The C is adapted from the MIT-licensed SF2 recovered sources, with its
copyright and permission notice retained in this project's `LICENSE`.
The pinned CDK compiler rebuilds the two functions as one contiguous exact
unit for each SF3 build. `config/overlay_retail_round17.json` pins full file
and function hashes and offsets for all eight game builds. Peer builds are
cross-game evidence; ByteMatch credits only the two SF3 retail placements.
Verify the SF3 builds and optionally the peer files with:

```sh
python tools/match_retail_overlays_round17.py --analysis-root analysis
python tools/match_retail_overlays_round17.py --sf1-nov-bin ../../SF1/Syphon-Filter-Decompilation/analysis/prototype-1998-11-11/extracted/BIN --sf2-dec-bin ../../SF2/analysis/disc4/extracted/BIN --sf2-retail-bin ../../SF2/analysis/disc1/extracted/BIN
```

Three more complete retail `INIT.OVL` functions match C adapted from public
SF2 recovered sources: `InitFunction_0B68C` at `0xB68C` (88 bytes),
`CollisionDetectorAddToList` at `0xB01C` (92 bytes), and
`InitFunction_0AFCC` at `0xAFCC` (80 bytes). The neutral `InitFunction` names
use SF3 retail file offsets; the SF2 source names used SF2 offsets. The flag
setup body is byte-identical to SF2 retail. The other two retain SF2's full
instruction shape with changed jump/call addresses. The SF3 retail C rebuild
is exact for all 260 bytes, and all three C functions also rebuild exactly
against each of the four supplied non-retail SF3 builds. Only SF3 retail
placements receive ByteMatch credit. Call/jump fields determine the two
internal link anchors and one external callee role; they do not establish the
runtime overlay load address. `config/overlay_retail_round18.json` pins the
file and body hashes and each build's placements. Verify with:

```sh
python tools/match_retail_overlays_round18.py --analysis-root analysis
python tools/match_retail_overlays_round18.py --analysis-root analysis --sf2-retail-bin ../../SF2/analysis/disc1/extracted/BIN
```

Two SF2-derived path routines add 284 complete C-matched retail `INIT.OVL`
bytes: `iObjHasPath` at `0x5EAC` (72 bytes) and `iPathSetupEX` at `0xA9FC`
(212 bytes). Both differ from their SF2 retail counterparts only in JAL
addresses. The latter directly precedes the previously matched `PathSetupEX`
wrapper, whose JAL points to its inferred link entry. The pinned CDK build
matches retail, October prototype, and PAL demo bodies exactly. No complete
JAL-masked body match was found in the August prototype or NTSC demo INIT
files; those builds receive no credit.
`config/overlay_retail_round19.json` pins each verified file hash, placement,
call address, and full function hash. To reproduce the native rebuild and SF2
comparison:

```sh
python tools/match_retail_overlays_round19.py --analysis-root analysis --sf2-retail-bin ../../SF2/analysis/disc1/extracted/BIN
```

Three more complete retail `INIT.OVL` C functions come from SF2's newly
published overlay source: `SYSCameraInit` at `0xEEA0` (116 bytes),
`BEAMObjInit` at `0x6A48` (144 bytes), and `NPCDispatchInit` at `0xC0A8`
(148 bytes). All 408 retail bytes rebuild exactly with the pinned PSX GCC.
Their SF2 retail bodies share every instruction word except address operands.
The camera and beam functions also rebuild exactly in all four supplied
non-retail SF3 builds; NPC dispatch rebuilds in the October prototype and PAL
demo. `PATHObjInit` and `EGSFrameLinkParent` from the same SF2 publication
were already credited in earlier SF3 rounds. `config/overlay_retail_round20.json`
pins full file and function hashes, placements, and external symbol addresses.
Only the three retail placements receive tracker credit. Verify with:

```sh
python tools/match_retail_overlays_round20.py --analysis-root analysis --sf2-retail-bin ../../SF2/analysis/disc1/extracted/BIN
```

Five complete retail `INIT.OVL` functions named in the SF2 December 1999 MAP
add 348 exact C bytes: `InterfaceInit` at `0xCBAC` (64),
`SniperGobjInit` at `0xDEC0` (24), `SpriteCreateFootFx` at `0xDB04` (88),
`TargetInit` at `0xC430` (72), and `LoadHogFile` at `0x4C0` (100). The SF2
December MAP establishes each name and the next symbol boundary; the pinned
SF2 prototype native bodies and SF3 retail bodies have matching complete
instruction layouts after address operands. Four of the five are adapted
from MIT-licensed SF2 recovered C; `InterfaceInit` was reconstructed from its
SF3 native instructions. The pinned PSX GCC rebuilds all five retail bodies
exactly. Non-retail SF3 builds also rebuild where the complete body is
present; they receive no tracker credit. SF2's latest publication added
`EGSAnimHMDLink` and `EGSFrameLinkParent`, both already exact and credited in
SF3. `config/overlay_retail_round21.json` pins full file and body hashes,
map addresses, placements, and external symbols. Verify with:

```sh
python tools/match_retail_overlays_round21.py --analysis-root analysis --sf2-dec-bin ../../SF2/analysis/disc4/extracted/BIN --sf2-dec-map ../../SF2/analysis/disc4/extracted/SYPHON.MAP
```

Two more complete retail `INIT.OVL` functions add 284 exact C bytes:
`EGSLensFlareInitSystem` at `0xE9EC` (116 bytes) and
`SpriteSetupInterface` at `0xD904` (168 bytes). Both adapt public MIT-licensed
SF2 recovered C and share complete SF2 retail instruction layouts. The SF2
December 1999 MAP confirms their names and boundaries. SF3's sprite routine
iterates `0x53` entries, compared with SF2's `0x43`; the three intra-INIT
calls also resolve consistently to `SpriteInitTextureRam`, `SpriteCreateMap`,
and `InterfaceHealthMeterTexture` under the inferred INIT link base. The
pinned PSX GCC rebuilds both bodies exactly in all five supplied SF3 builds.
Only retail receives ByteMatch credit. `config/overlay_retail_round22.json`
pins each file hash, body hash, placement, and external symbol address.
Verify with:

```sh
python tools/match_retail_overlays_round22.py --analysis-root analysis --sf2-retail-bin ../../SF2/analysis/disc1/extracted/BIN --sf2-dec-map ../../SF2/analysis/disc4/extracted/SYPHON.MAP
```

Verify against a locally supplied retail extraction:

```sh
python tools/verify_overlay_scope.py --extracted analysis/retail/extracted
```

The verifier checks full file hashes, scope bounds and hashes, the nonzero
boundary for conservative file-backed non-code ranges, and each exact
function's unique file occurrence. Original game files stay untracked.

The later retail matches are documented with their exact source and native
evidence in [MOVIE](OVERLAY_MOVIE.md), [MENU](OVERLAY_MENU_PENDING.md),
[MENU2](OVERLAY_MENU2_PEERS.md), [TITLE](OVERLAY_TITLE_PEERS.md), and
[TITLE2](OVERLAY_TITLE2_PEERS.md). The INIT additions are pinned in the
round 6 and round 7 manifests. Only the retail file placements contribute
to the ByteMatch matched count.
