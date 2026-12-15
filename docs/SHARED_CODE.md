# First shared-engine C reconstructions

The SF3 retail build now has **347 exact C functions, 31,508 code bytes**:
38 source adaptations from SF1, 186 from SF2, and 123 independently reconstructed
routines guided by original maps or actual SF3 code. All were rebuilt with
the pinned PlayStation toolchain at their SF3 addresses.

`ssSndSetReverb` adds32 at retail `0x800B5718`. It forwards the unsigned
low16 of the first word and the complete second word to the already
canonical `SysSoundSetReverbDepth`. Both original MAP32 entries, strict
complete32 identities, full64 source preflights and the retail preceding
JRRA/NOP boundary qualify three inputs. Only the genuine JAL26 at8 varies;
the first argument's mask executes in its delay slot.6144 original
delay/call/caller-clobber/stack cases pass. First unchanged natural
actual-source C matches32/full.text32 in retail and both originals using
the existing CDK/default-G0 recipe.1024 actual-C cases inspect the provider
call boundary, not just its later effects, so its own narrowing cannot
hide a missing caller mask. The other five inputs were not queried or
compiled and are not claimed absent or negative. Whole allocations are
retained, without provider-code, padding, data, original formal/return
ABI, layout, ownership or allocation credit.

`SysXASetFrameCB` adds44 at retail `0x800900A0`. It calls the already
canonical `snd_SetXACallbackFunction` with a fixed opaque code-address
word, the complete input word and zero context. The referenced callback
code is neither read nor invoked. Both original MAP44 entries, strict
complete44 identities and full64 preflights qualify six inputs.6144
original delay/call/caller-clobber/stack cases and1024 actual-C cases
compose the unchanged wrapper and canonical setter; a protected page
ensures the opaque code-address symbol is not dereferenced. First
unchanged natural C matches44/full.text48 in all six with the existing
CDK/default-G0 recipe. August strict44zero and actual SF2's unadmitted
provider remain unqualified/uncompiled/not absent. Every full48 is
retained, without native next4, padding, reference callback/provider code,
data, exclusive span, original formal callback/return ABI, ownership or
allocation credit.

`ssGobjSetActivationDist` adds32 at retail `0x800B49C0`. Its signed16
index selects a word from the existing canonical `gGobjArray`; only
the selected address's byte+0x25 changes, from the raw value's low8.
Both original MAP32 entries, complete32 identities, full64 source
preflights and7168 original load-delay/wrap/alias cases qualify seven
images. First unchanged actual-source C matches32/full.text32 in all
seven with the existing CDK/default-G0 recipe.1024 actual-C cases cover
native64 table pointers, signed indices, byte aliases and protected
one-byte stores. PAL-demo stays unqualified/uncompiled/not absent.
Existing address views are reused, without new globals, native4-byte
records, bounds, original formal/numeric-return ABI, owner or data credit.

`ssDATAIsEqual`20 and `ssTHISIsEqual`20 add40 at retail `0x800B361C`
and `0x800B3630`. Each reads one full32 GP word, compares it against
the explicit low16 input and returns0/1 without writes or calls. Both
original MAP entries, complete40 contexts, actual return boundaries,
unchanged entry-GP facts and7168 original-delay cases qualify seven
images. First unchanged actual-source C matches both20 functions in
all seven using the existing CDK-G8/dont-force-G0 recipe;1024 actual-C
comparisons preserve both words. NTSC-demo remains unqualified/uncompiled,
not absent. Each shared module's full48 is retained once, without native
next8/padding/data/copy credit or original formal/global-name/layout/
ownership/allocation claims.

`getClosestEquivalentAngle` adds56 at retail `0x80030358`. Both original
MAPs name the complete56; strict full-body identities and genuine incoming
calls independently bind all eight images. Only two internal jumps
relocate, both to entry+48. The routine compares the signed wrapped32
difference against -2048/2048 and writes the input or its single-period
4096 adjustment to one aligned word. All8192 original cases include
threshold boundaries, raw32 wrap and real branch/store/JR delays;
1024 actual-C cases also preserve output canaries. First unchanged
actual-source C matches all eight with ordinary CDK/default-G0 and no
new flags or dependencies. Every full emitted64-byte section is retained;
only56 instruction bytes are credited. Native neighboring8 bytes are not
read or claimed, and no exclusive/in-place64, original formal type or
numeric return ABI is inferred.

`NPCSetGeneratorMaxActive` adds the complete48 at retail `0x80082914`.
Both original MAPs name the routine; its complete native shape and the
already-canonical generator table identify all eight input-specific entries.
It replaces bits11-13 of the selected word with `maximum & 7`, preserving
the other bits, using the observed16-byte stride. All4096 original cases
include real load/JR-store delays, wrapped index arithmetic and table-word
aliasing. First unchanged C in its actual source path matches all five SF3
builds, actual SF2, disc4 and January with ordinary CDK/default-G0, no GP
binding or new flags. Every full emitted section is48, without padding or
data credit. Retained source masks limit incoming checks; no complete
global incoming absence or original formal types/full record layout,
ownership or allocation is claimed.

`PlayerClearNoFallFlag` adds the complete16 at retail `0x800424DC`.
Both original MAPs name it after `ParachuteCAS`96; the complete112 context,
independent `gParachuteSystemGobjID` word binding and canonical
`SysPostMessage`796 identify it, not the generic byte-clear16 shape.
First unchanged private/public C match retail, August, October, PAL-demo,
actual SF2, disc4 and January with ordinary CDK/default-G0 and no GP binding.
All3584 original four-instruction cases cover its one byte-zero store,
not execution or recovery of96/796. Actual full sections and function
symbols are both16 at offset0; every emitted extent is retained, with no
padding or data credit. NTSC-demo remains unqualified/uncompiled, not
absent. Incoming checks exclude retained source spans and assert no
complete global absence across unsearched sources. Minimum byte and void
views establish no original signedness, formal/return ABI, volatility,
ownership, initialization, callback arity, atomicity or runtime invocation.

`npcReturnFirstEnemyNPCID` adds the complete36 at retail `0x8007A404`.
It clears a GP byte before forwarding its raw object argument to
`npcReturnNextEnemyNPCID`, then returns that call's raw result. The mapped
224-byte callee and36-byte wrapper form an independently qualified260-byte
context; canonical `gGobjArray` and the shared cursor bind its identity,
not the generic wrapper shape. First unchanged private/public C match
retail, August, October, NTSC-demo and actual SF2. January, disc4 and PAL
remain unqualified for C. The2560 instruction cases cover only the caller
with an opaque service, not the224's complete behavior. Incoming checks
exclude retained source spans, with no global-absence assertion across
them. Every actual48-byte emitted section is retained and disjoint from
prior conservative exclusions; only symbol36 is credited, not padding,
callee224, context260, data or copies. No original formal ABI is claimed.

`NPCDamagedByPC` adds the complete8 at retail `0x80089C4C`.
Original MAP8 and the previously qualified complete40 context before
canonical `NPCCombatModeCallback` identify this return-only stub.
The generic JR/NOP shape and shared hash alone are not unique identity.
Fresh metadata and whole8 qualification precede unchanged first private
and public matches in all five SF3 builds, actual SF2 and January.
It accesses no memory and writes no return register; the authored void
view establishes neither original formal/return ABI nor damage handling,
callback registration or runtime invocation. Only the symbol's8 bytes,
not section padding or neighboring code/data, receive new credit.

`NPCCombatModeCallback` adds the complete16 at retail `0x80089C54`,
immediately before the separately confirmed deactivate exchange. It uses
the preceding GP word, returning its previous raw value before storing
the full raw argument. Fresh metadata and whole-function qualification
precede unchanged first private/public matches in all five SF3 builds,
actual SF2 and January. The mapped complete40 context identifies the
release entries; generic16 shapes or identical hashes alone do not.
Only this16 is new credit. Minimum raw32/aligned-word views imply no
original callback-target ABI, invocation, registration, atomicity or
data allocation. January's separate deactivate16 and its unresolved
interior jump remain unqualified and uncompiled, without a guard waiver.

`NPCSetDeactivateCallback` adds the complete16 at retail `0x80089C64`.
It returns the previous raw word before storing its raw argument to the
same min4/natural4 GP cell. Original map/data names and a complete40
context identify the release entries before canonical Crouch140; the
intervening372 bytes are not inspected or credited. The retail context
is unique among199596 eligible windows;57743 excluded windows remain
unsearched/unwaived, not a claim of all-code uniqueness. First private
and unchanged public C match all five SF3 builds and actual SF2 retail
with the existing GP-preserving recipe. January's raw jump at800D6A40
targets the16's interior80085FE8: that reference remains unresolved,
so January is reference-only, uncompiled and uncredited. The raw32
view does not establish a callback-target ABI, registration, invocation,
ownership, allocation or atomicity. No adjacent/copy/data credit is added.

`NPCFlashlightToggle` adds the complete8 at retail `0x80089E74`.
January's original map names the entry immediately after canonical
`npcCrouchRelease`140. A unique full148 context independently pins each of
the five SF3, January and actual SF2 entries; the generic8 itself is not
unique. First private and unchanged public C match all seven with the
ordinary CDK/default-G0 recipe. It is a return-only stub, not evidence of
flashlight behavior, original formal/return ABI or runtime invocation.
No new extern, type, data, GP or compiler flag is needed. The parent140,
callee212, next function and regional copies receive no new credit.

`iSndExciteShootCB` adds the complete12 at retail `0x80091070`.
Both original maps name the complete12 immediately before the canonical
shooting-excite52. Fresh native qualification, unique full64 context and
the existing byte co-binding precede first C; unchanged first private
and public C match all five SF3 builds and both prototypes. It clears the
existing min1/natural1 byte, not a claim about original callback ABI or
runtime registration. The existing52/code-address alias/data/copies are
unchanged and get no new credit. Actual SF2 retail remains unqualified.

`FriendlyInit` adds the complete12 at retail `0x800BBDEC`, named by
January's original map. Each of the five SF3 and January entries is pinned
immediately before a unique complete canonical `CollisionClearFakeFaces`152,
not by a generic zero-word setter signature. First private and unchanged
public C match all six. It clears one min4/natural4 GP word, without
claiming original types, return/formal ABI, ownership or allocation.
Disc4 and actual SF2 remain unqualified in this round, with no C or
semantic-absence claim. The prior152, copies and data get no new credit.

`SysSoundSetExciteConstant` adds the complete12 at retail `0x800910B0`.
January's original map names it. A unique complete canonical52 immediately
before the root pins each of the five SF3 and January entries, not a generic
GP-setter signature. First private and unchanged public C match all six.
It stores rawA0word to a min4/natural4 cell, not a claim about original
signedness/type/return ABI, ownership or allocation. Disc4's rejected
adjacency and unqualified SF2 retail receive no C or semantic-absence claim.
The prior52, callbacks, copies and data receive no new credit.

`npcCrouchRelease` adds the complete140 at retail `0x80089DE8`.
January's original map names it and its212-byte `CASRequestAction` callee.
Only genuine JAL64 and internal J72 fields vary across the five SF3 builds,
SF2 January and retail; first private and unchanged public C match all seven.
Disc4 has no strict140 counterpart or map label, not a proven semantic absence.
The routine follows input-address28, conditionally sets/tests state flags and
requests action12, then writes byte22=255 and clears stateword4 bit `0x100`.
Minimum32/natural4 input and23/natural4 state views are not original type,
capacity, ownership or runtime-safety guarantees. Callee212 and overlay
callers receive no new C credit.

`npcSetupHooks` adds the complete72 at retail `0x80079AEC`, independently
reconstructed from native code rather than imported C. Both SF2 prototype
maps name the72-byte function; strict whole-body identity, the canonical
object-address table and genuine JUNGLE3 caller were qualified before C.
The first ordinary private and unchanged public source each match all five
SF3 inputs plus SF2 disc4, January and retail with the pinned CDK/default-G0
profile. It saves the indexed object address, writes three raw argument words
in native order, then follows object-address28 and sets bit `0x40000` in
pointed word4. Minimum32/natural4 object and8/natural4 state views do not
establish original callback types, layout, capacity, ownership or runtime
safety. No data allocation or JUNGLE3 caller bytes receive new credit.

Nine authored C routines from the [SF1 decomp](https://github.com/zm2283145/Syphon-Filter-Decompilation)
at commit `179a45a02017f904ae8ce159f1c681fe4226aa0a` were adapted into
`src/recovered/`. SF1's PS1 build ledger marks those routines as exact
against SF1 retail. Their SF1 retail instruction bytes are also identical
to the corresponding SF3 USA retail bytes. The SF2 prototype `SYPHON.MAP`
also identifies eight of these as exact full intervals at separate addresses.
`EGSFrameLinkParent` was located by a unique full-function byte search from
SF1 retail; SF2 map evidence is not claimed for that routine.
The local prototype map and executable fingerprints are recorded in the
shared-function manifest.

SF1's natural C for `CameraDisplay` and `EGSHogGetBlockByName` now matches
complete SF3 retail bodies at `0x8002F404` and `0x800277AC`. Both SF2
prototype and retail bodies also rebuild exactly from the adapted sources.
The HOG routine calls the independently identified `strcmp` in each build;
its header and stack-frame views do not establish original declarations.
SF1's `EGSTextureCreate` adds a 100-byte exact SF3 retail body at
`0x80025EAC`. It calls the map-named `GsGetTimInfo` at the native address
for each build. The adapted C rebuilds exactly in SF2 January and retail and
all five SF3 executables; its 44-byte sprite record is an observed view.

SF1's prototype map also names the 16-byte `CheckCallback`, and its matching
ledger pins retail and prototype fingerprints. SF2's January prototype map
names `CheckCallback` at `0x800F2BD4`, followed
immediately by `SetIntrMask`. The same four-instruction unsigned-halfword
getter occurs once in each SF3 main executable, followed by the same
`SetIntrMask` instruction prefix. The adapted SF2 C matches the complete
16-byte function in SF2 January and retail and all five SF3 builds. Its
observed halfword is at `0x8011EAC6` in SF3 USA retail; the original global
declaration remains unknown.

SF2's January map also names adjacent camera setters
`GameCameraSetScrimFlag` and `GameCameraSetScrimFR`. Their complete 20-byte
sequence occurs once in each supplied SF3 executable and matches SF2 retail
byte for byte. The adapted C compiles exact in both SF2 builds and all five
SF3 builds. Only the flag byte at camera offset `0x132C` and the masked word
store at `0x1328` are established; the full camera type is unknown.

The SF2 January map names `EGSDisplayDeleteChar`, `EGSDisplayAddSprite`,
`EGSDisplayDeleteSprite`, and `EGSDisplayDeletePoly`. Their SF3 retail bodies
sit at `0x8001289C`, `0x800128E4`, `0x80012918`, and `0x800129C8`. Each
complete body is exact in both SF2 builds and all five supplied SF3 builds
with only its call target relocated. The callees are the already matched
SF3 `EGSListAdd` and `EGSListRemove`; the field offsets are bounded views.

SF2's January map also identifies `NPCGetGeneratorNumRemaining` and
`iCollisionGobjGetLowCeilingBox`. Each 28-byte retail function has one
corresponding body in every supplied SF3 executable. The NPC function reads
a version-specific table pointer and masks the count to 11 bits. The
collision helper follows observed pointer offsets; SF2's January prototype
uses a different box offset, so its body is evidence for the name rather
than a claimed byte match. Both adapted SF2 C functions rebuild exactly in
SF2 retail and all five SF3 builds.

Five later SF1 leads from its `reconstruction_batch25` research, committed as
`163ce1dc96b62eb44167326f1af2779cdf928530`, supply
`EGSDisplayDeleteMovie`, `EGSDisplayFogOn`, `EGSDisplayPointSourceInit`,
`EGSDisplayPointSourceParams`, and `EGSDisplayFlashlightParams`.
That research traces the algorithms to pinned upstream commit
`fd6cfe6512b384fba66d58790814fc4b544c28cb`; it is source attribution,
not a claim that the upstream commit itself certified SF3 matching.
Their complete named SF2 prototype intervals independently match SF3 retail,
and the adapted C reproduces all 88 bytes.
The 16-byte flashlight-parameter sequence also occurs inside the already
matched `EGSDisplayBuildLineF` at `0x80012DAC`. That interior suffix is not
counted again. The selected entry at `0x80017AE8` follows the mapped flashlight
init/frame sequence and has direct retail callers at `0x80014C60` and
`0x800479FC`.

The unpromoted `sf_EGSDisplayGetPointSector` source in
`src/xport/game_batch40.c` at SF1 commit
`d0c663884e46849438a3646ca7e3829b50a3bc83` supplies another algorithm lead,
not an SF1 certification. The independently recovered SF3 ABI takes both a
display and a position pointer and reads the list head at display offset
`0x8c`; it does not use the SF1 source's absolute global. Both named SF2
prototype intervals and all five SF3 builds contain the complete 208-byte
body, rather than the SF1 candidate's 212 bytes. Actual SF3 callers confirm
the second position argument. The C walks next-at-8 nodes, rejects missing
flag `0x01000000` and signed types -1/240, and returns the first object
strictly containing the point's signed X/Z coordinates, or zero. It compiles
exactly in each SF3 build without assembly or external global bindings.

SF1 commit `1e7c97e6b2b3cbdd3a24aa07dde35b56bb37aaf2` supplies two
more pinned-upstream algorithms: `EGSMemAvail` and `UnpauseTerrainStream`.
Both independently match full named SF2 intervals and compile exactly with
each SF3 build's actual GP and data bindings. The memory helper subtracts
two scalar words modulo 32 bits; it does not dereference either stored
address or use host pointer subtraction. The observed allocator-init
stores corroborate retail base/current words `0x80121b14`/`0x80121b18`.
The terrain helper clears only the pause byte at `0x80121f40` and cdError
low byte at `0x80117da8`, preserving neighboring bytes. The preceding
pause routine and actual consecutive pause/unpause calls corroborate its
entry and state byte. Its bounded absolute byte view needs the existing
PSX compiler profile and two empty memory barriers to preserve the original
store scheduling and return delay slot; these emit no instructions.
Neither helper's GP offsets are extrapolated between builds.
The same SF1 commit's `ClearMIDIMuteStatus` remains unpromoted: its
reproduced 36-byte signature has no full relocated-body hit in the supplied
SF3 builds or either named SF2 prototype. This is not a claim that every
possible compiler/layout variant is absent.

SF1 commit `969baeb2b1c8b845e5b9fc9738676b22a39a2550` supplies the corrected
`InterfaceSetRadarWorldRadius` algorithm, not its old constant-return draft.
SF3's complete body is 132 bytes rather than SF1's 124: it writes two adjacent
absolute halfwords instead of separate SDA views. Both full named SF2 originals
independently contain this 132-byte form. The adapted C compiles exactly in
all five actual SF3 builds. It wraps the input shift by five, performs signed
`98304 / divisor` and `-81920 / divisor`, writes both low halfwords only after
both divisions, and returns the full second quotient. The existing DIV
expansion retains the native BREAK guards, including wrapped-zero divisors.
`sf3_radar_scale[]` is only a minimum four-byte linked view, not an original
array declaration, allocation, or storage-extent claim. Retail's verified main
caller at `0x8005AA3C` passes 20; other JAL-shaped words outside the main-code
scope are not claimed as runtime callers. The same SF1 pin's `EGSDisplayGetHA`
already matches the existing 68-byte SF3 reconstruction and is not counted again.

SF1 pin `2bc0ef2833a935ba4e278ffd0f3b51ecd44562dd` supplies
`EGSDisplayHAStop`. Its complete 160-byte C module independently matches all
five actual SF3 bodies and both full named SF2 originals. It passes the full
selector to the existing HA lookup, returns 45 when absent, and conditionally
calls the payload's callback with three words: owner, `0x80000000`, and the
full value at payload `+36`. The node word at payload `+0` is reloaded after
the callback, not cached beforehand. Removal uses owner `+32`; subsequent
halfword/flag/link writes retain their observed order and mask `0xafffffff`.
The mutable payload view requires only 48 bytes and claims no original type,
allocation or host-safe guest-callback runtime.

Both real SDK targets are independently grounded in each build. GetHA's
already credited 68 bytes are unchanged. List removal is the existing 240-byte
C in three builds and an external-only 264-byte diagnostic variant in August
and NTSC demo; neither is called equivalent to the original 172-byte SDK.
No callback, SDK or caller gets extra C credit. The same SF1 pin's
HipMotionArray76 is already covered at `0x80016268` and was excluded before
new compiler work.

The **public, unpromoted** `sf_ParticleInitLifeColor` draft in
`src/xport/s/particle.c` at SF1 pin
`f6cc2a3d19ef08bac3bfa7cbd88e89bc354cf3ef` supplies another RGB-arithmetic
lead, not an SF1 C certification. Both full mapped SF2 SDK originals and all
five actual SF3 builds instead contain the same 88-byte camera-flag variant.
Its first natural PSX C form independently matches all seven complete bodies.
The source draft's sniper/weapon guards and return convention are not imported.

The routine reads the canonical camera halfword at offset6 before storing
the full life word. Flag `0x10` selects the signed nonnegative RGB-byte sum,
shifted right two then left eight; otherwise the full color word is retained,
including its high byte. Both remaining particle words are always cleared,
not only the single clear in the SF1 draft. It casts the existing incomplete
camera-array address to the existing minimum eight-byte flag view and reuses
all four known external particle words. No new camera alias, storage, original
particle layout, lifetime unit, helper C or formal return ABI is claimed.
The complete 24-byte NoInfrared neighbor corroborates the entry and is counted
only once. SF1's separately private 136-byte work was not read or searched.

| Name | SF1 retail | SF2 mapped prototype | SF3 retail | Exact bytes |
| --- | --- | --- | --- | ---: |
| `EGSAnimGetBox` | `0x800D8E60` | `0x80017E4C` | `0x80018284` | 80 |
| `EGSFrameLinkParent` | `0x800CBF10` | — | `0x801BCBA8` | 52 |
| `EGSHogGetBlockCount` | `0x800DFCD0` | `0x8002699C` | `0x800276B0` | 36 |
| `EGSMath_VectorINTtoFIX` | `0x800D94C8` | `0x80022378` | `0x800230E4` | 56 |
| `EGSMathINT_Solve2LinearEquationsIn2Unknowns` | `0x800DA52C` | `0x80022F40` | `0x80023CAC` | 148 |
| `TextComputeChecksum` | `0x800865BC` | `0x800A26B4` | `0x800AA56C` | 48 |
| `CobjAddCollisionBoxGobj` | `0x80073D88` | `0x800929EC` | `0x80099DC4` | 80 |
| `CobjRemoveCollisionBoxGobj` | `0x80073DD8` | `0x80092A3C` | `0x80099E14` | 32 |
| `SpriteSetMultiXY` | `0x800398A8` | `0x80054394` | `0x80057E04` | 120 |
| `EGSDisplayDeleteMovie` | `0x800C7A8C` | `0x8001271C` | `0x8001281C` | 24 |
| `EGSDisplayFogOn` | `0x800CB570` | `0x80015C50` | `0x80016110` | 16 |
| `EGSDisplayPointSourceInit` | `0x800CD608` | `0x800174FC` | `0x800179B8` | 20 |
| `EGSDisplayPointSourceParams` | `0x800CD624` | `0x80017518` | `0x800179D4` | 12 |
| `EGSDisplayFlashlightParams` | `0x800CD724` | `0x8001762C` | `0x80017AE8` | 16 |
| `EGSDisplayGetPointSector` (adapted) | `0x800CCCD4` (lead) | `0x80016C1C` | `0x80017108` | 208 |
| `EGSMemAvail` (adapted) | `0x800DE3FC` | `0x80025534` | `0x80026264` | 16 |
| `UnpauseTerrainStream` (adapted) | `0x80082EC0` | `0x8009F95C` | `0x800A74BC` | 20 |
| `InterfaceSetRadarWorldRadius` (adapted) | `0x8003B2A4` (124-byte lead) | `0x800558B8` | `0x8005934C` | 132 |
| `EGSDisplayHAStop` (adapted) | `0x800CB994` | `0x80015F8C` | `0x8001644C` | 160 |
| `ParticleInitLifeColor` (adapted) | public draft only; unverified | `0x8006A4CC` | `0x8006F95C` | 88 |
| `EGSDisplayPointSourceOn` (adapted) | public draft only; unverified | `0x80017524` | `0x800179E0` | 88 |
| `GsInitCoordinate2` (native branch) | `0x800E90D4` | `0x800EDBB8` | `0x800F6D60` | 112 |
| `EGSDeviceGraphicsSetColorMode` (adapted) | public draft only; unverified | `0x80020DD8` | `0x80021F24` | 44 |
| `EGSDeviceGraphicsGetResolution` (adapted) | published native getter | `0x80020E3C` | `0x80021F88` | 32 |
| `EGSFrameGetOrientation` (native adaptation) | `0x800DC730` | `0x800249EC` | `0x80025758` | 80 |
| `EGSFrameGetLocalZ` (native adaptation) | `0x800DCB6C` | `0x80024C70` | `0x800259DC` | 80 |
| `EGSFrameGetLocalAxes` (adapted) | public draft only; unverified | `0x80024CC0` | `0x80025A2C` | 176 |
| `EGSMathINT_ValueGetScaleForMultiplication` | `0x800DA5C0` | `0x800232E4` | `0x80023D40` | 104 |
| `EGSMathFIX_VectorGetXZComponent` | `0x800DA15C` | `0x80022FF0` | `0x80023A4C` | 100 |
| `EGSGeometryFIX_VectorGetAngleFromXZPlane` | `0x800E0C00` | `0x80027924` | `0x80028150` | 84 |
| `EGSGeometry_VectorGetXZAngleFromZAxis` | `0x800E0D14` | `0x80027978` | `0x800281A4` | 64 |
| `EGSGeometry_ReverseTransformVector` | `0x800E2338` | `0x80028830` | `0x800290F0` | 40 |
| `EGSTextureSetSpriteTransparency` | `0x800DE31C` | `0x80025764` | `0x800261C0` | 108 |
| `EGSMath_ValueModulus` | `0x800D92F0` | `0x800225A0` | `0x80022FFC` | 132 |
| `CameraDisplay` | `0x80018388` | `0x8002EBCC` | `0x8002F404` | 76 |
| `EGSHogGetBlockByName` | `0x800DFD64` | `0x80026E88` | `0x800277AC` | 332 |
| `EGSTextureCreate` | `0x800DDD24` | `0x80025450` | `0x80025EAC` | 100 |
| `LevelGetGameObjectMatrix` | `0x8001704C` | `0x8002D570` | `0x8002DE28` | 140 |
| **SF1-sourced subtotal** | | | | **3,256** |

`LevelGetGameObjectMatrix` copies the 32-byte matrix at offset 4 of a
76-byte level object record, after checking the object index against a
GP-relative count. The adapted SF1 C compiles to the complete 140-byte
body in SF2 January and retail and all five supplied SF3 executables.
The SF2 January map supplies its name and boundary. The observed offsets
support this limited record view, not an original full structure definition.

SF1 recovered the signed-magnitude threshold routine in C. Both SF2
prototype maps name the same complete 104-byte function; unique aligned
bodies in SF2 retail and all five SF3 builds retain its instruction shape.
The adapted C compiles exactly in both SF2 prototypes, SF2 retail, and all
five SF3 builds. SF1 reports exact retail and prototype builds as well.

Four SF1 recovered geometry routines also retain complete mapped shapes in
both SF2 prototypes, SF2 retail, and all five SF3 main executables. Their
adapted C rebuilds each 100-, 84-, 64-, and 40-byte body exactly at those
eight SF2/SF3 placements. Call targets and each full body are pinned in the
manifest; the callee implementations receive no additional credit here.

`EGSTextureSetSpriteTransparency` and `EGSMath_ValueModulus` are further
SF1 C adaptations. Both SF2 prototype maps name their complete functions;
SF2 retail and all five SF3 builds retain unique aligned bodies. The pinned
compiler rebuilds the 108- and 132-byte SF3 bodies exactly. The modulus
build requires the recorded division expansion flag.

The complete **public, unverified** `sf_EGSFrameGetLocalAxes` algorithm in
SF1 pin `e4a31f786e1a4c5de15f98fe134d35134c256ec3`,
`src/xport/game_batch32.c`, supplies the combined-axis getter. This is source
attribution, not an SF1 native-C certification. Guest adapters, marker macros,
host-volatile operations and inferred guest views were not imported. The first
plain native adaptation matches the complete176 bytes in all five actual SF3
builds and both whole named originals using the default CDK/G8/G0 profile.

The full176-byte entry and independently unique260-byte `iCameraScale` caller
establish the five native pointer words: frame, relative frame, X, Y and Z.
The caller stores its local Z pointer at stack+16 before the call; the callee's
64-byte frame reads the same fifth word at its new stack+80. The guest variable
name `a9` is not treated as an argument number. Only genuine named JAL fields
vary in the complete caller shape; its multiply constant remains unchanged.

After calling the real500-byte matrix provider, the getter ignores its result,
sign-extends matrix halfwords0/6/12 to X, then2/8/14 to Y, then4/10/16 to Z,
and returns0. Each mandatory output has only the observed minimum12-byte view.
The existing minimum32-byte local matrix is justified by the actual provider's
store at+28, not stack padding; unknown18/19 are not initialized or assigned
an original purpose. Existing views and provider APIs are unchanged, and the
canonical Z getter is counted once. No null guards, snapshot copies, units,
normalization or original type/allocation claims are added. The provider's
private nonmatching C remains uncredited; neither caller nor SDK gains C credit.

SF1 pin `dfe9c8aec2e00c10f82417165e4afc7dc421968f` supplies only the complete
native GetOrientation and GetLocalZ definitions plus minimum view declarations,
not the guest/volatile adapters or matrix provider C. Each adapted complete
80-byte source matches all five actual SF3 entries and both whole named
originals on the first natural default CDK/G8/G0 compilation.

Both forward full frame/relative addresses and a local buffer to the genuine
matrix provider, then sign-extend halfwords at offsets4/10/16 to three ordered
fullword output stores. Orientation preserves the provider's full result;
LocalZ deliberately ignores it and returns0. Mandatory outputs receive no
invented guard, angle unit, normalization, narrowing or formal ABI claim.

The unique complete500-byte provider, canonical TransposeMatrix64 calls,
closed internal jumps and reviewed data-address relationships independently
ground identity. Its actual store at output+28 proves a minimum32-byte local
matrix view, rather than inferring a buffer size from stack-frame padding.
The unused halfword at18 is not claimed initialized or original padding.
The vector view is exactly the observed minimum12-byte output. These are
authored access views, not original allocation/type/capacity declarations.
The provider's minimum18-byte engine-identity source address is independently
distinct from SDK GsIDMATRIX; no data-value equality, runtime identity or
immutability is inferred. Provider500 and SDK references receive no new C credit.

SF1 pin `837a8b8f606d87701b4f7a0be51aaa08cade607c` supplies only the
published native resolution getter and retained color-mode draft as
algorithm leads. The latter is explicitly unverified SF1 source, not a
certificate or new SF1 exact-reuse claim. SF3's own color getter and
resolution setter complete an independently unique 132-byte group in
all five actual SF3 images and both whole named originals.

The unchanged plain C matches all seven complete modules using the
existing CDK/G8/true-SDA profile. The initial forced-G0 profile expanded
absolute loads and did not match; no source, return ABI, volatile, padding,
new compiler flags or matching-policy workaround was introduced to fix it.
SF1's volatile guest-output compatibility operations were not imported.

Both original maps independently identify `gScreenWidth`, `gScreenHeight`
and `mColorMode`. The two genuine setter calls reach the independently
relocated 220-byte ReInit reference, whose signed-halfword reads and
halfword writes corroborate the dimensions and whose fullword read/write
corroborates color. Its explicit fullword zero result corroborates the
authored word-preserving setter boundary, not an original formal API.
That reinitializer, its SDK calls and ClearScreen remain reference-only.

An aligned minimum six-byte access view reads only width at2 and height
at4, without touching its unknown prefix or claiming an original struct,
flag type, allocation or whole-global extent. SetColor forwards signed16
current dimensions and the **full** input mode; SetResolution forwards
both **full** input dimensions and the current full color word. Both
forward the callee result. GetColor writes the full color word through a
mandatory output and returns0. GetResolution preserves width-load/store
before the height reload/store, including output aliases, then returns0.

SF1 pin `f73e24ba3d7d40a185c73f9f52c70c3079045483` supplies the new native
aggregate `GsInitCoordinate2` branch. Its first natural PSX/default-G0
build matches all five actual SF3 112-byte bodies and both whole named
SDK originals. The complete shape is unique in each actual image; only
one reviewed matrix-address LUI/ADDIU pair changes. Both original maps
independently name `GsIDMATRIX`, which is not the engine identity matrix.

The target copies 32 bytes to output+4 in three/three/two-word load/store
groups, stores the full parent word at72 and clears the full flags word.
Unsigned parent at least2 reloads output.parent72 after the flag store and
writes the full output address to that parent's child76. The mutable
32-byte matrix and 80-byte coordinate are authored minimum access views,
not original SDK declarations or allocation extents. The authored void
API takes two full guest-address words; scratchV0 is not a return contract.
Only the native branch is imported, not portable host-overlap behavior,
guest compatibility wrappers or retained nonmatching scalar forms.
The seven file-side matrix snapshots are all zero, not evidence that the
runtime identity matrix is immutable or zero. No matrix data is embedded.

The point-source enable algorithm comes from the unverified retained
`sf_EGSDisplayPointSourceOn` in `src/xport/game_batch148.c`, pinned at SF1
`1c2717db91edbd2b3147a9c2bba78e3719999f93`. Its draft marker is not an
SF1 actual-executable certificate or original physical-source attribution.
The adapted enable body and independently reconstructed disable body
form one complete 160-byte source module, freshly exact in all five
actual SF3 builds and both whole named originals with natural PSX C.
Enable rejects an existing node or zero frame, otherwise stores the full
list-add result and returns 1 even when that result is zero. Disable
removes the saved node before clearing it and returning 1; a zero node
returns 0. Only the observed two-word light prefix and shared four-byte
list head are exposed. Genuine remove targets in August and NTSC are
external-only roles, not extra ListRemove C credit.

The later [SF2 decomp](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project)
at commit `d377b6e7d5f9dccf1d8b7ed3ddf393fc252d6b50` has seventeen exact
SF2-specific retail routines, plus shared SF1-derived routines. Fifteen of the
SF2-specific routines have unique exact full-function matches in SF3 retail.
Four further SF1-derived routines in SF2 also match SF3, including `EndFlash`
which was already reconstructed here from the map. Their C compiles exactly
for SF3. The SF2 decomp independently confirms the three SF3 camera functions,
`CollisionGetHumanSphereCenter`, and `IsWideDoor` previously reconstructed here.
The remaining two, `SniperModeHasCursor` and `SniperModeHasScope`, are not
raw-identical in SF3. Their later SF3 adaptations are described below.
The later SF2 commit `b263a8916c2c5250d91a8c9df2e870f80e0a568d`
supplies `SpriteInit`, whose complete retail body also matches SF3.
Commit `c0ed4076c7970eadfeb3f789ada2f250d93c9db9` supplies the
matching `iDamageGetDir` body.
Commit `0eee9223bf485a7f6bc1f25e4bec402a279ae2d4` supplies
`GameVelocityToMilesPerHour` and `snd_GetDopplerPitchMod`. Their complete
SF2 retail hashes each have one aligned SF3 hit in all five builds.
Commit `7250b7df5bbe8773bdc4c8e48fb2987e94c0dc1d` supplies
`GetHighestSetState`, whose 108-byte SF2 retail body is identical in SF3.
Commit `6c09a53e5a1ec18c87314efc2b9ca19d34a1e7d7` supplies
`iGameCameraScriptedCamCollapsePathToSinglePoint` and
`iTextAnimateStringOff`. Both complete SF2 retail bodies are identical in SF3.
Commit `889e0c989e39e9fc466846914d0666a8f8c30fbf` supplies
`EGSMiscMemset`, whose 68-byte SF2 retail body is identical in SF3.
Commit `f150de5ff4cb62f366c220c849da78d024729601` supplies the source
for `EGSDisplayBuildPoly3F`, `EGSDisplayBuildPoly3G`, and
`EGSDisplayBuildLineG`. None of those SF2 retail bodies is byte-identical
to SF3: each SF3 routine additionally clears the packet's first word.
The line builder also has a different final store order. The adapted C
rebuilds all three complete SF3 bodies exactly, and each body has one aligned
hit in each of the five supplied SF3 executables. The prototype addresses
below refer to the fingerprinted SF2 `disc4` map used by this manifest,
not the January map used by SF2's packet reconstruction.
Commit `3d20537a30138b75bde6a61f9c6ec7b75bd7795b` supplies
`EGSDisplayBuildPoly3FT`, `EGSDisplayBuildPoly4F`, and
`EGSDisplayBuildPoly4G`. These also need the SF3 first-word clear; their
adapted bodies compile exactly and each occurs once in all five SF3 builds.
Commit `81ce8f49ec91ab66377ed792287087ef093f3dee` supplies
`NPCPathDeltaToAction`; commit `1dc1e8c9f6cfc9140dee373354f0ad8687341f15`
supplies `NPCDeltaToPathPoint` and `iMovementGobjUpdateMovement`.
Their complete SF2 retail bodies each have a unique aligned exact hit in
all five SF3 builds, and the transferred C reproduces those SF3 bytes.
Commit `82fb6c677f3a2670ec534d526ac7a836ae63216c` supplies
`iGameCameraScriptedCamGetMidPoint`. Its 144-byte body is identical in all five
SF3 builds. The signed 16-bit coordinate pairs are summed in full-width
temporaries and divided by two with truncation toward zero; operand constraints
retain the retail register allocation and full-width loads.
The earlier `81ce8f49ec91ab66377ed792287087ef093f3dee` also supplies
`EGSDisplayBuildPoly4FTrans`. As with the other packet builders, SF3 adds a
first-word clear, producing a 104-byte body. The adapted C compiles exactly
at the addresses of all five SF3 builds. Those regional bodies are not
raw-identical: the direct jump at function offset `0x50` relocates to each
build's own return sequence at offset `0x60`. The manifest records each
regional hash and this relocation rather than claiming identical bytes.
Commit `06881857b098bab5f8b01f5a1fc580f0836f03ef` supplies
`MovementGobjRegisterCharacterFacing`, `iObjectRestorePosition`, and the
starting C for `imovementGobjIsFrozen`. The first two full SF2 retail bodies
are identical in SF3. The frozen check is not: SF3 tests the object's `0x0c`
pointer first and additionally freezes when the owner's `0x18` pointer is null.
The adapted SF3 body is 120 bytes, not SF2's 104.
The facing routine has no same-named entry or identical complete body in the
fingerprinted SF2 `disc4` prototype. Its named interval is instead verified
against the separately fingerprinted January `disc8_1` prototype, explicitly
marked below and recorded in a separate manifest address field.
Commit `63ace670ae291ef8273b65ff3885043b4efd51c7` supplies the bounded
`EGSDisplayPointSourceFrame` adaptation of SF1's upstream-reuse C.
The original SF1 definition is separately pinned at
`d0c663884e46849438a3646ca7e3829b50a3bc83`.
The eight-byte body has one full hit in each SF3 build, between the already
recovered point-source init and parameter routines. No direct retail `JAL`
targets this helper; its entry identity rests on the full named SF2 intervals,
unique body, and neighboring matched functions, not an assumed call site.
Commit `55158bf5b7f0692437091c82fdea5dd643c00d42` supplies seven more
short-helper sources. Brightness, camera collision, pivot height, and pickup
ID extraction transfer unchanged. `SniperModeHasZoomScope` instead reads the
SF3 mode word at `0x21c`, not SF2's `0x204`. Both joystick helpers follow the
owner's input pointer at `0xf4`, not SF2's `0xdc`. The three adapted bodies
compile exactly, and all seven SF3 bodies have a unique full hit in each of
the five supplied SF3 builds. The similarly small infrared-model registration
lead remains uncounted: a same-shaped GP store is not sufficient to establish
the SF3 function and global identity.

Commit `4396b374b4211d607afe53fe8d2183ea18b61705` supplies
`GameSysIsTime`, originally from SF1 commit
`d0c663884e46849438a3646ca7e3829b50a3bc83`. Its unsigned subtraction
intentionally wraps before comparing elapsed ticks with the duration.
The SF3 retail counter at `0x80122354` is decoded from the helper's absolute
load and corroborated by the incrementing load/store at
`0x8002B198`/`0x8002B1A8`, the mapped neighboring table-hook/update sequence,
and direct callers at `0x800400DC` and `0x80086490`.
Each regional helper independently compiles to all 28 original bytes with
genuine `R_MIPS_HI16`/`R_MIPS_LO16` data relocations. These are not raw-identical
regional bodies, and no global address is inferred from another build's GP:

| Build | `GameSysIsTime` | `gExeTick` |
| --- | --- | --- |
| USA retail | `0x8002D2A0` | `0x80122354` |
| August prototype | `0x8002DFC4` | `0x801244E8` |
| October prototype | `0x8002D370` | `0x8012247C` |
| NTSC demo | `0x8002DA2C` | `0x80122E64` |
| PAL-S demo | `0x8002CEA8` | `0x80120CBC` |

The two earlier sniper predicates from `d377b6e7d5f9dccf1d8b7ed3ddf393fc252d6b50`
are now adapted alongside the zoom-scope helper. The cursor predicate accepts
modes 7 and 1. The scope predicate accepts modes 2, 3, 6, and additionally 4
in SF3; its complete body is 68 bytes rather than SF2's 56. Both have direct
retail callers, unique complete bodies in all five SF3 builds, and exact
independent C rebuilds at each regional address.
All three SF3 predicates use the mode word at state offset `0x21c`.
The named disc4 prototype instead uses `0x47c4`; January and retail SF2
use `0x204`. Neither prototype offsets nor SF2's scope conditions can be
copied blindly.

Commit `0ce35148067d71a3e2e3ea7fd1e95ae6853ca2d2` supplies
`iCollisionAugmentBox` and `CollisionClearFakeFaces`.
The box helper extends the lower coordinates for negative deltas and upper
coordinates for positive deltas, preserving modular 32-bit addition.
Its register bindings and empty constraints retain the branchless masks.
The fake-face helper unlinks 48-byte entries and clears their count.
SF3 follows the owner's storage pointer at `0x120`, not SF2's `0x108`;
the count remains at storage offset `0x1f78`.
The complete 152-byte source interval is verified against January SF2.
The disc4 named interval is only 148 bytes and is not claimed as that same body.
Both full SF3 bodies have a unique hit and exact independent C rebuild in
each of the five supplied executables.

Commit `b4bd48348800d2ba1a6c7d545a1ab666c15fc373` supplies the fixed-camera
lookup, pure-strafe predicate, and two SDK matrix helpers.
SF3's camera list head is at `0x14ec`, not SF2's `0x14a0`.
The joystick variant changes only the owner's input pointer to `0xf4`;
the nested input-mode word at `0x1f4` and movement flags at `0x154` do not move.
Both variants use the pinned PSX compiler profile.
`TransMatrix` captures all three translation words before writing matrix
offsets 20, 24, and 28. Its 36-byte C body excludes the twelve following zero
padding bytes. `TransposeMatrix` preserves the packed word/halfword overwrite
order, including in-place behavior and the final signed halfword load.
All four full bodies have unique hits and exact independent C rebuilds in
each SF3 build.

Commit `c4756b0ee21beef85ffd58b9399f9cd37f086350` supplies four CD-position
converters and `npcIsPosInThisDirection`. The signed 260-byte `CdIntToPos`
and unsigned 216-byte `snd_CDLongToPos` retain different division semantics;
their initial sector addition explicitly wraps to 32 bits.
`CdPosToInt` and `snd_CDPosToLong` share the same 128-byte decoder code but
are genuinely separate entries. Named prototype ordering, the unique signed
encoder immediately before the SDK decoder, the unique unsigned encoder
immediately after the sound decoder, and distinct direct callers establish
their identities in every SF3 build. Neither is an interior suffix or a
second name for the same address. Twelve zero padding bytes after the SDK
decoder are excluded.
The NPC helper flattens the position delta's Y component, normalizes it through
the independently bound `GTEMath_VectorNormal`, and returns the signed low
word of the XZ dot product, not a Boolean. Its empty memory constraint retains
the intermediate Y write; widened products avoid signed multiplication
overflow before explicit 32-bit truncation.
All five full C bodies independently compile exactly in each SF3 build.

Commit `6e6ae29fec24161a90624b78fa502788a1f8d711` supplies
`PhysicsGobjDampenRotation`, `iInterpColor`, `iUseUpdateStringData`, and
`iPickupUpdateData`. All four complete named intervals and C bodies match
unchanged in every SF3 build. Rotation damping preserves six object-at-`0x0c`
pointer loads, modular sums/updates, and three real calls to
`EGSMathFIXMul` at `0x80010654`. That independently inspected 68-byte
external callee rounds signed fixed-point products toward zero; it is
bound but not reconstructed or counted here. The volatile pointer views
preserve observed loads, not a proven original volatile declaration.
Color interpolation preserves reflected phase, signed division, signed
low-word products, the fourth byte, and the signed stack-address comparison;
it needs `--expand-div` and nonemitting register constraints.
The string-data helper loops and places its tail using the decremented
count. The pickup helper instead retains the old count for both, intentionally
copying its sentinel before clearing the old tail. Their array offsets,
store order, and distinct sentinel materializations remain unchanged.

Commit `d594a8e19ec2e4de85296dd03a6ab18637389836` supplies
`SaveVerifyData` and `EGSGeometry_GetDistancePoint2Plane`. SF3's verifier
checks 3,934 payload words, rather than SF2 retail/January's 3,294 or the
older mapped prototype's 3,198. The full 88-byte comparison differs from
SF2 retail only in the pointer-end addend (`0x3378` versus `0x3d78`).
The XOR trailer precedes the wrapping 32-bit sum trailer. Retail, August, and
October independently rebuild exactly; neither demo has this full body,
so no demo match is recorded.
The 176-byte plane helper transfers unchanged in all five builds. It calls
the independently bound signed fixed-point multiplier three times, stores
the wrapped sum through its output argument, and returns zero. Its empty
operand constraint retains the earlier products across the third call.

The existing SF2 `joystick_strafe.c`, pinned at its last source change
`889e0c989e39e9fc466846914d0666a8f8c30fbf`, supplies
`JoystickGobjIsStrafeKeyPressedAndInPureStrafe`. SF3 changes its owner input
pointer from offset `0xdc` to `0xf4`; the input byte at `0x1a` and unsigned
mode check for 2/3 at `0x1f4` remain unchanged. The bounded 32-bit pointer
adaptation reproduces all 56 bytes in every SF3 build.

Commit `46dfd43a7f58ead1896a78ca31c4c2b929bfdad7` supplies
`EGSGeometry_VectorProjectOnPlane` and `iAnimateFrameSaveOffLocalMatrix`.
Both full named prototype intervals transfer unchanged and independently
compile exactly in all five SF3 builds. Actual callers establish both
entries. Projection retains six calls to the independently bound
`EGSMathFIXMul`, the wrapping dot-product sum, stack coefficient reloads,
and vector-minus-scaled-normal stores. The matrix helper reads the 32-bit
address at frame offset `0x20`, performs two sequential 16-byte copies,
negates odd rotation halfwords and Y translation modularly, and preserves
unchanged stores and copied padding.
The same commit's 248-byte reflection body has no full exact hit in the
supplied SF3 builds. The actual interval after plane-distance has different
instructions, and a shared prologue with projection does not establish a
reflection entry. That source lead remains unpromoted.

Commit `b48795b378cc7259689b5299a76729598f13b3ae` supplies
`EGSMath_VectorGetModulusAndNormalize`. Its complete 160-byte body and C
match all five SF3 builds. Four input words are copied before normalization,
then three signed fixed-point products are summed with 32-bit wrapping.
The return keeps a signed-positive sum and otherwise returns zero.
An authored volatile local retains the observed otherwise-unused stack
spill; it does not establish an original volatile declaration.
The external normalizer at `0x80010b14` is not counted as reconstructed C.
Its 304-byte mapped body differs from January only in the signed lookup
table displacement at `0xe4`, not in the algorithm. All 384 observed bytes
of January's `_nrm_dat` interval independently match each actual relocated
SF3 table. The manifest records these addresses and the table fingerprint;
the external normalizer bodies are not claimed as raw-identical.

Commit `0990b02829e69e46e60e7aa959d6bc70a0a11848` supplies
`iJoystickGobjShouldAllowTurning` and its byte-pointer bit-test macro.
The full named January interval and all five SF3 bodies are identical,
with actual result-consuming callers. The older disc4 prototype has
neither this exact map name nor this complete 248-byte sequence.
The C rejects initial type 5, then the bit-29/clear-41/clear-40 condition,
then type 16 through a separately reloaded object-at-`0x10` pointer.
Each bit test retains the unaligned byte-pointer adjustment before its
aligned 32-bit read. The imported macro evaluates each input once and
stays local to this source; existing SF3 helpers need different loop or
register constraints. Empty compare/result constraints retain the exact
shared return without emitted instructions. Volatile pointer views
preserve the two observed loads, not a proven original volatile type.

Commit `acc10d65f3e2494dfcf1427a9c47e99d26c73774` supplies
`JoystickGobjIsInFastWalkBack`. Its only nonrelocation change in SF3 is the
independently observed owner input-pointer load from `0xf4`, not `0xdc`.
The helper requires one of two eligible actors, state byte `0x0c` equal to
one, a nonzero low byte of the actual `JoystickGobjIsInFullRetreat` return,
and input byte `0x211` not equal to two. The cast is deliberately not a test
of the full return word. The full 148-byte interval is named in both original
prototypes, and the complete SF3 variant is unique in each build with actual
callers and a call to its already verified FullRetreat entry.
All five C rebuilds match independently using actual per-build actor words
and call bindings; these bodies are not raw-identical. The three imported
empty constraints preserve the call-result/comparison/shared-return schedule.

Commit `c42eb234ca8eb2c65193f2a2666f4a76543bc0c4` supplies the two
additional heap accessors, without replacing the allocator bodies already
reconstructed here. `EGSMemSetHeap` stores the supplied guest address, and
`EGSMemGetHeap` returns that scalar word without dereferencing it.
Both original maps name the complete 12+12-byte pair. The fully bound
pair is unique in each SF3 build, with actual setter/getter callers and
current-word storage independently corroborated by the allocator init.
The setter retains the imported empty memory barrier. Both C bodies
compile exactly in all five builds with their actual GP/cursor bindings.
Although SetHeap and the preceding release Free have identical bodies,
their different mapped entries and separate actual callers establish
both identities. Larger August/NTSC Free variants are not reclassified.
That accessor transfer does not itself credit the following ListInit body
or adopt the peer neighborhood length.

Commit `329484b0b5a63eca602154babcb03f4b7d508fc4` supplies the natural
`EGSListInit` form and its matching PSX compiler profile. Initial independent
SF3 trials under CDK produced a shorter pointer-induction loop, not a match.
The pinned form with an empty final memory barrier matches SF3 after two
independently observed changes: 910 nodes rather than 880, and value marker
`0xbadbadff` rather than zero. This is a 164-byte variant, not SF2's 156.
The code clears only the halfword count, links the fixed 12-byte nodes
in both directions with null endpoints, writes each marker, then sets the
head word. Conditional indexing never forms a preceding out-of-array pointer.
The existing bounded node's offset 4 is the previous link for this pool.
All five full bodies are unique and independently C-exact with actual
pool/cache/count/GP bindings and both relocated internal jumps.
The minimum observed pool is 10,920 bytes; no pool contents, original
allocation declaration, dynamic allocation or extra callee C are inferred.

Commit `c489c93fed85a6d6815893ce7747aae79dba7f2f` supplies `EGSListAdd`,
`EGSListAddToEnd`, `EGSListRemove`, and `EGSListFlush`. Actual SF3 Add/End
and Flush are complete 100/156/88-byte relocated matches in all five builds.
The first two use explicit assembler `-G8 --dont-force-G0` for the correct
extern-aware load hazards; Flush uses the existing PSX compiler profile.
Both insertion helpers preserve the unconditional free-successor previous
write and wrapping halfword count; End returns the list head, not necessarily
the new node. Flush saves next before the actual Remove call.

SF3 Remove is instead a 240-byte variant: after the original address gates,
it additionally calls the already verified `EGSListFind(list, node, 0)` and
returns without mutation when the node is absent. Next is saved before that
call, but the previous-node update reloads node's next afterward. The adapted
C preserves both accesses and the unconditional old-cache previous write.
It matches retail, October and PAL-S exactly. August/NTSC have 264-byte
variants with an additional missing-member diagnostic call; those remain
external Flush callees, not C-matched Remove bodies. Their full bounds and
hashes are recorded separately. No SF2 172-byte Remove equivalence, added
marker store, or guessed uniform function shift is claimed.

Commit `9cce0e33b771c2b9cbbb21304bd7bd5d707f8e31` supplies three more
complete bodies. `EGSMiscBitCopy` selects forward 1/2/4-byte units from both
pointers' low alignment bits, copying whole units while the signed bit count
is positive. It rounds the final unit up rather than copying a partial bit
tail, and it is not memmove. Existing PSX compilation reproduces all 212 bytes
with each build's internal jumps, without data or external bindings.

`SysSetMusicExciteLevel` and `SysUpdateMusicExciteLevel` bind the already
verified SF3 signed-word/store-only sound pair. The updater reads the full
word, compares signed target, subtracts 5 modulo 32 bits when lower, compares
again, and narrows only before calling Set. Both wrappers use a minimal void
side-effect interface, not a claimed original return contract. Their 32/84-byte
bodies and actual caller/callee graph independently match all five builds.
SF1 commit `c62bcad114ccfa62053410b199130ab1ae9a2de0` supplies the original
algorithm lead through SF2; SF1's byte getter and result-returning setter
remain distinct. No callee, global, or source-lineage credit is duplicated.

Commit `5a32820181365b39025356599091fab50de7f258` supplies `FileCloseFog`
and `EGSFileGetBufferSize`. The first checks the observed header word, calls
the actual `EGSFileClose` with the separate file-pointer slot's address,
and clears the header regardless of close status. Both raw original maps
name `gFogFilePtr` and `gFogHeader`; those are distinct from `fogHeader`.
The SF3 aliases are minimum separate four-byte views, not a combined object.
The full 128-byte Close callee was initially external-only; its separately
verified C is now counted once below.
The size helper returns 1 without writing for either null pointer; otherwise
negative signed slot word `+8` copies raw size, while a nonnegative word rounds with
wrapping add-2047, logical right-11/left-11, then returns 0. Both complete
48/80-byte bodies are unique and C-exact in all five actual builds with
their independently decoded GP/data/callee and internal-jump bindings.

Commit `97e61240cda458206cba36d5997ff99cddf78c68` supplies `FindFreeFile`
and `EGSFileClose`. Both complete 136/128-byte bodies independently compile
exactly in all five actual SF3 builds. The allocator initializes only word
`+4` of five 20-byte slots, descending from offset 80, with `0xCACACACA`;
it claims the first ascending marker by clearing only that word and returns
zero if full. The 100-byte array and separate initialization byte are
independently decoded per build. `SfFileSlot` is a bounded stride view, not
an original complete structure. The PSX profile retains the pinned source's
one empty tied-marker constraint, without fixed registers or emitted opcodes.
Close returns 1 for a null root/handle, pauses only when the streaming byte
equals exactly 1 and the handle equals the stream word, reloads the handle
after the call, marks word `+4`, clears the root, and returns 0.
The pause entry is identified from actual callers and a verified 96-byte
entry prefix, not a 96-byte function: both original maps allocate 336 bytes.
Full pause equivalence and callee C credit remain unclaimed. The actual open
caller passes 0 and tests the full returned word, while Close passes 1 and
ignores it; the authored status interface does not claim an original C type.

Commit `ec7e2f046eefe87ccfa5624f291a73d7e83e0b12` supplies
`fileSetCdLocation`, `EGSFileRewind`, and `fileCallErrorCallback`.
All three complete 152/132/40-byte bodies compile exactly in all five actual
builds, without assembly or constraints. The retry loop preserves its
status-first condition and postincrement, tries command 2 with file `+12`,
and calls command 21 only after result exactly 1. Any final nonzero status
returns 0; ten failures call the actual error callback with 37 and return 37.
Rewind returns 1 for null, 4 for negative slot word `+8`, and pauses on byte flag exactly
1 without Close's stream-handle identity test. Its alignment-one four-byte
copy from `+0` to `+12` retains the observed ULW/USW sequence; size `+4`
resets word `+16`, then the real retry status is returned.
The callback wrapper forwards the full word only when its separately
decoded callback slot is nonzero, without a fabricated default handler.
The actual SDK `CdControl` binding is independently grounded by both full
316-byte named originals and unique actual bodies, allowing only six
decoded data accesses and three calls. This is binding evidence only;
neither SDK C nor its nested target adds reconstructed bytes.

Commits `b79ddf7ab824fe018267817518e538c8f2104d15` and
`47327968c55c1600d70c74fc32cce6ecfc138563` supply the complete
400-byte `EGSFileOpen` and 404-byte `EGSFileRead`. Both independently
compile exactly in all five actual SF3 builds. Open propagates the full
pause status before allocation, searches at most five times, and frees the
marker/clears the root before errors 5 or 4. Search return nullness selects
success, but fields come from its caller-supplied 24-byte local descriptor;
the original complete descriptor type remains unknown. Seek failure leaves
the allocated handle intact. The actual SF3 initializer proves slot word
`+8` is the CD-open last sector, computed from start sector plus the wrapping
unsigned rounded sector count minus one, not a recovered kind enum.
Other signed/sentinel paths retain raw word tests without inferred meanings.
Read preserves the original invalid-input zero store even for a null output
pointer; this is not a safe host API. It floors requests, caps reported bytes,
rounds remaining sectors with wrapping arithmetic, and retries up to ten
times. `CdRead` uses mode 128 and its return is ignored; `CdReadSync != -1`
is the success predicate. Success advances location and subtracts reported
bytes; failure clears the output and dispatches/returns 36.
The existing PSX profiles are retained, including Read's bound result and
one empty tie. Whole search/SDK Read/Sync intervals of 248/412/260 bytes are
independently grounded with decoded data/calls and closed relative jumps.
Search was initially external-only and is subsequently reconstructed below;
the SDK bindings add no C credit. Pause still has only entry-prefix identification;
previously reconstructed converters and dispatchers are not counted again.

Commit `8cda0e5fac6f773614ec23616154e833b28d1b84` supplies the natural
164-byte native `JoystickIsDirInputDeactivated` body. SF3 independently
binds its own owner input at `+0xF4` rather than SF2's `+0xDC`, retains
the full-word and exact-byte tests, and tests the inverse low byte of its
already verified turning helper. The final input byte is read only after
the call. All five full C bodies match; each has three actual callers that
mask the returned result then branch. The SF2 pin's SF1 common-result
ancestry (`5227ab2e52075b5c8fe5ad3819e0c304c71f8ada`) is retained, not
counted again. Neither SF1's 104-byte global API nor the older SF2 disc4
104-byte per-object variant is asserted equivalent: the latter lacks
the turning test. No asm, constraints, or additional callee credit.

Commit `e1ca87e2bb22979fe37d0932fd39baa8f2086705` supplies the complete
248-byte `EGSFileSearchCD` C. It independently matches all five actual SF3
builds with the existing PSX profile, no asm or constraints. Preserve the
uninitialized 40-byte scratch path when the name has no backslash, header
reloads across calls, and conversion before the zero-sector null return:
location can already be written while size remains untouched. Twenty
28-byte entries begin at header `+16`, a minimum 576-byte view, not an
inferred complete original structure. The four BIOS string wrappers are
genuine 12-byte A0 entries; mapped gaps and padding are excluded. The real
SDK search is 728 bytes, ending at its JR/delay slot before the next
prologue, not the 2,416-byte map gap containing additional helpers. All
18 data references have explicit LUI/base checks, including two branch/call
delay slots and one indexed add; nine calls and six closed own jumps are
checked independently in each actual build. SDK, BIOS, nested helpers, and
the previously reconstructed converter add no new C bytes.

Commit `e59e6e8bf9c1fbe1b3bed5932494b8b5e261f533` supplies the complete
236-byte `EGSHogGetIdByName` C. All five actual SF3 bodies independently
match the PSX profile, retaining the pinned tail result/empty tie.
The minimum header's formerly unknown word `+0x0C` is now the observed
relative names offset; the existing count/offset/data fields and 20-byte
extent are unchanged. Preserve missing null guards, signed counts,
header/name-base reloads after comparisons, and NUL-inclusive advancement
through sequential names, including empty names. Return the full index
or `-1`, not a boolean. The main caller saves that full result and tests
its sign before passing a nonnegative index to the already confirmed block
helpers; an additional embedded executable-payload copy also passes the full
result as an index, without establishing a runtime overlay load address.
The same genuine BIOS comparison entry is reused without extra C credit.

Commit `d7f4f0eb19c4d11e0457734f5553ca8ce1bbb600` supplies the natural
212-byte `EGSHogGetBlockName` C, unchanged except for the project include.
Both mapped originals and all five actual SF3 bodies preserve the same
two own-relative jumps to `+0xC8`; no calls or global bindings are needed.
Null checks precede signed index/count checks; failures leave output
untouched. Sequential names include empty strings and terminating zeros.
Inline guest views retain the genuine eight-byte frame without dummy locals.
A unique 80-byte caller context in the actual retail `BIN/INIT.OVL` equals
its embedded executable-payload copy and passes an index plus stack output.
This does not establish a runtime overlay load address or add caller C credit.

| Name | SF2 retail | SF2 mapped prototype | SF3 retail | Exact bytes |
| --- | --- | --- | --- | ---: |
| `ObjectHelicopterPartsCheck` | `0x80047CE0` | `0x800469CC` | `0x80048D14` | 36 |
| `NPCUninitSlot` | `0x80086C2C` | `0x80082D18` | `0x80089314` | 36 |
| `CollisionGobjSetMode` | `0x8008F878` | `0x8008AF80` | `0x800920BC` | 32 |
| `ObjectSoundBlockInit` | `0x80044FDC` | `0x80044A70` | `0x800460AC` | 40 |
| `Textstrlen` | `0x800A6238` | `0x800A451C` | `0x800A8E00` | 88 |
| `iCASRequest` | `0x80042CBC` | `0x80041A7C` | `0x80043D8C` | 56 |
| `ObjectSpecialLightDataInit` | `0x80044468` | `0x80043144` | `0x80045540` | 56 |
| `iMovementInfoInitPathInfo` | `0x80066AEC` | `0x800641F8` | `0x80068F40` | 44 |
| `WeaponNumAvailable` | `0x80062FF4` | `0x80060920` | `0x80065494` | 80 |
| `iBonesModGetSkeletonState` | `0x800C06FC` | `0x800BA9E0` | `0x800C3514` | 88 |
| `EndFlash` | `0x80016BC0` | `0x80016B30` | `0x8001701C` | 32 |
| `EGSDisplaySetFogColor` | `0x80015CC4` | `0x80015C60` | `0x80016120` | 56 |
| `EGSDisplayGetHAWithType` | `0x80015DC8` | `0x80015D64` | `0x80016224` | 68 |
| `AddFaceToFaceList` | `0x8009AF88` | `0x80096164` | `0x8009D8A0` | 64 |
| `SpriteInit` | `0x80056AF8` | `0x800545E8` | `0x80058058` | 140 |
| `SpriteDestroyMulti` | `0x8005689C` | `0x8005438C` | `0x80057DFC` | 8 |
| `EGSAnimGetFrame` | `0x80017E8C` | `0x80017E9C` | `0x800182D4` | 32 |
| `EGSDisplayAddMovie` | `0x80012768` | `0x800126F0` | `0x800127F0` | 44 |
| `iDamageGetDir` | `0x80087D70` | `0x80083CBC` | `0x8008A400` | 124 |
| `GameVelocityToMilesPerHour` | `0x8002D0E8` | `0x8002D3A4` | `0x8002DC5C` | 76 |
| `snd_GetDopplerPitchMod` | `0x800F8744` | `0x800F66A4` | `0x800FB514` | 56 |
| `GetHighestSetState` | `0x8002D134` | `0x8002CDE8` | `0x8002DCA8` | 108 |
| `iGameCameraScriptedCamCollapsePathToSinglePoint` | `0x800384C0` | `0x80037FF0` | `0x80039308` | 76 |
| `iTextAnimateStringOff` | `0x800A8444` | `0x800A31FC` | `0x800AB078` | 116 |
| `EGSMiscMemset` | `0x80025E40` | `0x80025914` | `0x800266A8` | 68 |
| `EGSDisplayBuildPoly3F` (adapted) | `0x80012920` | `0x800128A8` | `0x80012A10` | 56 |
| `EGSDisplayBuildPoly3G` (adapted) | `0x800129A0` | `0x80012928` | `0x80012A98` | 72 |
| `EGSDisplayBuildLineG` (adapted) | `0x80012C4C` | `0x80012BD4` | `0x80012D54` | 56 |
| `EGSDisplayBuildPoly3FT` (adapted) | `0x80012954` | `0x800128DC` | `0x80012A48` | 80 |
| `EGSDisplayBuildPoly4F` (adapted) | `0x800129E4` | `0x8001296C` | `0x80012AE0` | 64 |
| `EGSDisplayBuildPoly4G` (adapted) | `0x80012BF8` | `0x80012B80` | `0x80012CFC` | 88 |
| `NPCDeltaToPathPoint` | `0x8007C2B0` | `0x80078908` | `0x8007E85C` | 92 |
| `NPCPathDeltaToAction` | `0x8007C30C` | `0x80078964` | `0x8007E8B8` | 76 |
| `iMovementGobjUpdateMovement` | `0x8006852C` | `0x80065CA0` | `0x8006A98C` | 132 |
| `iGameCameraScriptedCamGetMidPoint` | `0x80037F00` | `0x80037A30` | `0x80038D48` | 144 |
| `EGSDisplayBuildPoly4FTrans` (adapted) | `0x80012A20` | `0x800129A8` | `0x80012B20` | 104 |
| `imovementGobjIsFrozen` (adapted) | `0x800685B0` | `0x80065D24` | `0x8006AA10` | 120 |
| `MovementGobjRegisterCharacterFacing` | `0x8006969C` | `0x80068DC4` (January) | `0x8006BB0C` | 124 |
| `iObjectRestorePosition` | `0x80046598` | `0x800451E4` | `0x800475CC` | 116 |
| `EGSDisplayPointSourceFrame` (SF1-origin) | `0x80017570` | `0x80017510` | `0x800179CC` | 8 |
| `EGSDisplaySetScreenWashOutBrightness` | `0x80013AD0` | `0x80013A28` | `0x80013C88` | 8 |
| `GameCameraSetCollision` | `0x80035858` | `0x80035480` | `0x80036378` | 8 |
| `SniperModeHasZoomScope` (adapted) | `0x8004AB70` | `0x800492D8` | `0x8004C090` | 28 |
| `JoystickDirInputDeactivate` (adapted) | `0x80050180` | `0x8004E0CC` | `0x800516E0` | 28 |
| `iJoystickUpdateLookState` (adapted) | `0x80051738` | `0x8004F424` | `0x80052C98` | 20 |
| `MovementGobjGetPivotPointHeightAboveLowestPoint` | `0x8006601C` | `0x80063934` | `0x80068470` | 28 |
| `PickupSetDataIDs` | `0x800AB584` | `0x800A6344` | `0x800AE0F4` | 24 |
| `GameSysIsTime` (SF1-origin) | `0x8002C7DC` | `0x8002C4C8` | `0x8002D2A0` | 28 |
| `SniperModeHasCursor` (adapted) | `0x8004AB40` | `0x800492A8` | `0x8004C060` | 48 |
| `SniperModeHasScope` (adapted) | `0x8004AB8C` | `0x800492F4` | `0x8004C0AC` | 68 |
| `iCollisionAugmentBox` | `0x800B3F60` | `0x800AEB64` | `0x800B7190` | 160 |
| `CollisionClearFakeFaces` (adapted) | `0x800B8E8C` | `0x800B34C0` (148-byte interval) | `0x800BBDF8` | 152 |
| `iGameCameraFindFixedCamListEntry` (adapted) | `0x80036C80` | `0x800367B0` | `0x800376CC` | 164 |
| `JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall` (adapted) | `0x80050240` | `0x8004E150` | `0x800517A0` | 140 |
| `TransMatrix` | `0x80100D70` | `0x800FA2FC` | `0x80103AA4` | 36 |
| `TransposeMatrix` | `0x800F6364` | `0x800EFF6C` | `0x800F9134` | 64 |
| `CdIntToPos` | `0x800F8268` | `0x800F1E70` | `0x800FB038` | 260 |
| `CdPosToInt` | `0x800F836C` | `0x800F1F74` | `0x800FB13C` | 128 |
| `snd_CDPosToLong` | `0x800F9A94` | `0x800F3640` | `0x800FBE04` | 128 |
| `snd_CDLongToPos` | `0x800F9B14` | `0x800F36C0` | `0x800FBE84` | 216 |
| `npcIsPosInThisDirection` | `0x80077C00` | `0x80074660` | `0x8007A080` | 148 |
| `PhysicsGobjDampenRotation` | `0x80039B24` | `0x8003955C` | `0x8003A9C8` | 240 |
| `iInterpColor` | `0x800576A8` | `0x80055168` | `0x80058C10` | 216 |
| `iUseUpdateStringData` | `0x800AA4F8` | `0x800A520C` | `0x800AD068` | 156 |
| `iPickupUpdateData` | `0x800AC048` | `0x800A6CFC` | `0x800AEBA0` | 168 |
| `SaveVerifyData` (adapted) | `0x800AE02C` | `0x800A8F80` | `0x800B0B88` | 88 |
| `EGSGeometry_GetDistancePoint2Plane` | `0x80027470` | `0x80027108` | `0x80027E1C` | 176 |
| `JoystickGobjIsStrafeKeyPressedAndInPureStrafe` (adapted) | `0x800502CC` | `0x8004E1DC` | `0x8005182C` | 56 |
| `EGSGeometry_VectorProjectOnPlane` | `0x80027E9C` | `0x80027AA0` | `0x80028750` | 244 |
| `iAnimateFrameSaveOffLocalMatrix` | `0x800A0BD4` | `0x8009BAC0` | `0x800A3540` | 192 |
| `EGSMath_VectorGetModulusAndNormalize` | `0x80022978` | `0x800223B0` | `0x8002311C` | 160 |
| `iJoystickGobjShouldAllowTurning` | `0x80050B90` | `0x800503D8` (January) | `0x800520F0` | 248 |
| `JoystickGobjIsInFastWalkBack` (adapted) | `0x800503B4` | `0x8004E2C4` | `0x80051914` | 148 |
| `EGSMemSetHeap` | `0x80025B48` | `0x8002561C` | `0x800262EC` | 12 |
| `EGSMemGetHeap` | `0x80025B54` | `0x80025628` | `0x800262F8` | 12 |
| `EGSListInit` (adapted) | `0x80025B60` | `0x80025634` | `0x80026304` | 164 |
| `EGSListAdd` | `0x80025C3C` | `0x80025710` | `0x80026460` | 100 |
| `EGSListAddToEnd` | `0x80025CA0` | `0x80025774` | `0x800264C4` | 156 |
| `EGSListRemove` (adapted) | `0x80025D3C` | `0x80025810` (172-byte interval) | `0x80026560` | 240 |
| `EGSListFlush` | `0x80025DE8` | `0x800258BC` | `0x80026650` | 88 |
| `EGSMiscBitCopy` | `0x80025E84` | `0x80025958` | `0x800266EC` | 212 |
| `SysSetMusicExciteLevel` | `0x8008E448` | `0x80089BC4` | `0x80090C8C` | 32 |
| `SysUpdateMusicExciteLevel` | `0x8008E468` | `0x80089BE4` | `0x80090CAC` | 84 |
| `FileCloseFog` | `0x8002605C` | `0x80025C18` | `0x800268C4` | 48 |
| `EGSFileGetBufferSize` | `0x800263C4` | `0x80025FA4` | `0x80026C2C` | 80 |
| `FindFreeFile` | `0x80026114` | `0x80025CF4` | `0x8002697C` | 136 |
| `EGSFileClose` | `0x8002662C` | `0x8002620C` | `0x80026E94` | 128 |
| `fileSetCdLocation` | `0x8002619C` | `0x80025D7C` | `0x80026A04` | 152 |
| `EGSFileRewind` | `0x800265A8` | `0x80026188` | `0x80026E10` | 132 |
| `fileCallErrorCallback` | `0x800266AC` | `0x8002628C` | `0x80026F14` | 40 |
| `EGSFileOpen` | `0x80026234` | `0x80025E14` | `0x80026A9C` | 400 |
| `EGSFileRead` | `0x80026414` | `0x80025FF4` | `0x80026C7C` | 404 |
| `JoystickIsDirInputDeactivated` | `0x8005019C` | not this body | `0x800516FC` | 164 |
| `EGSFileSearchCD` | `0x80025F64` | `0x80025B20` | `0x800267CC` | 248 |
| `EGSHogGetIdByName` | `0x80026F4C` | `0x80026BE4` | `0x800278F8` | 236 |
| `EGSHogGetBlockName` | `0x80027038` | `0x80026CD0` | `0x800279E4` | 212 |
| `EGSHogOpen_Common` (adapted) | `0x80026A60` (288B) | `0x80026684` (344B) | `0x800272C8` | 360 |
| `EGSHogOpenDirectoryOnly` | `0x80026B80` | `0x800267DC` (328B) | `0x80027430` | 268 |
| `EGSHogOpen` | `0x80026C8C` | `0x80026924` | `0x800275CC` | 120 |
| `EGSFileReadHogDirectory` | `0x8002723C` | `0x80026ED4` | `0x80027BE8` | 92 |
| `snd_InitLoader` | `0x800FC124` | `0x800F5460` | `0x800FEEB8` | 24 |
| `snd_FindMIDIBlock` | `0x800FC910` | `0x800F5C4C` | `0x800FF6A4` | 56 |
| `DataStreamCallback` | `0x800A3D1C` | `0x8009ECD4` | `0x800A67E4` | 92 |
| `DataStream` | `0x800A3D78` | `0x8009ED30` (164B) | `0x800A6840` | 64 |
| `StreamOverlay` | `0x800A3DB8` | `0x8009EDD4` | `0x800A6880` | 180 |
| `OpenHogForStreaming` | `0x800A3F38` | `0x8009EF54` | `0x800A6A18` | 88 |
| `StreamHogBlock` | `0x800A3F90` | `0x8009EFAC` | `0x800A6A70` | 200 |
| `StreamLock` | `0x800A3E6C` | `0x8009EE88` | `0x800A6934` | 100 |
| `FlushStreamReqList` | `0x800A4058` | `0x8009F074` (84B) | `0x800A6B38` | 104 |
| `FlushAllStreamRequests` | `0x800A40C0` | `0x8009F0C8` | `0x800A6BA0` | 76 |
| `iStopCD` | `0x800A410C` | `0x8009F114` | `0x800A6BEC` | 72 |
| `PauseTerrainStream` | `0x800A4A10` | `0x8009F8FC` | `0x800A745C` | 96 |
| `FlushStreamRequests` | `0x800A4A84` | `0x8009F970` | `0x800A74D0` | 252 |
| `InitStreamRequests` | `0x800A3B90` | `0x8009EB28` | `0x800A6658` | 88 |
| `StreamRequest` | `0x800A3BE8` | `0x8009EB80` (340B) | `0x800A66B0` | 308 |
| `iPlaceString` | `0x800A5758` | `0x800A0510` | `0x800A8310` | 340 |
| `iMoveString` | `0x800A5930` | `0x800A06E8` | `0x800A84E8` | 124 |
| `iMaybeTextUpdate` | `0x800A566C` | `0x800A0424` | `0x800A8224` | 172 |
| `TextAddWindow` | `0x800A5B48` | `0x800A0900` | `0x800A8700` | 416 |
| `iTextRemoveWindow` | `0x800A5CE8` | `0x800A0AA0` | `0x800A88A0` | 128 |
| `TextRemoveWindow` | `0x800A5D68` | `0x800A0B20` | `0x800A8920` | 100 |
| `TextRemoveWindowNow` | `0x800A5DCC` | `0x800A0B84` | `0x800A8984` | 188 |
| `TextSetWindowJustification` | `0x800A5E88` | `0x800A0C40` | `0x800A8A40` | 172 |
| `TextSetWindowMini` | `0x800A5F34` | `0x800A0CEC` | `0x800A8AEC` | 92 |
| `TextSetWindowColor` | `0x800A5F90` | `0x800A0D48` | `0x800A8B48` | 68 |
| `TextSetWindowBackground` (adapted) | `0x800A5FD4` (152B) | `0x800A0D8C` (152B) | `0x800A8B8C` | 168 |
| `SysSaveScreen` (adapted) | `0x8002BCBC` (56B) | `0x8002B904` (56B) | `0x8002C764` | 88 |
| `SysReallyHalt` | `0x8002BD24` | `0x8002B96C` | `0x8002C7EC` | 156 |
| `SysHalt` | `0x8002BDC0` | `0x8002BA08` | `0x8002C888` | 12 |
| `SysStartLevel` | `0x8002BE3C` | `0x8002BA84` | `0x8002C904` | 44 |
| `TextInitialize` | `0x800A59AC` | `0x800A0764` (50-string variant) | `0x800A8564` | 336 |
| `SysGetMovieStatus` | `0x8002BDCC` | `0x8002BA14` | `0x8002C894` | 16 |
| `SysStatePush` | `0x8002BC44` | `0x8002B830` (116-byte reference) | `0x8002C6EC` | 60 |
| `SysStatePop` | `0x8002BC80` | `0x8002B8A4` (96-byte reference) | `0x8002C728` | 60 |
| `RestoreIRMode` | `0x8002B980` | `0x8002B550` | `0x8002C3D0` | 40 |
| `StallOverlayCallback` | `0x8002B788` | `0x8002B388` | `0x8002C1C4` | 16 |
| `SysStall` (adapted) | `0x8002B7F0` (mode-11 variant) | `0x8002B3F0` (176-byte reference) | `0x8002C22C` | 224 |
| `SysStallCheck` (adapted) | `0x8002B8D0` (176B) | `0x8002B4A0` (176-byte reference) | `0x8002C30C` | 196 |
| `SysLoadTextureCacheOverlay` (adapted) | `0x8002B354` (132B) | `0x8002AFEC` (132-byte reference) | `0x8002BCE8` | 152 |
| `iSysFinallyPause` (adapted) | `0x8002B698` | `0x8002B2E4` (164-byte reference) | `0x8002C0D4` | 240 |
| `iSysCloseWindows` | `0x8002A300` | `0x8002A01C` | `0x8002AC84` | 56 |
| `SysScriptEvent` | `0x8002A4EC` | `0x8002A1C4` | `0x8002AE80` | 44 |
| `SysCopyMsgQueue` | `0x8002AFA4` | `0x8002AC3C` | `0x8002B924` | 300 |
| `SysChangeLevel` (adapted) | `0x8002A338` (436B) | `0x8002A054` (368-byte reference) | `0x8002ACBC` | 452 |
| `SysPostMessage` | `0x8002AC88` | `0x8002A920` | `0x8002B608` | 796 |
| `EGSHMDSetAnimationFinishedCallback` | `0x80019840` | `0x80019260` | `0x80019C04` | 12 |
| `EGSDebugInit` | `0x80025F58` | `0x80025A2C` | `0x800267C0` | 12 |
| `EGSDeviceCounterInitSystemClock` | `0x800226A0` | `0x800220D8` | `0x80022E44` | 52 |
| `SYSRelocInit` (adapted) | `0x8002A050` (132 iterations) | `0x80029A70` (131-iteration reference) | `0x8002A9D4` | 68 |
| `EGSDeviceGraphicsGetDrawingEnvironment` | `0x80022814` | `0x8002224C` | `0x80022FB8` | 20 |
| `EGSDeviceCdInit` | `0x80022828` | `0x80022260` | `0x80022FCC` | 48 |
| `FindFreeCallback` | `0x8002137C` | `0x800209D4` | `0x80021B20` | 136 |
| `EGSDeviceCounterSetPeriodicCallback` | `0x800226D4` | `0x8002210C` | `0x80022E78` | 168 |
| `EGSMath_ValueTan` | `0x800228DC` | `0x80022314` | `0x80023080` | 100 |
| `EGSMath_VectorApplyReverseMatrix` | `0x80023220` | `0x80022C58` | `0x800239C4` | 136 |
| `EGSMath_MatrixInvert` | `0x80023450` | `0x80022E88` | `0x80023BF4` | 184 |
| `EGSFrameTransformPoint` | `0x80025620` | `0x80025058` | `0x80025DC4` | 144 |
| `EGSFrameTransformVector` | `0x800256B0` | `0x800250E8` | `0x80025E54` | 88 |
| `EGSFrameGetPosition` | `0x80025004` | `0x80024A3C` | `0x800257A8` | 300 |
| `SetDrawMove` | `0x80100200` | `0x800F978C` | `0x800F7930` | 96 |
| `snd_GetVoiceStatusPtr` | `0x800FD584` | `0x800F68C0` | `0x80100318` | 28 |
| `snd_InitVoiceAllocator` | `0x800FCDE0` | `0x800F611C` | `0x800FFB74` | 72 |
| `snd_GetTick` | `0x80104D30` | `0x800FE2CC` | `0x80107A94` | 12 |
| `snd_GetXAPos` | `0x800F9A88` | `0x800F3634` | `0x800FBDF8` | 12 |
| `DamageSetDamagedCallback` | `0x80089298` | `0x800851CC` | `0x8008B8D4` | 16 |
| `DamageSetDestroyedCallback` | `0x800892A8` | `0x800851DC` | `0x8008B8E4` | 16 |
| `GameSysFrameInit` | `0x8002CA78` | `0x8002C700` | `0x8002D5C8` | 8 |
| `movementGobjIsStopMovingAndRotating` | `0x80066300` | `0x800639E0` (different body) | `0x80068754` | 288 |
| `CheckCallback` | `0x800F2BD4` (January map) | `0x800F4CB4` | `0x800F7A84` | 16 |
| `GameCameraSetScrimFlag` | `0x80037ADC` | `0x80037940` | `0x80038788` | 8 |
| `GameCameraSetScrimFR` | `0x80037AE4` | `0x80037948` | `0x80038790` | 12 |
| `EGSDisplayDeleteChar` | `0x80012780` | `0x800127E0` | `0x8001289C` | 72 |
| `EGSDisplayAddSprite` | `0x800127C8` | `0x80012828` | `0x800128E4` | 52 |
| `EGSDisplayDeleteSprite` | `0x800127FC` | `0x8001285C` | `0x80012918` | 72 |
| `EGSDisplayDeletePoly` | `0x80012878` | `0x800128D8` | `0x800129C8` | 72 |
| `NPCGetGeneratorNumRemaining` | `0x8007EE84` (different body) | `0x800801C8` | `0x800827A8` | 28 |
| `iCollisionGobjGetLowCeilingBox` | `0x8008FE94` (different offset) | `0x80091B80` | `0x800943C4` | 28 |
| `ResetProbTimers` | `0x8004B460` | `0x8004B9DC` | `0x8004CEEC` | 32 |
| `CdLastPos` | `0x800F3C3C` | `0x800F5D1C` | `0x800F8AEC` | 12 |
| `SpriteFootFxTextureGet` | `0x800565EC` | `0x80056D28` | `0x80058288` | 36 |
| `NPCDisableGenerator` | `0x8007FBD0` | `0x80080F14` | `0x80083504` | 40 |
| `EGSDisplayNoSort` | `0x800178F8` (January map) | `0x80017928` | `0x80017DD0` | 32 |
| `EGSGeometry_ReverseTransformPoint` | `0x80028810` (January map) | `0x80028420` | `0x800290D0` | 32 |
| `GameCameraDisplay` | `0x80035A98` (January map) | `0x80035410` | `0x80036308` | 32 |
| `EGSDisplayFlushCamera` | `0x8001792C` | `0x800178CC` | `0x80017D88` | 72 |
| `EGSDisplayGetHMDSector` | `0x8001926C` | `0x80018CB8` | `0x800196B4` | 76 |
| **SF2-sourced subtotal** | | | | **21,048** |
| **Subtotal from sibling C** | | | | **24,304** |

The three 32-byte wrappers above complete the preserved, previously unpublished
R189 drafts. Their immutable SF2 source is pinned to
`681a49d518d06953fc18ecf67ab91e47e517564a`, with individual Git blobs recorded
in the manifest. The transfer's 31 payloads were hash-verified before use; its
old isolated receipts and interrupted full build were not treated as published
matches. Fresh native qualification preceded reading C, followed by unchanged
private and public C checks of all 24 complete bodies: five SF3 executables,
SF2 disc4, SF2 January and SF2 retail. Only genuine JAL8 varies in each wrapper.
An initial public-file guard rejected Windows line endings before compilation;
normalizing text comparison changed no C, compiler flags or native masks.

`EGSDisplayNoSort` has two generic shape hits per input. Fresh canonical
`EGSDisplayPacketAreaFree`108 and the independently bound `DrawSync` select the
early display-module body; the late body receives no credit. The wrapper calls
`DrawSync(0)` and leaves its result unchanged. Its authored void return is not
proof of the original formal declaration or ABI.

`EGSGeometry_ReverseTransformPoint` has one complete32 hit and a unique72
context with the existing `EGSGeometry_ReverseTransformVector`40. Its genuine
call resolves to the independently rechecked complete136
`EGSMath_VectorApplyReverseMatrix`. That provider already has canonical C and
retains its existing credit; isolated wrapper checks use its native entry,
not newly reconstructed callee C. The wrapper preserves incoming argument
registers before the call and returns zero afterward. Its one-pointer helper
declaration establishes no original parameter count or pointee layout.

`GameCameraDisplay` has one complete32 hit calling the freshly hash-checked
canonical `CameraDisplay`76. It passes full A0 and low8 A1 and preserves the
provider's result. It reuses the existing SF3 view/API without claiming original
layout, formal return or ABI. The batch adds only96 retail main bytes. Existing
324 rows/C and all430 distinct prior complete ELF hashes are retained; overlay
placements, data scopes, target-only FOG modules and copied-overlay accounting
are unchanged.

SF2's newly published `ResetProbTimers` source matches a unique complete
32-byte body in each SF3 executable. The SF2 January map supplies its name,
and the adapted C rebuilds exactly in SF2 January, SF2 retail, and all five
SF3 builds. The global's address changes by build; its original name and the
full state structure remain unknown.
The SF2 January map also names `CdLastPos`. Its complete 12-byte return of a
data address occurs once in each of the seven supplied SF2/SF3 executables,
and the adapted C compiles exactly at every address. The returned data
object's original type and size are still unknown.
SF2's `SpriteFootFxTextureGet` also retains its complete 36-byte shape in
all five SF3 executables. The adapted C reproduces each build using the
observed table address and 44-byte stride; table fields are not established.
`NPCDisableGenerator` from SF2 likewise matches all five SF3 executables
as a complete 40-byte body. It clears bit 15 in the first word of a selected
16-byte generator record; the table pointer changes with each build.

`SpriteDestroyMulti` is an eight-byte `JR RA` with a word store at input
offset 4 in the delay slot. Both SF2 prototype maps name it immediately
before `SpriteSetMultiXY`; SF2 retail and all five SF3 builds retain the same
body and adjacency. The unchanged SF2 natural C compiles exactly at all
eight checked addresses. This proves the observed count-word clear, without
establishing the rest of the sprite's lifecycle.

`EGSAnimGetFrame` has complete named intervals in both SF2 prototype maps.
Its eight-word body has one aligned match in each SF3 build; the local jump
relocates with the function. The SF2 typed C compiles exactly in both mapped
prototypes, SF2 retail, and all five SF3 main executables.

`EGSDisplayAddMovie` is named and bounded in both SF2 prototype maps. Its
complete 44-byte shape occurs once in SF3 retail and the NTSC demo, with a
local jump relocated in each build. The SF2 natural C compiles exactly in
both mapped prototypes, SF2 retail, SF3 retail, and the NTSC demo. The other
supplied SF3 builds differ and are not credited for this routine.

Sanitized public SF2 `a0de2e9310d89bfc3d02534392c7ea24b54dc81c`
supplies `GameSysFrameInit`8, adapted only for the include path. The root
is JR0/NOP4, with no data operation, call or frame setup. Its empty void
view does not establish original arguments, formal return, prototype, ABI
or a runtime initialization guarantee.

Before reading that immutable source and required API, the full64 context
with the next named `GameSysRequestMove`56 was independently unique in all
seven inputs. Both original maps/extents and executable hashes, current288
canonical and prior private native intervals, and real startup GP/BSS were
checked. The January original is `0x8002CCBC`, distinct from the disc4
address in the table. Only genuine GP LH8/SH32 and indexed LUI40/SW48
address fields vary; literal30, branch20-to52, stack arithmetic, registers
and delay slots remain fixed. The generic return/NOP8 is not standalone
identity, and the reference's halfword/word views do not establish original
array capacity or allocation.

First ordinary private and identical public source match whole8 in all
seven inputs with existing CDK/G8/default-G0/noGP settings, without retries,
source variants, new flags, types, qualifiers, barriers, forcing or tooling
changes. Only the two reachable root instructions count;
`GameSysRequestMove`56, startup code, data and alignment add no C credit.

Sanitized public SF2 `1ab65963e6cd57fcdcd9211bd2224ef30aaebe46`
supplies the two complete damage-callback setters, adapted only for the
include path. Each stores the full incoming word and returns the full
previous word; it neither invokes nor validates a callback. The word views
and interfaces are authored, not original callback signatures, global
types, ownership, allocation sizes, initial values or ABI guarantees.

Before reading the pinned source, the complete pair32 plus native
`DamageInit`28 context60 was independently unique in all seven inputs.
Both maps/extents, executable hashes, all278 canonical intervals,
101 prior native-JSON retail intervals and startup GP were checked.
Only eight genuine GP fields vary; all other instructions are fixed.
The two LW/SW pairs bind separate minimum-four-byte words at retail
`0x80121EC0` and `0x80121EC4`, also written by the initializer's zero stores.
No original data labels are borrowed.

First ordinary private and identical public complete16/16 match all
seven inputs with existing CDK/G8/native-SDA/real-GP settings, without
new types, flags, qualifiers, barriers or forcing. Only the two four-
instruction roots count. Native initializer28, its byte flags, boot
and data gain no extra credit; those byte flags are not C bindings
or a byte-address workaround.

Sanitized public SF2 `38407921880263c17168a112ed077aabcc7f3f86`
supplies the complete 12-byte XA-position getter, with unchanged body and
include-path adaptation only. Before reading that body, the entire paired
`snd_PlayingXA`56/getter12 context was independently unique in all five
actual builds and both whole named originals. Its real JAL at 16 freshly
matches the complete canonical `snd_GetTick`12; the closed jump at 28
targets 40. Three separate GP loads and the actual startup GP were
decoded independently. The root/context flag and named `done_lag` do not
share a uniform data relocation.

The function returns the full raw word from an anonymous mutable minimum
4-byte view. `sf_xa_position_word` is an authored alias, not a recovered
SDK global name, type, data owner or initial value. No units, origin,
status, enum, allocation or host ABI is inferred; no guard, normalization,
narrowing, scaling, write or data definition is introduced. All three
instructions, JR4/NOP8, are matched; context56, canonical tick12, boot and
data remain references with no additional C or alignment credit. The
first unchanged private and identical public modules match all seven
executables using the existing CDK/G8/native-SDA profile and real GP,
without new types, flags or tool changes.

SF2 pin `88d4c8dc446fd6a547e6c266e0aff6417e35d6df` supplies the complete
12-byte tick getter, changed only at the include. The first private and
identical public bodies match all five actual builds and both whole named
originals using the existing CDK/G8 native-SDA profile and actual boot GP.
It returns a full raw word without guards, narrowing, scaling,
normalization or fabricated status.

Identity is **not** a generic GP-load match. Before reading the body or
compiling it, the full unique 508-byte context (named SoundTickHandler496
plus getter12), both original MAP boundaries and EXE/MAP hashes were
verified in every input. Only eight actual adjacent LUI/low address pairs,
nine actual GP fields including the getter, nine genuine JAL fields and
three closed internal J targets vary; branches and both JALRs are fixed.
The independently verified native Unlock80 JAL points to that same handler,
and the canonical initializer's array/word bindings corroborate it.

Handler LW100/ADDIU108/SW112 and getter LW496 co-reference one **anonymous
minimum4-byte mutable word**. `sf_sound_tick_word` is an authored alias,
not an original SDK global name, type, owner or contents claim. Neither
time units, rate, wallclock, epoch nor a host ABI is inferred. All three
getter instructions are reachable, including JR4/NOP8. The closed
handler496, Unlock80, callees, boot and data remain reference-only and earn
no additional C or alignment bytes.

SF2 pin `eb46385a67ffd24c843de164ae033c8bc96bff05` supplies the complete
published 72-byte allocator initializer. Only its include changes; it adds
no types or data definitions. The first private and identical public bodies
match all five actual builds and both whole named originals using the
established CDK/G8 native-SDA profile, `--dont-force-G0` and genuine `_gp`.
No compiler, assembler, adapter or matcher settings are introduced.

Before reading the body or compiling it, the full unique 72-byte routine,
canonical 28-byte address helper, original EXE/MAP hashes, nine data labels
in both original MAP orders, and eight actual SWzero/GP word roles were
independently verified. The real EXE entry sets GP at offsets 124/128 after
only a closed BSS loop. Its value agrees with the existing explicit
regional `FindFreeCallback` GP bindings in all five actual builds.

The initializer clears full words NeedsAllocator, VoiceAllocationBlocked
and TickAttentionNeeded, then word0 for indices 23 down to 0 at 72-byte
stride, then AwaitingKeyOn/Off, KeyedOn/Off and Reverb. NeedsAllocator is a
**full request word, not a boolean**. The incomplete byte array remains an
address-only view compatible with the existing getter. These accesses do
not establish original record types, total capacity, initialized record
tails or complete SDK-state initialization. There are no arguments,
fabricated status, data emission or extra getter/boot/alignment C bytes.
The request-word caution is also verified in all seven native Lock48 and
Unlock80 reference spans: a full A0 store is followed by a full-word load,
clear and JALR of the same word. Neither routine earns C credit here, and
no original callback type or ABI is inferred.

SF2 pin `ec5af913fdf83728a8baffc530f1e1c1da7f4fc2` supplies the complete
published28-byte voice-status address helper, adapted by changing only the
include and reusing the existing native `SfAddress`. Initial and identical
public whole-source comparisons match all five actual builds and both whole
originals using default CDK/G8/G0.

Before C, both the complete getter28 and independently complete allocator72
are unique in every input and materialize the same full array base. Both
original MAP orders identify `gChannelStatus`. Only decoded LUI/ADDIU address
fields and eight actual SWzero/GP immediate fields vary; all eight GP fields
share one consistent displacement delta. This does not introduce a general
relocation policy or assert actual GP-global owners.

The helper returns base plus **full unsigned input times72, modulo32 bits**.
It performs no dereferences, writes, guards, narrowing or validity checks.
The function-local incomplete byte array is an address-only view, not an
original record type, capacity or host ABI. All seven instructions are
reachable, including the ADDU return delay at24. In that getter-only batch,
the allocator's reverse24 word0 stores at72-byte stride were reference-only;
the separately verified initializer above now earns its own72 bytes.
Neither establishes total allocation, capacity or initialized record tails,
and no data C is added.

SF2 pin `2cdb1f31dd1cafd3b940b14c4d52a88ef51e7b45` supplies the complete
published native96-byte GPU packet constructor. Its body is unchanged apart
from the include. Required minimum24-byte packet and minimum8-byte rectangle
word-access views reuse the existing signed-halfword rectangle unchanged;
host layout assertions retain the established `SF_PS1_MATCHING` guard.
The first successful whole-source comparison matches all five actual builds
and both whole named originals using default CDK/G8/G0.

The entire96 bytes are unique and unmodified in every input, with all24
instruction words reachable, JR at88 and a genuine fullword store in its
delay slot at92. There is no alignment credit or normalization mask. No
specific direct caller, runtime GPU use or submission is inferred.

Packet prefix bytes0/1/2 are preserved. Length byte3 becomes five only when
both signed-halfword extents are nonzero, including negative values.
**All command and coordinate writes still happen when an extent is zero**.
The constructor preserves the actual ordered fullword rectangle rereads,
two fixed command words and low16-bit destinationXY packing. The views do
not assert original full types or allocations; there is no invented status,
clipping, extent normalization or null-output guard.

SF2 pin `f6440ba94a21776747739b86d0a6c11b911d708d` supplies the complete
published native300-byte position query and required declarations. The first
SF3 adaptation matches all five actual builds and both whole named originals
using default CDK/G8/G0. Only the include, minimum-matrix type and member-path
casts change: the existing opaque32-byte frame prefix, minimum32-byte matrix
view, minimum12-byte vector access and inverse/SDK APIs remain unchanged.

Equal frame/reference pointers, including both null, write three zeros.
A null reference streams frame20/24/28 to output; a null frame instead calls
the genuine canonical inverse into a local and copies its translation.
With both nonnull, all three frame words are published **before** inverse,
then genuine ApplyMatrixLV uses the **same output for input and output**,
followed by three ordered unsigned wrapping translation additions. Every path
finally wraps the negation of outputY and returns zero, not an inferred success
status. There is no invented mandatory-output guard or units claim.

The two branch-scoped32-byte locals are independently measured from actual
callee output arguments SP16/SP48 and loads SP36/40/44 and SP68/72/76, not stack
padding or an artificial array. The entire unique300-byte body has three
closed jumps to byte260 and two genuine calls to the existing inverse184.
Real ApplyMatrixLV352 is byte-identical across all seven inputs and remains
reference-only; no new callee or SDK C is counted. New public SF2 LocalAxes176
was excluded as already canonical before compiler work or source import.

SF2 pin `f9f5f1831e6700cc095cb4a841935d2f7de991f3` supplies only the complete
published native point/vector transform definitions and required declarations.
The first SF3 adaptation of the entire232-byte module matches all five actual
builds and both whole named originals using default CDK/G8/G0. Existing
minimum32-byte matrix and minimum12-byte vector views and the ApplyMatrixLV API
are reused; only matrix type identifiers and translation-member syntax differ.

Both use **vector-first** order for their four full native argument words.
The point wrapper calls genuine GetMatrix324, applies the matrix, then performs
three ordered unsigned wrapping additions of translation20/24/28 to output0/4/8.
The vector wrapper instead calls GetRotationMatrix500 and performs no translation
adds. Each preserves its own provider's full return word across ApplyMatrixLV;
the SDK result is ignored. No guards, units, normalization or success/error
interpretation are invented.

The complete distinct324-byte provider, three closed internal jumps and its
two genuine canonical MatrixInvert184 calls independently ground the point
binding. Its32-byte engine-identity copy shares the already measured18-byte
prefix owner without establishing any data values or runtime immutability.
The complete500-byte rotation provider is independently rechecked. Real
ApplyMatrixLV352 and CompMatrixLV592 are byte-identical across all seven inputs;
Comp's closed entry ends with JR at584 and the full output-pointer return at588,
and its output stores require32 bytes. Neither provider nor SDK receives new
C credit, no private provider drafts are imported, and the canonical inverse
is counted once. The wrappers do not initialize or interpret unknown18/19;
ApplyMatrixLV physically reads20 bytes including these bytes, without
establishing their original role.

SF2 pin `975e86ab9df6122c169c164e75b38561dc25fbed` supplies both complete
published matrix routines and their required header delta. Only the source
files are split because the native entries are noncontiguous and SF3's
existing matching workflow requires contiguous functions in each source.
The existing minimum32-byte matrix and minimum12-byte vector views are reused;
the canonical TransposeMatrix API and all previous C remain unchanged.
Both final published algorithms match all five actual SF3 bodies and both
whole named originals on their first SF3 adaptation under default CDK/G8/G0.
SF2's earlier nonmatching aggregate draft is not imported.

The inverse calls Transpose first, copies three source translation words to
the output, then rereads the source into the three-word local. It performs
three unsigned wrapping negations, invokes ApplyMatrixLV with that same local
as input and output, writes three resulting words to the output, and returns0.
Do not collapse those ordered source reads and destination stores into a
whole-structure snapshot or memmove. The reverse helper calls the genuine
inverse then ApplyMatrixLV, adds the three local translation words with 32-bit wrapping,
and returns0. SDK results are ignored; no null guard or error policy is added.

The entire unique136/184-byte bodies, four individually reviewed real call
fields, existing Transpose64 binding and exact canonical solver148 boundary
independently ground identity. Those two canonical functions are excluded
before compilation and counted only once.
The genuine whole352-byte ApplyMatrixLV reference is byte-identical across
all seven inputs, with closed control flow and a full output-pointer return
in the JR delay slot. Its vector reads and writes at0/4/8 prove12 bytes, not
a padding-derived16-byte local. Its five matrix word loads physically read
20 bytes, including the unknown halfword at18; no initialization is invented.
The callers' actual translation accesses at20/24/28 require32-byte matrix
views. These are minimum access extents, not original allocation/type/unit
claims, and no SDK body, inline COP2 or additional C credit is introduced.

SF2 pin `a7eb1a6e377f9ae179d7781c50a4b27fd67bd3e7` supplies only the new
published tangent wrapper and required header delta. Its unchanged plain C
matches all five actual SF3 100-byte bodies and both whole named originals
under the existing default CDK/G8/G0 profile. Each real entry ends at the
already canonical SF1-derived VectorINTtoFIX56; that existing routine is
excluded before compilation and receives no duplicate source or byte credit.

The full input word goes to the genuine sine then cosine callees. A zero
cosine writes full output0 and returns7 without calling division. Otherwise
the genuine fixed-divider result is stored through the mandatory fullword
output and the wrapper returns0. No null-output guard, angle unit or argument
narrowing is invented.

Complete genuine sine60/cosine160 reference shapes, reviewed table-address
fields and closed control flow independently establish the SDK targets,
without table bytes, table capacity, immutability or callee C credit.
The byte-identical **184-byte mapped divider context** must not be called a
single184-byte function: its closed division entry returns after148 bytes;
a separate36-byte copy-like tail follows and is unreachable from that entry.
Neither piece receives C credit or a newly inferred tail name.

SF2 pin `bff5b8298a299941f26a24498ebea029bc80f0cf` supplies only the two
published callback functions and required header delta. Both complete C
bodies independently match all five actual SF3 images and both whole
named originals under the existing PSX/G8/true-SDA profile. Separate source
files reflect their genuinely noncontiguous entries; both functions are
imported, without padding or cherry-picked fragments. The peer's private
Unset and Modulus variants were neither searched nor imported.

FindFreeCallback uses a separate initialization byte (`0x80121AD0` in retail),
not the canonical clock progress byte. It sets an initially zero byte to1
before marking word+4 of five stride16 slots in descending4..0 order,
then scans ascending and clears only the first matching `0xCACACACA`
marker. It returns that full slot base or0. Both original maps independently
name `gCallbackArray`; the actual setter's genuine JAL corroborates the
helper. The incomplete outer array and minimum16-byte returned-slot
accesses claim neither an original pool capacity nor an allocation.

The setter reuses the already canonical clock head/progress owners. It
saves the raw progress byte before testing full callback/value words.
Either zero input returns1 without changing the output. Otherwise it sets
the flag to1 and calls the genuine helper; a zero or `0xffffffff` slot
restores the raw byte and returns3. Success writes full callback/value/value
words, publishes the **new head before** linking the old head at node+12,
stores the full node address through a mandatory output and restores the
raw byte before returning0. No null-output guard, boolean normalization,
clock unit, callback signature or callback-runtime guarantee is introduced.

SF2 pin `5cea41a352b18e7cb2765a2bda98b89adb83726d` supplies the two new
device wrappers. The first natural default CDK/G8/default-G0 whole module
matches all five actual SF3 20+48-byte bodies and both whole named originals.
The unique 68-byte context, two original static `GsDRAWENV` labels and an
independently relocated SDK `GsSetDrawBuffClip` consumer establish the
getter's data owner. That consumer's 120-byte body plus eight mapped
alignment bytes are reference-only, not additional SDK C credit.

The getter stores the full **address** of `GsDRAWENV` through a mandatory
output pointer and returns0; it neither copies environment data nor returns
the pointer. Its incomplete external address view allocates nothing and
does not guess the original drawing-environment type or size. The consumer
writes clip halfwords0/2/4/6 at the same direct address before PutDrawEnv.

CD initialization calls the genuine CdInit then the already canonical
CdControl with exact argument words14,128,0. Both SDK results are ignored;
the wrapper's unconditional return0 is not a claim that initialization
succeeded. The existing pointer-shaped CdControl API is unchanged: the
literal address0x80 is preserved through an address-width cast, not replaced
with an invented parameter buffer or new SDK declaration. Actual startup
calls are independently decoded, including retail2AFB4; neither that
initializer nor either SDK callee gains C credit.

SF2 pin `269ab3c10023aeef35b305ba76f4e102e32da23b` supplies only the newly
published three-helper source and required minimum views. Three separate
whole-source modules preserve their noncontiguous entries and mixed natural
profiles: CDK for debug12, PSX for clock52 and relocation68. All fifteen
actual SF3 bodies match, as do the four whole original debug/clock bodies.
The first natural forms need no assembly, constraints or ABI narrowing.

Debug identity comes from a unique 28-byte Debug0/previously matched
MemInit(801FF000)/Debug0 call bracket, not a tiny setter or guessed adjacency.
The following stage-mask instruction uses different registers and is not
part of an unchanged 32-byte claim. In August, debug271CC is not immediately
before the canonical FileSearchCD272C0. Both original maps independently
name the byte as `gDebugFlag`, two bytes after `listCount`. The aligned
three-byte external view writes only byte2; the already canonical 16-bit
counter occupies bytes0/1. This is adjacent non-overlapping access, not
new storage or a claim that the original variables shared a structure.

Clock initialization clears two separate words and one byte, then passes
the actual callback code address to the genuine VSyncCallback target.
The original callback/list/progress names are independently mapped. The
unnamed first word is not automatically part of the preceding gSystemClock,
nor evidence of a 64-bit timer, shared allocation or time units. Callback
implementation, formal ABI and runtime-image ownership remain uncredited.

Relocation initialization reuses the already canonical `gDispatchFunctions`
owner without changing its declaration. SF3 processes exactly **133**
mandatory pointers and clears each observed word20 only when it equals1.
The source's 132 and disc4 original's 131 are genuine differences: both
original 68-byte relocation intervals are reference-only, not whole-C
equivalents. A minimum 24-byte access view does not establish a complete
stub/header type, table capacity or handler C. No private initializer
drafts were read or promoted.

Corrected SF2 pin `0bb503f541f079d87cd8abb33b51e7ae69af1e96` supplies the
animation-finished callback setter. Its first natural CDK/G8/dont-force-G0
build matches all five actual SF3 bodies and both true whole named originals.
Identity is not inferred from a tiny setter or equal GP displacements: a
32-byte startup-loop/call context and an independent 24-byte conditional
pointer-read/JALR context establish the same callback word in every image.
The original static MAP labels independently confirm that owner. Retail
`0x80019C04` stores the complete input word at `0x80121A88`, subsequently read
at `0x80019FFC`. Only the setter is C-credited; the following 3724/3772-byte
HMD reference intervals are not equivalent to the named 3656/3900-byte
originals. The external four-byte guest-address view and authored void API
do not recover a callback signature, implementation, or runtime image.
SF3's existing own infrared-model setter at `0x8001AA9C` remains correct
and unchanged; it is not confused with this callback or counted twice.

SF2 pin `3b152603d73cce747fee897b363e571de4533a80` supplies the complete
message-posting source. The first natural PSX adaptation independently
matches all five actual 796-byte SF3 bodies and both whole named originals.
The existing public eight-word API and callers remain unchanged: two explicit
local byte conversions implement the observed low-eight-bit type/priority
consumption, while all six payload words remain full width. This does not
assert the original formal parameter or callback-return declarations.

The routine rejects type0 or signed count at least100, without adding a
negative-count guard. It reserves the old queue slot and writes four payload
words before the optional five-argument preparer selected by full first-word
sentinels. Priority5 selects an unguarded one-argument table dispatcher for
full second-word `0xffff`/`0xfffe`, or constructs a full local message for an
optional four-argument object handler. Other priorities deduplicate only
type/first/second, not priority or payload; the two full second-word sentinels
are exempt.

Preparer side effects are retained. The original reserved pointer remains
in use, only argument0 is overwritten again, and the final increment reloads
the current count and wraps modulo32. The read-only scan's count is naturally
hoisted, not forcibly reloaded through a helper or volatile view.
Only 28-byte slots, 12-byte dispatch strides, an eight-byte parent prefix and
two pointer-word owners are declared. Runtime-table address `parent+4` reuses
the existing level-base view; the incomplete payload array aliases queue+4.
Object pitch76, byte kind42 and the parallel full-word array are observations,
not a complete object or array-capacity claim. No new storage is allocated.

All three actual JALR sites retain their observed argument counts and guards.
Low-byte type1, priority5 and full second-word `0xffff` conditionally select
`sysTable+16`, whose on-disk value is the already credited ScriptEvent wrapper.
Because the table is mutable and a preparer may run, this is a conditional
address producer, not a guaranteed runtime call or extra wrapper C credit.
Callbacks, runtime overlay images and files remain unrecovered. The peer
delta's DirectionZero40 was already canonical and is not imported again.

SF2 pin `bc2543af0f66df189b3e1adecbfb350f74f403cc` supplies the two new
system bodies above. The complete 300-byte queue module independently matches
all five actual SF3 builds and both whole named originals in its first natural
PSX form. Its signed input count is captured once, even if the copy helper
aliases or modifies the input header. Five priority passes preserve unsigned
halfword filtering, the end-of-level byte's exclusions of 9/15, increment
before the call, and type clearing afterward. Input count is cleared before
publishing output count. Only four-byte header and eight-byte biased-cursor
views are declared; the 28-byte stride is not an array-capacity claim.

The genuine copy helper takes **seven words**, not seven bytes. All five
actual 100-byte helper bodies independently equal both complete SDK references;
their block-read/store order and partial-overlap behavior are retained by
calling the helper, not replacing it with libc or a scalar loop. This is
reference evidence, not additional helper C credit.

SF3's **452-byte** level change instead adapts SF2's 436-byte source. The
whole natural PSX C independently matches retail, August and October. It
copies an eight-byte, alignment-two rectangle and clears/synchronizes the
screen before unsigned level clamp39 and signed multiplayer split29.
A signed halfword reload selects one of two address-only fog contexts at
split19; this is an extra formatting argument before the indexed level name.
The sound name reloads the level after the preceding external calls.
All three full input words, Push12/Halt4 choice and unconditional final
`continue = !no_continue` are preserved.

The overlay destination reuses the existing heap-origin view by name.
The incomplete multiplayer-byte view aliases the canonical byte, not a second
object. The two fog-context views observe only their addresses, with one-byte
SDA declarations; no string payload, original capacity or allocation is added.
Natural 32/32/80-byte stack reservations match the observed 200-byte frame
and argument offsets, not proven original local types or callee read lengths.
Sound-init and heap-clear calls remain genuine paired JAL roles: their operands
do not establish runtime overlay files, loaded images or callee C.

The old 368-byte originals remain **reference-only**, with PlaySong but no
ClearImage/DrawSync prefix; they are not equated to this source. Both actual
384-byte demos instead force level7 and ignore the first input, so their
addresses are null for the release C. No regional fallback, whole-image absence,
extra SDK credit or previously credited source/metadata change is implied.

SF2 pin `6ef5000ed2af227d414bf4fd296754abbacd15b3` supplies the two new
system-wrapper bodies. Both complete modules independently match all five
actual SF3 builds and both whole mapped originals: Close56 uses natural PSX C,
ScriptEvent44 the existing default CDK profile. The two other SDK bodies in
that peer delta were already canonical in SF3 and are not counted again.

Close reads the full 32-bit demo-window word and skips **only** `-1`.
It forwards every other full word to the already credited TextRemoveWindow,
then stores `-1`; no index check or ABI narrowing is added. Both its incoming
ReallyHalt edge and outgoing Remove edge independently agree with the
existing C bindings in every build. The new external SDA view observes four
bytes and allocates no storage.

The script wrapper reads the full word at message offset12 through a
minimum 16-byte read-only prefix, then forwards its unsigned high and low
16-bit halves as two full argument words. A corresponding 24-byte static
carrier has the callback at offset `0x10`, with all other five words fixed;
retail uses `0x8010F33C` and callback word `0x8010F34C`. Both original map
data entries were independently read, not inferred from a constant address
delta. This is static-carrier evidence, not a direct producer, recovered
dispatch consumer, complete message/table type, formal callback-return
convention or additional ScriptEvent implementation.

SF2 pin `30bf9d567bebc72f5f058d8935a5d8bc8bd408e9` supplies the cache-loader
and final-pause leads. The complete 152/240-byte SF3 modules independently
match all five actual builds with their first natural PSX C forms. The loader
uses the existing mode byte and two existing, aliased cache-base views;
its extra 20-byte branch is absent from SF2's 132-byte body. Null name clears
only cache byte zero. An unequal comparison reads the mode byte, forwards only
the low byte of full input flags, ignores the loader result, then copies the
possibly modified name even on failure. Equal names skip loading and copying.
The mutable input and unknown external name capacity are retained.

The pause callback reuses the canonical camera **address** and actor-zero
word. Its eight-byte flag view aliases that camera, not a second allocation.
After ForceOff(0,0), primary flag `0x10` invokes the real InfraredOff52 and
reloads flags before setting `0x100`. Multiplayer follows the observed guest
pointer chain and clears camera bit zero; otherwise a set second-camera bit
zero is replaced with `0x400`. The multiplayer byte is read again before
the authored object-mode call, then Pop is invoked. Actual starter fragments
produce this callback in A2 before the known Stall call in every build;
retail uses `0x8002C6C0/4/8`, not an assumed SF2 producer offset.
No full starter, object-mode, loader or camera allocation is claimed.
The mapped 132/164-byte originals remain reference-only for public152/240 C.
The preceding streamer is independently bounded at 200 SF3 bytes, not SF2's
180; it and the other uncredited loader/fade callees receive no C credit.

SF2 pin `2fe0ff63a823bd994dc0956f7de481fb669aa2eb` supplies three stall
leads. The separate 16-byte overlay callback and complete contiguous
224/196-byte parent/check module independently match all five actual SF3
builds with their first natural PSX C forms. The real parent produces the
callback's A1 argument; the intervening 88-byte fade callback is external-only,
not part of either public C module or a new credit.

SF3's 224-byte parent calls InterfaceSetMode with **12**, not SF2's 11.
Its subsequent full-state reload still tests states 11/12. State nine skips
all work. Otherwise it preserves Push9, loaded-byte clear, ordered fade
callback installation, the full third-word completion callback, halfword
timer clear and PauseXA(1). A nonnull name retains the unchecked formatter,
copy and stream sequence through a 24-byte local; format bytes and the
external name capacity remain unknown and are not committed as payload.
The mapped 176-byte parents are not called equivalent.

The 196-byte check preserves signed-halfword wrap and thresholds 31/76:
the first fade-completion branch skips that call's timeout path. Unlike
SF2's 176-byte body, the timeout path reads a mode byte and retains two
branch-specific address producers. Both independently resolve to the
already grounded streaming cache base in every supplied SF3 image. An
authored selected-address view represents that real second producer;
there is no second allocation, inferred original symbol, copied data or
alias credit. The mode byte aliases the HOG-footer byte where previously
covered; its NTSC binding is newly observed in this check, not an NTSC
HOG-reader C claim. The check reloads both completion bytes and may invoke
the full saved callback repeatedly, without a null guard or flag clear.
Only the small callback also matches both complete named originals;
the original 176-byte checks remain reference-only for this public196 C.
Loader, fade, interface, audio and library callees get no new C credit.

SF2 pin `e9b3ebbd5bc8ccdc05e4de3c6d48165f934e1d91` supplies the native
state-stack pair and IR callback. The complete contiguous 120-byte stack
module independently matches retail, October and PAL-S. Depth arithmetic is
unsigned and wraps; both routines store the new depth before accessing the
selected full-word slot. Push forwards its unchanged argument with literal
one, while Pop forwards the selected word with zero. No native bounds check
or inferred array capacity is added. The four-byte depth view independently
lies immediately before the already bound full system-state word.

The original mapped 116-byte Push and 96-byte Pop, plus the same-sized actual
August/NTSC assertion variants, remain reference-only, not 60-byte C matches.
The older Pop stores depth after reading its slot, unlike the new native C.
Those builds therefore have null native-stack coverage, not numeric fallbacks.
Actual caller roles, complete boundaries and depth/starter identities are
retained for the exclusions without inflating C progress.

The separate 40-byte IR module matches all five actual builds and both full
mapped originals. It forwards the named camera-root **address** and literal
three to the actual infrared helper, not a loaded third array word or Boolean.
An actual main-code starter produces its callback argument in every build;
SF3's observed producer offset is independently decoded, not copied from SF2.
The camera byte view is incomplete and externally bound, with no layout or
allocation claim. Neither starter, infrared helper nor generated switch table
gets new C credit.

Pinned SF2 `e69617527d5221937a858a371587b1f73a91cf93` supplies
TextInitialize336 and SysGetMovieStatus16. Both complete C modules independently
match all five actual SF3 builds. The initializer always copies 16 external
default bytes before testing its full-word argument. Nonzero input invokes the
eight-word camera-create ABI, reloads the camera word and ORs halfword one at
`+6`; zero input still performs the default copy. It clears eight 24-byte
windows and specified fields of 64 28-byte strings, preserving each string's
anchor and opaque bytes, then uses the existing 76-byte sprite initializer for
175 records. Default data remains externally bound, never committed as payload;
camera-create has only its genuine call-role/argument evidence, not new SDK C.

The older complete mapped initializer also occupies 336 bytes but loops over
**50**, not 64, strings. A separate private 50-string C calibration reproduces
that original; the public 64-string C matches January and SF3, not the older
body unchanged. The getter returns the full unsigned byte at an authored
aligned anchor `+3`, not a Boolean or four-byte status. Its five raw relocated
lookalikes per image are resolved by the already proved Halt boundary and a
separate main-code caller, not claimed as uniquely identifying signatures.
The four-byte view is not an original object declaration or allocation.

Pinned SF2 `5ee7d0618970eb4755e23f26f3d45b9c7f3242a6` supplies the state
family. Natural PSX C independently matches 18 actual regional bodies in three
whole-source groups: Save88 in retail/August/October, and Halt156/Halt12/Start44
in all five builds. The halt pair is one contiguous 168-byte module.
`SysReallyHalt` caches its byte before both vibration calls: state three stops
all songs, four skips StopSound, and five also closes windows. It then pushes
state two and initializes text with zero. `SysHalt` writes only that byte,
which is distinct from the full system-state word by four bytes in every
build; its identity follows the actual consumer and adjacency, not generic
tiny-store uniqueness. StartLevel stores byte one before StopMovie.

SF3 Save88 deliberately differs from the original 56-byte single-call wrapper:
after PauseTerrainStream and Push4 it reloads the selector byte and dispatches
the preserved full-word input to one of two static call targets. In retail and
October this is the already linked HOG footer byte, so no extra global or
allocation is introduced. The callback names are authored roles, not original
names or recovered runtime-overlay images. Both demos have no located full
88-byte body and receive no Save C credit; their observed entries before Pause
are different stack-pop routines, not guessed Save counterparts. Both complete
original 56-byte wrappers were calibrated separately with private C, not
misreported as public88/original56 equivalence. Existing Pause48/PauseTerrain96
and all SDK callees remain counted once or external-only.

Pinned SF2 `08cc3db0da24b515cc833f8642e12badba22a5f4` supplies
the new window family. Seven semantic bodies retain their ordinary
guard-first inline lookup, with only include/helper-prefix wiring and
definition ordering. The first five form one complete 1,004-byte module
in actual address order; Mini, Color and Background are separate units.
Natural PSX C independently matches 39 actual regional function bodies:
all eight in retail/August/October/NTSC and seven in PAL-S. The inline
lookup emits no separately credited helper, allocation or alias.

Constructor arguments remain full words compared with signed halfword
geometry in the minimum 24-byte view, even on an inactive geometry match.
Expiry is unsigned; it saves next **before** Delete and removes the
original node. New-slot scanning reads flags **before** the eight-slot
bound, including the adjacent word when all slots are busy, and does
not clear the string head. The internal remover has only an upper
pointer bound and reads next **after** its callback. Deferred removal
updates text even for an invalid index; immediate removal reloads the
head after Delete. No lower, null, active or ownership guards are added.

SF3 Background168 is a deliberate adaptation of the 152-byte source:
after publishing the new packet and flags, it initializes Poly4F and
stores halfword seven at `+4` **only if packet word zero is zero**.
An already initialized packet skips both writes. The observed four-word
guard adds 16 bytes; this is not unchanged source or blanket relocation.
Both original 152-byte bodies were separately calibrated with a private
complete original C unit, not the public SF3 168-byte source.

PAL-S has a distinct 72-byte Mini that ignores its second argument and
always clears `0x10`. It remains explicitly **uncredited**, not a
92-byte regional C match. Other builds test only Mini's low byte.
Original RemoveString180/Delete144/DeletePoly72 references and actual
RemoveString180/**Delete148**/DeletePoly72 bodies are fully bounded
without new SDK C credit or blanket equivalence. Existing Remove240
and external-only Remove264 coverage, Poly4F64 and Maybe172 credit
remain unchanged. The internal one-past table address is an identity
check, not a new message-object or runtime-overlay claim.

Pinned SF2 `a2e6cf83dbaa2b3a0fa6a7772263f3bf6807c52d` supplies
the new text636 family. Place/Move retain their complete function bodies;
Maybe changes only the address-only callback symbol and include/header
wiring. Each has a separate whole-source unit because the already
counted Translate132 and uncredited getter64 intervene. Natural PSX C
freshly matches **all five actual SF3 images and both complete named
original SF2 intervals**. No assembly, constraints or dummy storage are
added. The bounded views retain glyph16/string28; byte `+0x15` remains
unnamed, not a recovered complete original declaration.

Place uses signed X/anchor and byte width, with flag `0x40` taking
priority over `0x08` and signed center division truncating toward zero.
Its next-glyph X read deliberately precedes the final-index check.
Move reads the first Y even for an empty string, computes its wrapping
delta **before** Place, then reloads count. Nonempty strings reuse
Translate132 once; an empty string still receives the low-halfword Y
store through the reloaded glyph pointer. No extra guards are invented.

Maybe narrows the pause result to one byte and preserves unsigned tick
wrap. Its overdue branch can run while paused. `0xFFFFFFFF` suppresses
only queue registration, **not** the eight-word post
`(29,4,0xFFFE,0xFFFE,0,0,0,0)` or the later tick reload and `+1` store.
The conservative scan located Place/Move; Maybe additionally required
explicitly decoded absolute tick LUI/LW pairs, callback LUI/ADDIU and
consistent next-update GP references, not a widened discovery mask.

All five actual queue260 references call existing **ListAdd100**, not
append156; mapped queue268 instead calls Remove172 then Add100.
The actual callback348 differs from mapped396. These complete bounded
references, actual Post796 and getter64 receive **no new C credit** or
blanket original-body equivalence. SysIsPaused48 is independently
reconstructed and counted once below; all callback service targets are
also corroborated by their genuine calls within the actual callback.

Pinned SF2 `4a3ea24f2b4e404dacd8b137c5022739474f5c37` supplies the
five streaming bodies. The callback is natural CDK; the others are PSX,
with only Open's existing v0 carrier/empty tie and no emitted instructions.
All five are freshly exact in retail, October and PAL-S; four are exact
in August/NTSC too. Their 164-byte constructor remains a complete reference,
not the release 64-byte C. Four source groups preserve profiles and
coverage, including the contiguous Open88/HogBlock200 group in all five.

The callback invokes guest completion `+0x14` with **full** context
`+0x18`, reloads context after the call, and stores its low byte only when
the high byte is `0xFF`. Actual dispatch at `0x800A7214` loads the separate
callback at request `+0x10` and passes the request address. The initial
28-byte view is refined below to a 32-byte request within a genuine
36-byte pool slot. The independently inspected allocator uses 30 slots;
its 308-byte release body is now separately C-credited as `StreamRequest`,
while older 340-byte intervals remain external-only. Constructor kind
zero, six-argument ABI, and unguarded completion
store on a potentially null returned request are preserved.

Overlay loading retains wrapping 2,048-byte upward rounding and unsigned
capacity checks. Opening a streaming HOG publishes the supplied header
and starting sector after Search; it does not read that header. Block
streaming masks HeaderInfo's result to one byte, preserves context
`0xCD00CD00` as the capacity override, truncates byte offset/size with
`>>11`, and ignores the queue return. No new null, alignment, overflow or
success guards are added. Existing Search, position conversion and
HeaderInfo C are reused without duplicate credit.

Pinned SF2 `44d41686b57945faee3e38699ea8ca1638954501` supplies six
control bodies (700 bytes), and `16ee228cf48e6df130f68720b25a51fef36ea03d`
supplies Init88/Request308. All eight are natural PSX without assembly or
constraints, using six complete source modules. Seven are freshly exact
in **all five actual SF3 builds**; Request308 is exact in retail, October
and PAL-S, with the older assertion-bearing 340-byte variants uncredited.
The actual 104-byte Flush saves both node-next and request value before
Remove, then writes marker `+0x1C = -1` **after** it. Original 84-byte
Flush omits that store and is not an unchanged C match. Existing
Remove240 and older external-only Remove264 bindings retain their
previous separate coverage; neither is newly credited.

The state selector is a **full word**, zero selecting Run and otherwise
Pause. Pause snapshots the current **list node**, skips CACA/already-paused,
and calls Check(1) at least once until current changes. Lock returns one
after its Pause call even when the sentinel makes Pause a no-op. Context
flush compares full context, caches its walk head but reselects the
removal head, and treats the mapped AckVram-derived constant only as an
**address identity**, not a proved runtime overlay entry. The replacement
is the second of two adjacent identical eight-byte callbacks: the full
pointer producer selects it, and its JR delay slot **clears context
`+0x18`**, not an empty callback. The complete Check1200 release and
Check1228 older SF3 intervals are external-only, not an asserted match
to the mapped 1220-byte original.

The SDK APIs here are separate complete F308/B332/Sync32 bindings, not
the earlier CdControl316. Explicit high/low pairs, including nonadjacent
delay-slot accesses, nested shared targets/data and closed jumps are
independently checked. They add no SDK C credit. Init clears current and
both head words, **not** the terrain-pause byte, and initializes only
30 markers and indices in real 36-byte slots. Texture-cache storage is
an incomplete linked word view; its assigned base is address-only.
Request rejects the first full destination/context duplicate, claims the
first **nonzero** marker, preserves padding/index, truncates kind to one
byte, reselects its head, and reloads kind after ListAddToEnd.
Exhaustion still appends null and then reads kind: no new guard is added.

The adjacent SF3 synchronous wrapper is **128 bytes**, adding a mode-zero
call to a separately bounded 240-byte helper and the existing Unpause
before the two-Check(0) loop. Two bounded natural C shapes produce 136
bytes with a cached S0 base instead. Both that wrapper and helper stay
private/uncredited; the pinned 104-byte SF2 C is not imported unchanged.

Pinned SF2 `1e82d4d3137f8cc68c8c51d16eac5fde0dd5bcf2` supplies the
natural PSX HOG-open sources. SF3 Common is **360 bytes**, not the native
SF2 288-byte or named 344-byte body: it captures the initial CD sector and
raw file-size word before reading/closing, then conditionally stamps
`+0x7F8/+0x7FC` only for nonnull output, a nonzero byte flag, and
`data_offset == 2048`. Its extra path is independently reconstructed C;
all 360 bytes match retail, October and PAL-S. Common's 416-byte and
DirectoryOnly's 328-byte August/NTSC assertion variants are full reference
bindings only, explicitly uncredited as release C.

DirectoryOnly retains its unchecked allocations, early leaks, signed
directory-size maximum, and **raw-header** output. Open instead returns an
allocated eight-byte handle whose observed first word holds the header.
Its sentinel test is address identity, not a string comparison or a
recovered sentinel value. Open's complete 120 bytes match all five builds.
Source units are split to preserve whole-source ordering and differing
regional coverage/assembler profiles; no extraction guard was weakened.

Pinned SF2 `befab002ea78672903df48c74febf7867b52dda3` supplies the
natural CDK 92-byte reader, exact in both named originals and all five
actual SF3 builds. Success writes the initial CD sector at `+0x7F8`,
**then reloads** raw file size from `file+4` into `+0x7FC`; failure returns
zero without stamping, but the read itself can modify its buffer.
It neither checks the byte count nor closes the file. Unlike Common,
its size is not captured before reading or the first footer write.
These two independently checked producers ground the formerly neutral
tail word as runtime file-size metadata, not necessarily an on-disc value.
The minimum sector view remains 2,048 bytes with no allocated data.

Pinned SF2 `e20e6b0ff483d504547a926cfe36259d1e225929` supplies the
natural CDK loader reset and linked MIDI lookup, exact in all five builds.
Four GP word bindings are independently tied to both native bank64
references and the MIDI56 head load; those bank bodies receive no C
credit. MIDI lookup compares the full ID at node `+8`, follows `+12`,
and returns the first guest node or zero. The real caller stores full
V0 at record `+28`; this is not SF1's descriptor-array index API.
Linked aliases and the 16-byte node are minimum authored views, not
recovered original SF3 declarations.

The SF2 prototype map names fifty-six further routines. These include
complete instruction sequences shared with all five supplied SF3 builds;
`EGSDisplayBuildLineF` and `EGSDisplayBuildTile1` instead have the additional
SF3 first-word clear. `iTextGetWindowOffsets` matches four SF3 builds but has
no full exact hit in the PAL-S demo. `SYSGameInit` additionally clears one
absolute word in SF3, and `GameSysTableHook` needs actual per-build data
bindings. Both retreat predicates also require data and internal-jump
relocations. The allocator initialization needs actual heap/GP bindings;
three other allocator bodies are release variants matched in only three
builds. The sound excite setter/getter also need their actual per-build GP
word bindings. Their C was reconstructed in this project and compiled byte
for byte against SF3 retail.
`EGSListFind` also appears in SF1 retail, but its SF1 version returns a Boolean;
the SF3 code returns the matching node address.

| Name | SF2 mapped prototype | SF3 retail | Exact bytes |
| --- | --- | --- | ---: |
| `EGSCameraSetReferenceAnim` | `0x80015C28` | `0x800160E8` | 40 |
| `EGSListFind` | `0x800256D0` | `0x800263A8` | 64 |
| `GameCameraCurrentModeGetDefaultDistance` | `0x80035B80` | `0x80036A9C` | 60 |
| `GameCameraCurrentModeGetDefaultPitchAngle` | `0x80035BBC` | `0x80036AD8` | 60 |
| `iFaceCollisionClearOutTempProximityBits` | `0x800AEC04` | `0x800B7230` | 52 |
| `CollisionGetHumanSphereCenter` | `0x800976EC` | `0x8009F0E8` | 56 |
| `EGSDisplayGetHA` | `0x80015D20` | `0x800161E0` | 68 |
| `IsWideDoor` | `0x800A7468` | `0x800AF20C` | 84 |
| `npcForcePath` | `0x80083658` | `0x80089D14` | 64 |
| `BFSet` | `0x80040A64` | `0x80042DD4` | 60 |
| `BFCompNZ` | `0x80040AF8` | `0x80042E68` | 76 |
| `BFCompEQ` | `0x80040AA0` | `0x80042E10` | 88 |
| `EGSDisplayHAGetHipMotionArray` | `0x80015DA8` | `0x80016268` | 76 |
| `ReadVarLen` | `0x800F77C0` | `0x80101244` | 72 |
| `snd_ResetControllers` | `0x800F7DB4` | `0x80101838` | 64 |
| `EGSDisplayFlashlightInit` | `0x800175C4` | `0x80017A80` | 84 |
| `GetTPage` | `0x800EE428` | `0x800F75D0` | 60 |
| `snd_ToneOwnerProc` | `0x800F433C` | `0x800FCB1C` | 48 |
| `TextSpriteInitialize` | `0x800A08B4` | `0x800A86B4` | 76 |
| `ShadowCalculateProjectionMatrixTranslation` | `0x800AA664` | `0x800B2488` | 100 |
| `GetFuzzyDistancePoint2Point` | `0x80096F4C` | `0x8009E8D0` | 140 |
| `GameSysFuzzyDistPt2Pt` | `0x8009CB44` | `0x800A45E0` | 140 |
| `iTranslateString` | `0x800A0664` | `0x800A8464` | 132 |
| `MovementBasicInfoReset` | `0x80063B00` | `0x80068874` | 156 |
| `MovementBasicInfoUpdate` | `0x80063B9C` | `0x80068910` | 204 |
| `MovementBasicInfoUpdateCurrent` | `0x80063C68` | `0x800689DC` | 136 |
| `movementGobjIsStopMoving` | `0x80063950` | `0x800686C4` | 144 |
| `iJoystickGobjIsInRegularOrFallingRunAnimation` | `0x8004F780` | `0x80052FF4` | 112 |
| `a_prim` | `0x80012F80` | `0x80013114` | 64 |
| `AddPrim` | `0x800EDD78` | `0x800F6F20` | 60 |
| `EGSGeometry_GetFuzzyDistancePoint2Point` | `0x80027074` | `0x80027D88` | 148 |
| `EGSDisplayBuildLineF` | `0x80012C08` | `0x80012D8C` | 48 |
| `EGSDisplayBuildTile1` | `0x80012C34` | `0x80012DBC` | 44 |
| `iTextGetWindowOffsets` | `0x800A1874` | `0x800A96CC` | 156 |
| `EGSDisplayFlashlightFrame` | `0x80017618` | `0x80017AD4` | 20 |
| `GameCameraGetPrimaryGobj` | `0x80031488` | `0x800321EC` | 12 |
| `GameCameraRequestCut` | `0x80035474` | `0x8003636C` | 12 |
| `snd_RegisterXABlockWithLoc` | `0x800F4450` | `0x800FCC30` | 24 |
| `snd_MuteMIDIChannel` | `0x800F6F0C` | `0x80100964` | 24 |
| `snd_UnmuteMIDIChannel` | `0x800F6F24` | `0x8010097C` | 28 |
| `EGSDisplaySetCollideXZ` | `0x80017794` | `0x80017C50` | 16 |
| `EGSDisplaySetCollideY` | `0x800177A4` | `0x80017C60` | 12 |
| `SYSGameInit` (adapted) | `0x8002C4B8` | `0x8002D288` | 24 |
| `GameSysTableHook` | `0x8002C4E4` | `0x8002D2BC` | 24 |
| `JoystickGobjIsInRetreat` | `0x8004E214` | `0x80051864` | 88 |
| `JoystickGobjIsInFullRetreat` | `0x8004E26C` | `0x800518BC` | 88 |
| `EGSMemInit` | `0x800254C0` | `0x8002622C` | 44 |
| `EGSMemRegisterVariableOverlayEnd` | `0x800254EC` | `0x80026258` | 12 |
| `EGSMemMalloc` | `0x80025544` | `0x80026274` | 108 |
| `EGSMemFree` | `0x800255D4` | `0x800262E0` | 12 |
| `snd_SetGlobalExcite` | `0x800F2DBC` | `0x800FE844` | 40 |
| `snd_GetGlobalExcite` | `0x800F2DE4` | `0x800FE86C` | 12 |
| `iSniperGetHighestSetMode` | `0x800473D8` (mode-8 variant) | `0x800496CC` | 64 |
| `EGSHogGetBlock` | `0x800269C0` | `0x800276D4` | 112 |
| `EGSHogGetBlockSize` | `0x80026A30` | `0x80027744` | 104 |
| `EGSHogGetBlockInfoFromHeader` | `0x80026DA4` | `0x80027AB8` | 304 |
| `sf3_hog_open_with_buffer` (authored name) | not in either MAP | `0x8002753C` | 144 |
| `sf3_hog_close` (authored name) | not in either MAP | `0x80027644` | 108 |
| `SysIsPaused` | `0x8002B93C` | `0x8002C7BC` | 48 |
| `EGSDisplayInfraredOff` | `0x80018F18` | `0x800198C0` | 52 |
| `EGSDisplayRegisterInfraredModel` | `0x8001A0B4` | `0x8001AA9C` | 12 |
| `ParticleInitLifeColorNoInfrared` | `0x8006A4B4` | `0x8006F944` | 24 |
| `EGSDisplayPacketAreaFree` (adapted) | `0x800158A4` (80-byte reference) | `0x80015D50` | 108 |
| `ParticleInitAngle` | `0x8006A4A0` | `0x8006F930` | 20 |
| `EGSDisplayRequestAnimateHMD` | `0x8001A0C0` | `0x8001AAA8` | 124 |
| `ParticleInitDirectionZero` | `0x8006A66C` | `0x8006FA78` | 40 |
| `EGSDisplayHMDSortOffset` | `0x800191F0` | `0x80019B94` | 112 |
| `EGSDisplayPointSourceOff` | `0x8001757C` | `0x80017A38` | 72 |
| `EGSDeviceGraphicsGetColorMode` | `0x80020E04` | `0x80021F50` | 20 |
| `EGSDeviceGraphicsSetResolution` | `0x80020E18` | `0x80021F64` | 36 |
| `EGSFrameUpdateNode` | `0x80023EA8` | `0x80024C14` | 32 |
| `EGSFrameRotateLocalYXZ` | `0x800242E0` | `0x8002504C` | 36 |
| `EGSFrameSetPosition` | `0x80024B68` | `0x800258D4` | 204 |
| `GetVideoMode` | `0x800EFDF0` | `0x800F8FF8` | 16 |
| `EGSMathArccos` | `0x8002917C` | `0x80029E88` | 80 |
| `EGSMathINT_SolveLinear3VectorEquationForParameters` | `0x8002386C` | `0x800245D8` | 88 |
| `snd_IsCurrentTransferComplete` | `0x800F55A4` | `0x800FEFFC` | 12 |
| `SysSoundIsXAPlaying` | `0x800891BC` | `0x80090028` | 32 |
| `snd_PauseAllMIDIStreams` | `0x800F70B8` | `0x80100B10` | 16 |
| `snd_UnpauseAllMIDIStreams` | `0x800F70C8` | `0x80100B20` | 12 |
| `snd_UnlockEventProcessing` | `0x800FE6D0` | `0x80107E68` | 12 |
| `snd_PauseAllSoundEvents` | `0x800FE6DC` | `0x80107E74` | 16 |
| `snd_UnpauseAllSoundEvents` | `0x800FE6EC` | `0x80107E84` | 12 |
| `snd_SetXACallbackFunction` | `0x800F2F00` | `0x800FB6C4` | 20 |
| `snd_XAFunctionsNeeded` | `0x800F2E20` | `0x800FB5E4` | 24 |
| `SysSoundIsXAQueued` | `0x80089A9C` | `0x80090B64` | 24 |
| `SysSoundGetMasterVolume` | `0x800887D0` | `0x8008F4F4` | 20 |
| `SysFlushXA` | `0x800887E4` | `0x8008F508` | 40 |
| `SysSoundSetReverbDepth` | `0x80089AB4` | `0x80090B7C` | 56 |
| `SysSoundSetShootingExciteLevel` | `0x80089F5C` | `0x8009107C` | 52 |
| `DamageInit` | `0x800851EC` | `0x8008B8F4` | 28 |
| `LevelTimerSetParameterAndDeath` | `0x8002DA04` | `0x8002E7C4` | 32 |
| `LevelDoRestart` | `0x8002D55C` | `0x8002E3B8` | 68 |
| `LevelGetModel` | `0x8002D168` | `0x8002E028` | 72 |
| `LevelRemoveContactMeiXingMsgForRadio` | `0x8002E394` | `0x8002F160` | 68 |
| `iLevelAddingObjectiveMsgDelayedByXA` | `0x8002E34C` | `0x8002F118` | 72 |
| `EGSDisplaySetTerrainFog` | `0x80015C98` | `0x80016158` | 28 |
| `EGSDisplayRegisterLevel` | `0x80012680` | `0x80012780` | 12 |
| `EGSHAnimationInit` | `0x80015CB4` | `0x80016174` | 36 |
| `SysXAGetQuipID` | `0x800891DC` | `0x80090048` | 16 |
| `EGSDisplayTextOverMovies` | `0x80017860` | `0x80017D1C` | 44 |
| `TextSetStringSpeed` | `0x800A204C` | `0x800A9EBC` | 60 |
| `GSActivateGameObject` | `0x8009E0F0` | `0x800A5CC8` | 36 |
| `GSDeactivateGameObject` | `0x8009E114` | `0x800A5CEC` | 56 |
| `SetNextTickAllowMsgLongText` | `0x800A4D7C` | `0x800ACC00` | 32 |
| **SF3 map-guided/native subtotal** | | | **6,604** |
| **Grand total** | | | **30,908** |

The pinned public SF2 `EGSDisplayFlushCamera` at
`3b25ff43f8886d4685c3fa072ae5a8eed7a488b2` supplies an include-only C
adaptation. Before reading that body, the complete72 routine was independently
unique in all five SF3 inputs, SF2 disc4, January and retail. Both original
maps give72-byte bounds; all four genuine calls bind the fresh canonical
88-byte `EGSListFlush`. The SF3 full104 context ends with canonical
`EGSDisplayNoSort`32, whereas SF2 has a separate20-byte fog routine between
them, giving124 bytes. Those neighborhoods are not equivalent.

First private and unchanged public C each matched all eight whole72 bodies
with the existing CDK/default-G0/noGP profile. Four ordered calls use byte
offsets140/144/148/152, then a word-zero store at156. The minimum160-byte,
naturally aligned accessed view does not establish an original camera
layout, array, capacity, count, ownership, formal ABI or runtime guarantee.
Only the new72 root bytes receive credit; existing callees and FOG scopes
are unchanged.

SF2's public `EGSDisplayGetHMDSector` at
`3f121f2b27c7499b66c8f01f3a1ebdd3183bfcfd`, blob
`9a0f989e317f94f4e570304f0e3c3cef2c19d297`, supplies another include-only
adaptation. Complete76 roots and the existing complete208-byte point-sector
callee were independently unique in all eight originals before reading C.
Both original maps, full EXE/boot hashes, the prior canonical caller at
`0x800196E8`, and a1479-file metadata audit preceded the first compile.
Five historical native reference records were retained, not treated as
prior C. The adjacent held56/60 predicate was not read, retried or used for
132-byte context qualification.

First private and unchanged public76 C each matched all eight whole bodies
with the existing CDK/default-G0/noGP profile and compatible point API.
It reads a guest-address slot at HMD+12, then referenced words20/24/28,
preserves wrapping32-bit Y negation in a local vector, and returns the
full result of the canonical208 call. Minimum16/32 naturally aligned
accessed views are not original types/layout/ownership/capacity/formal ABI
or runtime-safety claims. The existing point-sector C, declaration and
208-byte credit remain unchanged; only the new76-byte root is added.

The newly reconstructed `TextSetStringSpeed` calls the independently bounded
64-byte `iGetString` entry, returns zero when that entry yields no string,
and otherwise returns the previous unsigned speed halfword at offset22 before
storing the low halfword of the new value. Its complete 60-byte C body compiles
exactly in both named SF2 prototypes and all five SF3 executables. Only the
genuine JAL target differs across those bodies. The getter is an address and
native-body reference here, with no added C credit. The ticket and string
views describe observed accesses, not recovered original types or ABI.

`GSActivateGameObject` and `GSDeactivateGameObject` are adjacent complete
map-named functions in both SF2 prototypes. Each occurs uniquely in all five
SF3 main executables. Their only cross-build instruction difference is the
genuine `SHReq` call target. One unchanged, independently authored C module
reproduces both complete functions at all seven addresses with the pinned CDK
compiler, adding 92 main-code bytes. The minimum input view reads a signed
halfword at offset 2; deactivation also checks bit 0 of byte 39. It does not
recover the original structure, formal return type, or `SHReq` C body.

`SetNextTickAllowMsgLongText` is a complete 32-byte function in both SF2
prototype maps. Both maps name its GP-relative word as
`gNextTickAllowMsgLongText`. The same eight-instruction body occurs in all
five SF3 main executables; only the two GP offsets change. Its unchanged
natural C compares the unsigned current word with the incoming value and
stores the larger value. Pinned CDK builds match both SF2 originals and all
five SF3 bodies. The SF3 word addresses are derived from each verified boot
GP and the native load/store offset; the original formal parameter type
remains unconfirmed.

The **own reconstructed** `EGSDisplayTextOverMovies`44 sets bit4 of
halfword6 when the incoming second word's low byte is nonzero, and clears
bit4 otherwise, preserving the other low16 bits. Only the low byte is
tested: an incoming word256 takes the clear path. The required view is
at least8 bytes and naturally halfword-aligned. There is one conditional
halfword read and one halfword write in the return delay slot, with no
null guard, calls, GP access or stack frame. The authored byte pointer,
byte flag, uint16 access and void call view do not establish original
display types, layout, allocation, ownership, prior contents, boolean
conventions, formal return/prototype/ABI or rendering/runtime guarantees.

Before C, complete44 was independently unique in all seven inputs.
Both original maps/extents and executable hashes, all291 canonical
intervals, 1339 recursive native-JSON files, prior private intervals and
real startup GP/BSS were checked. Only genuine J16 relocation varies,
and must close at root36; ANDI255, OR4, ANDIfffb, LHU/SH6, branch4-to24,
registers and delays stay fixed. January's named root is `0x80017830`.
First ordinary private and identical public complete44 match all seven
inputs with existing CDK/G8/default-G0/noGP settings, without retries,
source variants, new flags, types, qualifiers, barriers, forcing or
tooling changes. All eleven reachable instructions count, including both
branch arms and the SH return delay; boot code, data, reference routines
and alignment add no extra C credit. All older rows, C, APIs and private
holds remain unchanged; this is not sibling-source import credit.

The **own reconstructed** `SysXAGetQuipID`16 returns a signed halfword
from retail `0x801388A8`, sign-extended to the full32 result. There is no
input use, guard, store, call or root GP access. The minimum2-byte view and
int32/void interface do not establish an original global type or name,
owner, allocation, initial contents, identifier domain, status convention,
formal prototype, ABI or runtime outcome.

Before C, complete48 with the preceding canonical `SysSoundIsXAPlaying`32
was independently unique in all seven inputs. Both original maps/extents
and executable hashes, all290 canonical intervals, 1311 recursive native-
JSON files, prior private intervals and real startup GP/BSS were checked.
The canonical neighbor's full32 hashes, actual addresses and genuine
callee bindings were freshly verified in every input. Only reference
JAL8 and root LUI32/LH36 address fields vary; ANDI255, stack operations,
registers and delays remain fixed. A generic LUI/LH/JR/NOP16 is not
standalone identity. January's named root is `0x8008BEE8`; neither original
map has an exact label for the halfword.

First ordinary private and identical public complete16 match all seven
inputs with existing CDK/G8/default-G0/noGP settings, without retries,
source variants, new flags, types, qualifiers, barriers, forcing or tooling
changes. All seven data addresses are also word-aligned, so this does not
relax halfword alignment validation or import sibling tooling. Only the
four reachable root instructions count; the canonical32 neighbor, its
callee, boot code, data and alignment add no extra C credit.

The **own reconstructed** `EGSHAnimationInit`36 clears one full word at
each offset2236,2064,...,0 from retail `0x80122908`: fourteen writes with
stride172, not a byte fill. Before C, whole36 and canonical terrain28 plus
root36 context64 were independently unique in all seven inputs. Both
original maps/extents and executable hashes, all289 canonical intervals,
1291 recursive native-JSON files, prior private intervals and real startup
GP/BSS were checked. The terrain28's complete hashes and addresses were
freshly verified. Only genuine terrain-GP and dynamic indexed root LUI4/
SW12 address fields vary; literal2236, stride172, ADDU, BGEZ20-to4,
registers and delays remain fixed.

Both original maps label the indexed base `gHAnimationArray`; January's
root is `0x80015C84`. The external opaque byte-array view covers only the
minimum2240 bytes required by the observed word accesses. It recovers no
original record type, complete allocation, array capacity, owner, initial
contents, formal prototype, ABI or runtime initialization guarantee.
Dynamic indexing is present in the native instructions: this is not an
array workaround for a mixed-GP scalar, and the root has no GP accesses.

First ordinary CDK36 is a nonmatch with hoisted base/address and different
registers. One unchanged-source build with the existing PSX profile, then
identical public source, match whole36 in all seven inputs using G8/default-
G0/noGP. No source variants, new flags, types, qualifiers, barriers, forcing
or tooling changes are used. Terrain28, startup, data, padding, reference
helpers and the fourteen cleared words add no further C credit.

The **own reconstructed** `EGSDisplayRegisterLevel`12 stores the full
incoming A0 word once at the minimum4 word view `0x80121974`. It neither
dereferences that word nor validates it, calls another routine, normalizes
it or adds another store. The void/unsigned word interface is authored;
neither original type, pointee layout/bounds, owner, initial contents,
formal return, prototype, ABI nor runtime registration guarantees are
inferred from the provisional map name.

Before C, the complete112 context with the next named initializer100 was
independently unique in all seven inputs. Both original maps/extents and
executable hashes, current287 canonical and prior private native intervals,
and real startup GP/BSS were checked. Only genuine GP data fields, the
reference's LUI/dynamic-ADDU/SW address pair and five JAL targets vary. The
repeated JAL76/84 pair shares one entry, while loop constants180/20,
BGEZ60-to44, registers and delay slots remain fixed. The generic store/
JR/NOP12 is not standalone identity. First ordinary private and identical
public C match whole12 in all seven inputs using existing
CDK/G8/native-SDA/real-GP settings, without retries, source variants,
new flags, types, qualifiers, barriers, forcing or tooling changes.
Only three reachable instructions/JR4/NOP8 count; initializer100, its
callee entries and indexed data, startup code and alignment add no C credit.

The **own reconstructed** `EGSDisplaySetTerrainFog`28 stores the unsigned
32-bit sum of the second incoming word shifted left16 and the sign-extended
low16 of the first word. This is addition modulo32, not bitwise OR: the
signed low halfword can affect the upper halfword. The minimum4 word view
at `0x80121958` has the original-map label `gTerrainFog`, but the source does
not certify its original type, owner, initial contents, fog distance units
or original API/ABI. The void interface and unsigned word view are authored.
No input guard, normalization, extra store or data allocation is added.

Before C, complete28 and the full100 context with canonical fog16/color56
were independently unique in all seven inputs. Both original maps/extents
and executable hashes, complete unchanged canonical neighbor hashes and
actual addresses, current286 canonical and prior private native intervals,
and real startup GP/BSS were checked. Only the genuine GP-relative SW16
address field varies; shifts, signed extension, addition, registers and
delay slots remain fixed. The first ordinary private and identical public
C match whole28 in all seven inputs with existing CDK/G8/native-SDA/real-GP
settings, without a PSX retry, variants, new flags, types, qualifiers,
barriers, asm, forcing or tooling changes. Only seven reachable
instructions/JR20/NOP24 count; canonical fog16/color56, startup code,
global data and alignment add no C credit.

The **own reconstructed** `iLevelAddingObjectiveMsgDelayedByXA`72 is the
callback that the earlier radio reconstruction treated only as an entry
address. If the minimum byte view at `0x80122420` is nonzero, it calls the
existing three-word queue view with its own raw entry address, full1 and
full0; otherwise it calls another entry with full0. The root has no direct
data stores. Both callee bodies remain unclaimed, and the void and word
call views do not establish original prototypes, formal returns or ABIs.
Neither original boolean storage, the byte's original owner/type/contents,
actual XA runtime state, timing units for1 nor scheduler guarantees are
inferred from the provisional map name.

Before C, the complete72 and its full192 context with radio68/objective52
were independently unique in all seven inputs. Both original maps/extents
and executable hashes, current285 canonical and prior private native
intervals, and real startup GP/BSS were checked. Fresh complete canonical
radio68 hashes co-bind this callback entry and the queue entry. Self-address
LUI20/ADDIU24 points at the root and internal J40 closes at56; only genuine
address/call fields vary, with constants, relative branches and delay slots
fixed. The first ordinary private and identical public C match whole72 in
all seven inputs with existing CDK/G8/default-G0/noGP settings, without
source variants, new flags, types, qualifiers, barriers, asm or tooling
changes. Only eighteen reachable instructions/RA56/SP60/JR64/NOP68 count;
canonical radio68, the separate unlinked objective52, other callee entries,
startup code, data and alignment add no C credit.

The **own reconstructed** `LevelRemoveContactMeiXingMsgForRadio`68 first
calls one entry with the full word zero, then reads the minimum byte view at
`0x80122314`. If nonzero, it clears that byte and calls another entry with
the raw code address `0x8002F118`, full40 and full0. This round treated the
callback and both callees as address-only views; the later independent72
callback reconstruction is described above. Neither round certifies the
callees' bodies, original prototypes or ABIs. The void root and word-call interfaces
are authored; the byte is not certified as original boolean storage.
Neither timing units for40 nor actual Mei Xing runtime presence are claimed.

Before C, both the complete68 and its full120 context with the next named52
were independently unique in all seven inputs. Both original map extents,
full executable/map hashes, current284 canonical and prior private native
intervals, and real startup GP/BSS were checked. Four LBU/SB fields co-bind
the same byte, two JALs share one entry, and the callback address is72 bytes
before the root; only genuine address/call fields vary. The first CDK68
has three words scheduled differently. One unchanged-source existing PSX
profile matches whole68 in all seven private and identical public builds.
Existing PSX/G8/native-SDA settings suffice, without new flags, types,
qualifiers, barriers, asm, source variants or tooling changes.
The separate unlinked52 and its far-word source model are untouched and
not exported. Only seventeen reachable instructions/RA52/SP56/JR60/NOP64
count; the adjoining52, original callback72/actual callback entry, other
entries, startup code, data and alignment add no C credit.

The **own reconstructed** `LevelGetModel`72 loads the full word at
`0x8012235C`, passes it with the unchanged first input and second input address
to one call entry, and preserves the full returned word. A nonzero result
causes one full zero-word store through that same second input; zero causes
no root store. The word address is a minimum four-byte view, not a proven
original output type, allocation, nullability contract, or model format.
Both original maps label the loaded address word `gPermHogFile`; its contents
are not certified as a valid header pointer. The actual callee `0x800277AC`
is an address-only call view, not reconstructed callee C, its original
prototype, result-status semantics, or ABI.

Before C, the complete72 was independently unique in all seven inputs.
Both named map extents and full executable/map hashes, current283 canonical
and prior private native intervals, and real startup GP/BSS were checked.
Only the genuine LUI20/LW24 address pair and JAL32 vary; all other words,
branches and delay slots remain fixed. The first ordinary private and
identical public C match the full72 in all seven inputs using existing
CDK/G8/default-G0/noGP settings, without source variants, new flags, types,
qualifiers, barriers, asm, or tooling changes. Only the eighteen reachable
instructions, including RA52/S056/SP60/JR64/NOP68, count; the call entry,
loaded data, startup code and alignment add no C credit.

The **own reconstructed** `LevelDoRestart`68 performs five calls in native
order: two entries without argument setup, existing `InterfaceForceOff(0, 0)`
view, one-word fourth entry with zero, and canonical `SysHalt(3)`.
The first, second and fourth entries remain address-only references, not
reconstructed game/SDK bodies or certified original prototypes/ABIs.
The void and nullary/word interfaces are authored caller views, not original
formal returns, runtime guarantees, units or state-transition policy.

Before C, the complete68 was independently unique in all seven inputs.
Both original maps/extents and executable hashes, current282 intervals
and private holds, and real startup GP were checked. Only five real JALs
vary; every other word and argument constant remains fixed. Fresh complete
canonical `SysHalt`12 hashes fix the final call, while fresh actual
`iSysFinallyPause`240 hashes and its existing `InterfaceForceOff` binding
co-bind the third entry.

The first ordinary CDK68 is a one-word nonmatch at32: MOVE A1,A0 rather
than native MOVE A1,ZERO. The unchanged source's first existing PSX-profile
build and identical public build match whole68 in all seven inputs.
No new profiles, types, flags, qualifiers, barriers, variants, forcing or
tool changes are used. Only its seventeen reachable instructions,
including RA52/SP56/JR60/NOP64, count. Canonical Halt12, pause240,
other callee entries, boot, data and alignment receive no extra credit.

The **own reconstructed** `LevelTimerSetParameterAndDeath`32 loads an
address word at retail `0x80122414`, stores the low byte of full incoming
A0 at loaded address+45, reloads the same address word, then stores the
low byte of full A1 at address+18. Existing `SfAddress`/byte views and
the fullword arguments/void interface are authored, not original global
or pointee types, allocation, bounds, nullability guarantees, ownership,
field meanings, prior contents, units, status or ABI.

Before C, the complete32 was independently unique in all seven inputs.
Both original maps/extents and executable hashes, current281 intervals
and private holds, and real startup GP were checked. Only two genuine
repeated LUI/LW address pairs vary; all other words, including offsets45/18,
remain fixed. First ordinary private and identical public whole32 match
all seven using existing default CDK/G8-G0/native-LUI settings, with no GP
reference, new types, flags, qualifiers, barriers, variants, forcing or
tool change. The reload is preserved without caching or `volatile`.
Only eight reachable instructions, including JR24/SB-delay28, count;
the original neighbor140, boot, data and alignment receive no extra credit.

The **own reconstructed** `DamageInit`28 clears both existing callback
words, then stores byte zero at retail `0x8012263E` and byte16 at
`0x8012263D`. The minimum word/byte views and void interface are authored;
they do not establish original global types, boolean storage, a capacity
or limit meaning for16, ownership, prior contents, startup timing, units,
status or ABI.

Before C, the complete canonical setters32+root28 context60 was freshly
unique in all seven inputs. Both original maps/extents and executable
hashes, current280 intervals/private holds, startup GP, and the complete
canonical setters' hashes/bindings were rechecked. Only eight real GP
fields vary; all other words, including literal16, remain fixed. The
initializer was reference-only in the earlier callback round.

First ordinary private and identical public whole28 match all seven
inputs with existing CDK/G8/native-SDA/real-GP settings. The general
byte-data validator and reserved-GP guard are unchanged; there are no
candidate-specific addresses, source variants, new types, flags,
qualifiers, barriers or forcing. Only its seven reachable instructions,
including JR20/NOP24, count. The canonical setters32, boot, data and
alignment receive no additional credit.

The **own reconstructed** shooting-excite wrapper52 stores byte1 to the
anonymous minimum-one-byte field at retail `0x80121EDB`, then calls the
known Queue entry with raw callback entry `0x80091070` and full words ten
and zero. Before C, its complete callback12+root52 context64 was unique
in all seven inputs; both maps/extents, executable hashes, all277 prior
intervals, private holds, startup GP and the existing canonical
`iMaybeTextUpdate`172 caller were checked. The code-address pair points
back12 to the native callback, whose SB0 and the root's SB1 bind the same
byte. This establishes the observed relationship, not generic callback
identity or an original global name, boolean type, owner, initial value,
units, callback prototype, formal return or ABI.

R123 originally stopped **before compilation** because the matcher rejected
that genuine byte address; it was neither a C nonmatch nor a match.
[The separately published general tooling fix](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/a84d739bdbca9032ec0faf7e699b295cf87adeae)
uses existing compiler extern-byte metadata while preserving code,
wider-access and exact-link checks. The unchanged first private and
identical public whole52 then match all seven inputs with existing
CDK/G8/native-SDA/real-GP settings, without source variants, new types,
flags, qualifiers, barriers or forcing. Only its thirteen instructions,
including RA36/SP40/JR44/NOP48, count. The callback12 remains native-only,
its incomplete byte-array declaration is code-address-only, and the Queue
service is an entry reference, **not reconstructed C**. Callback, service,
existing caller, boot, data and alignment receive no extra credit.

The **own reconstructed** game reverb wrapper56 sign-extends the
low16 of its first full input word. Its second argument is the
sign-extended low16 of **60 times the second full word**, with
unsigned 32-bit wrapping before narrowing; signed multiplication
overflow is not used. Its third full-word argument is three.
These are authored input/call views, not recovered SDK prototypes,
formal returns, units, timing scales, status or ABI guarantees.

Before C, both the complete56 and its preceding canonical
XA-query24 context80 were independently unique in all seven
inputs. Both maps/extents, executable hashes, the canonical
query's full bytes and startup GP were freshly checked. Only
the context's real LUI/LW pair and the genuine call vary;
arithmetic, sign extensions and remaining instructions are fixed.
The call target is an **address reference only**, not SDK
callee body/C/type or ABI certification.

The first ordinary private and identical public whole56 match
all seven inputs with existing default CDK/G8/G0, without new
types, flags, qualifiers, barriers or forcing. Only its fourteen
reachable instructions, including RA40/SP44/JR48/NOP52, count.
The existing query24, callee entry, boot, data and alignment
gain no additional credit; no private SDK body was imported
or retried.

The **own reconstructed** game XA-flush wrapper40 preserves the
two observed calls in order: native SDK UnprepareXA112 at retail
`0x800FB758`, then canonical UnpauseTerrainStream20. Its nullary
SDK call view and void wrapper API are authored descriptions of
the caller, not recovered SDK prototypes, formal returns, status,
callback types or ABI guarantees. No argument setup or guard is
added.

Before C, the whole40 was independently unique in all seven
inputs and the SDK112 reference was separately unique, with
both maps/extents and executable hashes checked. Only genuine
JALs, the SDK's actual GP fields and real LUI/SW pair vary;
remaining instructions are fixed. Its full-word minimum-four-byte
data roles, canonical master20/unpause20 and real startup GP
were freshly checked. The SDK's four internal callees remain
address references, not reconstructed C or callback/type/ABI
certification.

The first ordinary private and identical public whole40 match
all seven inputs under the existing PSX/G8/default-G0 profile,
without new types, flags, qualifiers, barriers or forcing.
Only the ten reachable wrapper instructions, including
RA24/SP28/JR32/NOP36, count. SDK112, both canonical routines,
boot, data and alignment gain no additional credit; no
existing unpause barriers or private SDK bodies were imported.

The **own reconstructed** master-volume getter20 performs a
**signed** byte load at retail base `0x80121ED8` plus the **full**
unmasked index, returning its sign-extended 32-bit value. Its
minimum-one-byte address view and API are authored; no unsigned
conversion, clamping, channel mask, bounds, array capacity,
allocation, original global/type, units, volume scale, status or
host ABI is inferred.

The original preceding stereo/setter context76 did not match
SF3 and was not credited. Before C, the independent **following**
getter20 plus XA-flush40 context60 was unique in all seven
inputs. Both maps/extents, executable hashes, its real indexed
LUI/ADDU/LB address pair and two genuine JALs were checked without
loosening other instructions. The second JAL freshly binds
canonical UnpauseTerrainStream20 and its full bytes/startup GP;
the first SDK entry is an address reference only, not callee
body/C/type or ABI certification.

The first ordinary CDK build was a 24-byte nonmatch. **One
unchanged-source existing PSX build** matches the whole20 in
all seven inputs, as does its identical public C. No source
variants, new types, flags, qualifiers, barriers or forcing
are used. Only the five reachable getter instructions, including
JR12/NOP16, count. Following40, its SDK entry, canonical
UnpauseTerrainStream20, boot, data and alignment gain no
additional credit; no existing unpause barriers were imported.

The **own reconstructed** game-level XA-queued query24 returns one
exactly when the **full** word at retail `0x801388B0` equals
`0xFFFFFFFD`, otherwise zero. Its anonymous minimum-four-byte word
view and nullary predicate API are authored; this is not a low-byte
test, a boolean-storage claim or a recovered queue state machine,
initial value, input domain, units, SDK global/type, ownership or
host ABI guarantee.

Before C, the complete query24 plus reference reverb-wrapper56
context80 was independently unique in all seven inputs, with both
maps/extents and executable hashes checked. Only the real LUI/LW
data-address pair and the context's genuine JAL vary; arithmetic,
constants and remaining instructions are fixed. That JAL target
is an address reference only, not SDK callee identity/body/C/type
or ABI certification. No private SDK body was read or retried.
The first ordinary private and identical public whole24 match
all seven inputs with existing default CDK/G8/G0, without new
types, flags, qualifiers, barriers or forcing. Only its six
reachable instructions, including JR16 and the real SLTIU1
delay20, count. Following56, its callee, data and alignment add
no C or byte credit.

The **own reconstructed** XAFunctionsNeeded24 stores the full raw
address of actual ProcessXATick200 (`0x800FB5FC` in retail) to the
separate mutable minimum-four-byte word at `0x801221B8`. Its incomplete
extern byte-array code-entry view is **address-only**, following existing
code-entry views; it neither reads/emits code payload nor claims a
function type or callback ABI. The word alias and void store API are
authored, not original SDK names/types, ownership, allocation, units,
return/status semantics or host ABI claims.

Before this separate C attempt, the complete context244 was freshly
unique in all seven inputs. Both constructor LUI/low address pairs,
actual SDK56/canonical getter calls, fixed remaining instructions,
canonical setter20 and its three word bindings, both maps/hashes and
real boot GP were rechecked. The first ordinary private and identical
public whole24 match all seven inputs with default CDK/G8/G0, using
the native LUI pairs rather than forcing GP addressing. No new types,
flags, barriers or other forcing are used. Tick200, the existing
setter20, callees, boot, data and alignment gain no additional credit.

The **own reconstructed** 20-byte XA registration routine stores the
three full raw input words, in order, to retail `0x8012210C`,
`0x801227A8` and `0x801227A4`. It does not narrow or dereference them,
invoke a callback, add guards or define data. The aliases and void
store API are authored views, not recovered callback types, original
SDK symbols, return/status semantics, allocation, ownership, units or ABI.

Before C, the complete XAFunctionsNeeded24/ProcessXATick200/setter20
context244 was independently unique in all seven inputs. Two genuine
constructor LUI/low address pairs, thirteen individual GP fields, three
real calls, the closed jump176 to196, fixed JALR200, real boot GP and
both maps/hashes were checked. The calls freshly bind the actual SDK
PlayingXA56 and canonical XA-position12; its context68 and canonical
tick12 were also rechecked. Actual loads/stores separately co-bind all
three setter words. The captured callback/JALR is reference evidence,
not a recovered callback ABI. First ordinary private and identical public
whole20 match all seven inputs with existing CDK/G8/native-SDA settings,
without new types, flags or forcing. Constructor24, tick200, callees,
boot, data and alignment receive no additional credit.

The **own reconstructed** event-control module contains three complete
leaves totaling 40 bytes. Unlock stores full-word zero to retail
`0x801221C8`; pause/unpause store full-word 1/0 to the separate
`0x801221CC`. Both aliases are authored mutable minimum-four-byte
views, not original SDK symbols/types, allocation, ownership, units or
ABI claims. Void APIs describe the stores, not recovered return values.

Before C, the complete named RemoveAllEventsForSound128/control40
context168 was independently unique in all seven inputs. Six individual
GP fields, its genuine call field, all other fixed words, both original
maps/hashes and actual boot GP were checked. Parent stores and Unlock
co-bind one word; pause/unpause co-bind the other, distinct from the
parent's head load. The call address is reference-only, not independently
certified callee identity or C. The first ordinary private and identical
public complete module match all seven inputs using existing
CDK/G8/native-SDA settings without new types, flags or forcing.
Parent128, callee, boot, data and alignment earn no additional credit.

The **own reconstructed** MIDI pause/unpause pair stores full-word 1
and 0 to the same anonymous mutable word at retail `0x80122190`.
`sf3_midi_pause_word` is an authored minimum-four-byte view, not an
original SDK symbol/type, allocation, ownership, unit or ABI claim.
The authored void APIs describe those stores, not original return values.
Neither routine allocates or emits data.

The generic 28-byte setter pair is repeated elsewhere, so identity was
grounded before C with the full named StopMIDI296/pause16/unpause12
context324 in all seven inputs. Eight individual GP fields, five genuine
call fields, the closed jump88 to156, real boot GP, both maps/hashes
and the canonical 28-byte voice-pointer target of JAL172 were checked.
Parent stores and both leaves co-bind the same word. Other call fields
are reference-only, not independently certified callee C or identities.
The first ordinary private and identical public complete pair match
all seven inputs with existing CDK/G8/native-SDA settings and no new
types, flags or forcing. Only 16+12 bytes are credited; parent296,
callees, boot, data and alignment remain uncredited.

The **own reconstruction** `SysSoundIsXAPlaying`32 returns the unsigned
low eight bits of the full result from the actual `snd_PlayingXA`56.
This is not boolean normalization: 256 becomes 0 and 511 becomes 255
at the wrapper's full-word call boundary, not a claim that the native
callee produces those runtime values. Public SF1
`396f375740b9417a064bd22ea0272f44d1b57e93` supplied a metadata lead only;
its mixed 59-function C body was not read or partially imported.

SF1's 12-byte `PlayingXA` is **not** SF3's 56-byte SDK callee. Before
own C, the complete wrapper32 was uniquely located in all seven inputs
with its genuine call target fixed. The full SDK56/canonical XA getter12
context68, canonical tick12, individual GP word roles, real boot GP and
both original maps and hashes were independently rechecked. The first
ordinary private and identical public whole32 match all seven inputs
with default CDK/G8/G0. The SDK declaration is only an authored nullary
full-word call view, not recovered SDK C or an original type/ABI claim.
SDK56, existing getters, boot, data and alignment earn no additional credit.

The **own reconstruction** 12-byte transfer-complete predicate returns 1
exactly when the **full** existing `sf3_sound_transferring` word is zero,
otherwise 0. It does not return the raw word or narrow it to a flag. The
underlying word is not assumed boolean, and no runtime DMA guarantee,
units, original type, ownership or host ABI is inferred. The actual
JR4/SLTIU1 delay8 is preserved; no data definition or alignment is credited.

Public SF2 `201bdb25ee7559f1340cf900314d98cfbffe2fd3` supplied a metadata
lead, not this C body. Its mixed module already contained two separately
canonical SF3 functions, so that body was excluded before reading or
compiling instead of partially importing it or duplicating their credit.
Before own C, the full loader24/bank300/getter12 context336 and genuine
callback48 were independently unique in all seven inputs. Actual boot
GP, the existing loader's four word bindings, both original maps and
hashes, five real calls, three closed jumps and the callback's paired
address carriers were checked. Context300, callback48, callees, boot and
data remain reference-only. Both first private and identical public whole
C match all seven executables using the existing CDK/G8/native-SDA
profile, without new types, settings or forcing.

The **own reconstruction** 88-byte linear-vector wrapper reads three full
signed words at offsets 0/4/8 from each of four **16-byte-stride** records.
Its minimum observed input is 60 bytes, not an array of 12-byte vectors.
The unused fourth word is not assigned an original padding/type role.
All twelve values are transposed into a fully initialized 48-byte local
array before the original full output pointer is forwarded to the genuine
3-equation solver. Input/output aliasing therefore retains the complete
input snapshot. Indexed source accesses avoid even an unused C pointer
beyond that minimum input after the final iteration.

The provider's six full output words (minimum 24 bytes), reloads at 0/8/16
and full return are preserved without guards, output gating or status
normalization. No original record/fraction type, allocation, units or host
ABI is inferred. Before C, the full 88-byte wrapper, 1772-byte solver and
104-byte scale helper were each independently unique in all five actual
builds and both whole named originals. Only genuine calls and closed
internal jumps vary; all arithmetic LUI constants and branches remain
fixed. The first ordinary indexed C and identical public body both match
all seven inputs with default CDK/G8/G0 and no new types or settings.
The 1772/104-byte callees remain reference-only and earn no additional C,
data or alignment credit.

The **own reconstruction** Arccos80 accepts one full signed word. Its
low-word square is interpreted signed and divided by 4096 **toward zero**;
negative low words receive 4095 before the arithmetic shift. The caller
subtracts that quotient from 4096, passes the full result to genuine
SquareRoot12, then calls genuine ratan2 with the full square-root return
and unchanged original input. The full ratan2 result is returned unchanged.

The existing `SF_LINEAR_PRODUCT` signed-wide/low-word model avoids signed
product overflow without adding guards, clamps, input-domain assumptions,
normalization or units. Initial ordinary C and the identical public body
both match all five actual builds and both whole originals using default
CDK/G8/G0.

Before C, both complete SDK reference spans were independently validated:
SquareRoot12 mapped 160/normal closed 148 plus 12 unreachable bytes, and
ratan2 mapped 384/normal closed 372 plus 12 unreachable bytes. Only decoded
indexed-halfword table address pairs and three closed internal jumps vary.
These SDK/table references add no C, data or alignment credit and do not
establish original table types, sizes, owners or contents.

The **own reconstruction** GetVideoMode is a complete16-byte SDK getter,
not the entire28-byte mapped span. All four instructions are reachable:
load a fullword and return atJR8/delayNOP12. The following three unreachable
NOPs (12 bytes) are excluded in every input. Initial ordinary C and the
identical public body both match all five actual builds and both closed
original entries using default CDK/G8/G0.

Before C, the complete adjacent SetVideoMode20/getter16 context and three
decoded absolute load/store address pairs independently identify the same
four-byte word in every input. The generic getter shape alone is not claimed
unique. `sf_video_mode_word` is an authored extern binding, not a proven
original SDK data name, full storage type or owner. No data definition,
initial/runtime value, video-mode enumeration or normalization is inferred.
The setter20 remains reference-only; neither it nor the12 padding bytes
adds C credit.

The **own reconstruction** SetPosition204 is grounded in the entire unique
body in all five actual builds and both whole named originals before C work.
The first ordinary native reconstruction matches all seven with default
CDK/G8/G0, using the existing frame, node, minimum32-byte matrix and
minimum12-byte vector access views. No peer C or guest algorithm is imported;
a bounded lookup in SF1's pinned `game_batch32.c` found no setter definition
in that file, not proof of absence from the complete peer repository.

The mandatory frame has an optional node word at32. With a node, real
canonical TransformPoint144 receives the input vector, relative pointer,
node word32 and a local12-byte output. LocalY is wrapping-negated, then
**frame.node is reloaded before each ordered destination store** to node20/24/28
and before setting node byte44 to one. Without a node, the third transform
argument is null and the ordered stores instead target frame20/24/28.
Both paths preserve the full transform return word; writes are not status-gated.

Actual output arguments SP16/SP32 and the known producer's12-byte access
establish two branch-scoped12-byte locals, not16-byte stack padding.
The byte44 write establishes only a45-byte minimum accessed node span, not an
original48-byte structure, allocation size or flag meaning. The full144-byte
canonical callee is independently rechecked in every input and counted once;
the separate mapped Parent60 remains reference-only with no C or header API.
SF1's newly published drawing-environment20/CD-init48 routines were excluded
as already canonical before source import or compiler work.

The **own reconstruction** RotateLocalYXZ36 forwards the full frame pointer
in the first two argument slots, followed by the full opaque rotation
pointer, to genuine `EGSFrameRotateYXZ`; its full return word is preserved.
No frame/rotation guard, field access, angle unit or narrower ABI is added.
Existing `SfFrame` is reused without a new vector or matrix layout claim.

Both named original maps and the unique complete224/176-byte root contexts,
shared genuine call edges, contiguous96-byte wrapper reference and closed
internal jump establish identity before compilation. This is not a tiny
wrapper-only or constant-offset match, and no root or SDK C is credited.
The first plain local wrapper stays unchanged. Its complete final standalone
source is freshly compiled against all five actual SF3 36-byte bodies and
both whole named originals using the existing default CDK/G8/G0 profile.

The adjacent parent wrapper remains private and uncredited: natural ordinary
and early-return forms produce56/52/56 bytes under CDK and64 under PSX, not
its genuine60. The retained unverified SF1 parent algorithm was inspected
but is not imported into public C. Neither that routine nor a fragment of
the failed two-function ELF is credited.

The **own reconstruction** FrameUpdateNode32 forwards the full nullable
frame address to the genuine `iEGSFrameUpdateHierarchyAbove` and preserves
its full status word. Before compiling, the uniquely matched complete
316-byte helper, closed internal jumps, recursive call and named SDK
CompMatrixLV context independently establish the uniquely searched complete
32-byte wrapper in all five actual images. This is not a generic short
JAL-wrapper signature or an extrapolated address. Both named originals
and all five actual bodies match the first natural default CDK whole C.

The existing frame pointer view is reused without adding field accesses
or null/node guards in the wrapper. The helper reference confirms one
incoming frame argument, frame/node-parent reads at32 and fullword status
paths including24/43. That larger hierarchy/matrix routine and its SDK
callee remain reference-only; neither gains C credit or an original formal
ABI claim.

The **own reconstruction** HMD sort-offset helper independently matches
all five actual SF3 bodies and the complete 112-byte disc4 original with
natural PSX C. The full display address is compared with the input camera's
word at `+0x9c`, already written by `EGSCameraSetReferenceAnim`. Control-word
bit `0x01000000` selects the signed high-seven-bit result; otherwise the
offset comes from signed camera `+0x1a2` or signed display byte `+0x16`.
Bit `0x40` of the **global** canonical `gCameraArray+6` halfword, not the
input camera's flags, subtracts 20 and narrows to signed 16 bits on either
path. The clear-bit path preserves the full signed offset. The guard-first
return form naturally reproduces all 112 bytes without constraints or
padding. January's named 132-byte original adds a display `+0x0b`/`0x20`
early-zero guard absent in all five SF3 builds; it is explicitly
reference-only, not whole-C equivalent. Only sparse field views and the
existing external camera binding are used; no original object capacity,
callback implementation, or additional neighboring C is claimed.

The **own reconstruction** DirectionZero40 independently matches all five
actual SF3 bodies and both complete named originals with its first natural
PSX form. It clears two full SDA words, then three full absolute words in
observed order. The latter use an incomplete array view with only a 12-byte
observed footprint; the two scalar views observe four bytes each. These
external declarations allocate nothing and infer no original coordinate
type, units, array capacity or complete object.

The actual SDK gap after Color88 contains a 196-byte fade body followed
directly by DirectionZero40, not the originals' two masked variants.
This is a corresponding-gap observation, not whole-image absence.
The fade body remains reference-only: two bounded natural compiler profiles
produce nonmatching 200-byte defined-shift forms, including the count mask.
No unsafe shift, invented return ABI or register constraint is used to
remove that difference. Its private source and the attempted shared RGB
refactor are excluded; the already credited Color88 source is unchanged.
Neither fade, masked helper nor Lzc receives additional C credit.

Two more **own reconstructions** complete the previously corroborated
Angle20/NoIR24 and Reg12/Request124 neighbor groups. The already credited
24/12-byte neighbors are unchanged and counted once. Both new complete
modules independently match all five SF3 builds and both named originals
with their first natural PSX C forms, without assembly or register constraints.

Angle20 stores the low 16 bits of its first two full-word inputs and all
32 bits of the third in an eight-byte external view. That is a minimum view,
not an original storage declaration, signedness, angle-unit or array claim.
Request124 unconditionally reads the root's `+16` guest pointer and caches
the linked word at `+40`. It requires cached bit `0x00400000`, nonzero full
root words `+24/+36`, clear mask `0x08` in root byte `+8`, and clear cached bit
`0x02000000`, in that order, before invoking the real following AnimateHMD
callee with the observed root argument. There is no new root/child null
guard or post-check flags reload. The 40/44-byte views express only observed
accesses; no full object layout, additional callee ABI or AnimateHMD C is claimed.

Four infrared-related routines are **own reconstructions**, not sibling C
imports. Each complete module independently matches all five actual builds.
Off52 tests the full active word before any display access; a nonzero word
reads the `+6` halfword before clearing the active word, masks only bit `0x10`,
then calls the actual packet-area helper. Reg12 preserves all input bits.
Its 13 raw setter lookalikes per image are resolved by the complete mapped
136-byte Reg/RequestAnimateHMD neighbor group, not raw signature uniqueness.
NoIR24 forwards two full words and zeros two more; the complete adjacent
Angle20/NoIR24 group independently corroborates its identity. Neither the
124-byte HMD neighbor nor the angle initializer gets new C credit.

The actual packet-area helper is **108**, not the original 80, bytes. A zero
reservation skips everything. Otherwise it clears that word, wraps the two
observed words and base/current arithmetic, and invokes DrawSync(0).
Only then does it reload the existing full system-state word and Push6 if it
equals four. It reuses the already bound incomplete `sf3_stream_state` view;
there is no new array, duplicate state object, allocation or alias credit.
The three smaller public modules also match both full originals. Two initial
private 80-byte C forms were nonmatching and timeboxed. A later, separate
natural-counter-update calibration from SF2 pin `30bf9d5` independently matches
both complete physical 80-byte originals and SF2 retail80. That pinned SF2
adaptation derives from SF3's public108 with its absent tail removed; it is
reference evidence, not a new SF3 routine or proof that public108 equals80.
The public108 prototype-equivalence flag therefore remains false.

All scalar views are bounded by observed field accesses, not inferred original
layouts or capacities. The separate IR-on callee remains external-only:
actual SF3 spans are 184 bytes in three builds and 268 in August/NTSC, not the
two original 248/304-byte variants. No SDK, generated table or runtime-overlay
mapping is inferred merely from these differences.

The new SysIsPaused48 dependency is **own C**, not another sibling source
transfer. Its first natural PSX form matches all five actual SF3 builds
and both complete named original intervals. It returns zero for full
states 0/5/6/9, one otherwise, preserving unsigned subtraction wrap.
The actual GP-loaded word is independently the **same word** already
used by the streaming selector in every build. The new scalar SDA view
and existing incomplete-array view are linked to that one address;
neither allocates data or adds alias credit. Existing streaming source
is unchanged, and Maybe still performs the observed low-byte mask.

These two authored-name HOG APIs are reconstructed from complete actual
SF3 intervals, **not** imported from a sibling source or assigned an
invented original MAP name. Both available SF2 MAP listings omit them.
Natural PSX C independently matches all five actual SF3 builds, without
assembly, constraints or instruction edits. The 144-byte wrapper follows
DirectoryOnly and precedes the already verified 120-byte Open. It applies
the same name/sentinel/output guards, clears output before FileOpen, and
forwards the provided buffer and **full fifth word** to Common only on
success. That fifth word remains uninterpreted. The retail call at
`0x800275A4` targets `0x800272C8`; it is not another function entry.

The 108-byte close wrapper follows Open and ends at the named count-getter
landmark. Null caller pointer, zero handle, or zero header returns one
without changing output. Success frees the header, **reloads the handle
from the caller word** for the second Free, then clears that word and
returns zero. The known Free12 and older external-only Free72 variants
are reused without extra credit; the older bound is independently checked
through its complete body, existing Common416 consumer and heap-current
SDA store. No new ownership, cleanup or optional-buffer guards are added,
and no change or new credit is made to the adjacent count getter.

The two HOG block helpers are independently authored from both named original
intervals and actual SF3 code/callers; no sibling C was imported. Both complete
bodies compile exactly in all five builds with their own internal jumps.
They retain signed index/count comparisons and statuses 1/14/0. GetBlock
checks the output pointer and adds the header base, relative-data word at
`+16`, and selected offset in the header-relative table at `+8`, wrapping
guest addresses to 32 bits.
GetBlockSize reads current then successor offsets and writes their unsigned
difference, deliberately retaining the original's missing output-null check.
The bounded header prefix extends only through observed byte 19;
the later name lookups identify `+12..15` as the relative names offset.
One bound index-to-entry carrier and two
empty tied constraints retain the size helper's observed allocation without
emitted instructions or a claim about original local declarations.

The independently reconstructed 304-byte `EGSHogGetBlockInfoFromHeader`
is natural PSX C, not a transferred sibling body. Both named originals and
all five actual SF3 bodies have the same complete instructions except the
real comparison call and two closed own jumps. Its count/index comparisons
are **unsigned**, unlike the signed HOG accessors. No null guards are added.
A separate minimum 2,048-byte sector view reaches the word at `+0x7FC`;
the existing 20-byte prefix remains unchanged and the unknown gap allocates
no data. Later verified reader/Common producers identify the conditional
runtime CD-sector/file-size footer at `+0x7F8/+0x7FC`. Missing names return
zero without output writes. Success writes a
relative **byte offset**, not a guest pointer, then a size: last entry uses
`tail_word - current_offset - 2048`, others `next_offset - current_offset`,
with unsigned wrapping. Mutable header/table views preserve actual reloads
after an output store that can alias them; caching the current offset or
declaring these views const fails the complete match. The real main caller
masks the result to a byte and shifts both output words right 11 for CD
transfer; the authored word 0/1 API is not an original return-type claim.
The separate 332-byte named-block draft remains private and uncredited:
its best C has one wrong initial empty-count branch destination. The fixed
return-carrier idiom is discovery guidance, not a near-match exemption.

`iSniperGetHighestSetMode` reads the word at substate offset 8 and returns
the highest enabled mode from 9 down to 1, or zero. Higher bits are ignored.
Three actual callers load the owner address from object offset `0x20` and
pass its `0x218` substate; one clears the returned bit and calls again.
Both original maps name the
complete 64-byte interval, but disc4 has maximum mode 8, not 9. January and
all five SF3 builds share the mode-9 body. The independently reconstructed
natural C matches all 64 bytes without assembly, constraints, or globals.

`SYSGameInit` is a full 24-byte SF3 entry, rather than the named SF2
prototype's 16 bytes. The startup call at `0x8002B078` targets its first
halfword clear. The two adjacent GP-relative halfwords correspond to the
prototype's `gMoveRequestCount` and `gPrevMoveRequestCount`; SF3 then clears
an additional absolute word at `0x80121F84`. The C's two-halfword array and
anonymous word-storage labels are bounded authored views, not original
declarations. Pinned PSX compilation, real GP bindings and empty memory
barriers reproduce the store order and return delay slot.
`GameSysTableHook`, called at `0x8002B0DC`, stores the address of the
map-named `gameSysTable` into an observed anonymous slot. The table remains
external data, not a reconstructed asset or type. Both functions compile
exactly in all five builds with independently decoded addresses; their
regional bytes are not identical.

The retreat predicates are distinct 88-byte entries after the strafe
predicate, with separate actual callers and named prototype intervals.
Both observed SF3 conditions require one of two eligible object words and
an unsigned input mode at `0x1ec` of at least 2, despite their different
names. The owner input pointer is at `0xf4`. The C keeps both original
entry bodies rather than replacing either with a call or alias.
Only bounded word views of the eligible-object storage are claimed; the
January map names `gPlayerInfo` at the first word, but the complete type and
second slot's original symbol remain unknown. Each body has its own J26
jump at `0x44` to its return at `0x50`. Both independently compile exactly
in every SF3 build with actual data and code bindings. Empty result
constraints retain the common return path without emitting instructions.

The allocator routines are independently reconstructed from named
prototype intervals and actual SF3 instructions, not imported C.
`EGSMemInit` preserves the observed top/base span arithmetic and four
state-word stores in all five builds with each actual heap-boundary label
and GP binding. Its register carriers and empty barriers retain the
44-byte instruction schedule; the heap label is address-only.
The release overlay-end setter, allocator, and free routines independently
compile exactly in retail, October, and PAL-S. August and NTSC instead have
72/236/72-byte assertion-bearing entries, so their addresses are null for
these 12/108/12-byte C bodies, not claimed absent from the executables.
SF3's allocator additionally supports negative requests without clearing;
the older 144-byte SF2 prototype allocator does not have that path.
Unsigned magnitude formation preserves `INT_MIN` wraparound. Zero returns
without changing the cursor. Nonzero allocations align the cursor down
to four bytes, and positive requests clear only the requested byte count,
not the alignment-expanded span. The BIOS `memset` veneer is externally
bound, not reconstructed or counted; its mapped 16-byte interval includes
four padding bytes beyond the 12-byte veneer.
Free restores the observed cursor. Its release body also occurs at the
following genuine `EGSMemSetHeap` entry.
Named ordering after the complete allocator and separate actual callers
ground Free's identity without claiming raw uniqueness. SetHeap is now
independently promoted at its own entry via the pinned SF2 accessor source,
not counted a second time at Free's address.

The sound excite pair is independently reconstructed from the complete
named SF2 intervals, not imported SF1 C. SF1 commit
`cf2d4cd74e73fb93215aede6f016810e81651a4f` prompted the investigation,
but its 36-byte low-byte-argument/returned-value setter does not match SF3.
The map-named `snd_SetGlobalExcite` instead clamps a signed full-word
argument to 0..127 and stores the word without a returned-value contract.
The named `snd_GetGlobalExcite` reads a full word, not SF1's unsigned byte.
Both original maps and each actual SF3 build independently pair the same
GP-addressed storage through the complete 40+12-byte interval. Actual
callers confirm the store-only setter and signed word comparisons after
the getter. Pure C with genuine G8 assembly reproduces both bodies in all
five builds; no assembly constraints or original global declaration are
inferred. The anonymous scalar word is an authored minimum view.
Neither SF1's setter nor a standalone same-shaped byte getter is credited.

The flashlight frame helper normalizes its byte flag and writes observed
words at offsets 4 and 8. The camera getter reads offset `0xdc`, while the
cut request sets byte `0x129a`. XA registration stores the address at
offset `0x84`, returning zero for a non-null block and `-7` otherwise.
Its empty compiler barrier preserves the store and return-value scheduling;
SF2 independently verified this scheduling adjustment against both retail discs.
MIDI mute and unmute update the halfword mask at offset `0x40`.
Host builds explicitly mask shift counts to five bits; the PS1 build uses
the R3000 variable-shift behavior directly. These offsets describe observed
accesses, not a reconstruction of the complete original structures.

The collision setters use genuine small-data globals, not a fabricated GP
or fixed instruction encodings. Although the retail PS-X header supplies zero
for GP, startup at `0x800FB368` sets it to `0x80121938` with the two
instructions at `0x800FB3E4`. The SF2 prototype startup independently sets GP
to `0x80117F74`; its map places `gCollideXZ`, `gCollideY`, and
`gFineCollideXZ` at GP offsets `0x80`, `0x84`, and `0x88`.
Those same observed offsets resolve to SF3 retail addresses `0x801219B8`,
`0x801219BC`, and `0x801219C0`. The extern declarations express the accessed
word/halfword widths, not complete original data definitions.
Both setters have direct retail callers at `0x80042980`/`0x800429C8` and
`0x80042998`/`0x800429D8`, respectively.

The existing extern-aware assembler mode (`-G8 --dont-force-G0`) emits
`R_MIPS_GPREL16` relocations. The per-group linker symbols bind `_gp` and
the three globals to the independently established addresses. Each regional
startup initializer was inspected and fingerprinted in the manifest, and
both functions were independently compiled with that build's real GP:

| Build | Runtime GP | GP initialization address |
| --- | --- | --- |
| USA retail | `0x80121938` | `0x800FB3E4` |
| August prototype | `0x80123A80` | `0x800FD240` |
| October prototype | `0x80121A58` | `0x800FB608` |
| NTSC demo | `0x801223F0` | `0x800FBE28` |
| PAL-S demo | `0x801202A0` | `0x800FA224` |

External bindings remain word-aligned by default, including function entries,
and address-only incomplete arrays. Reserved `_gp` remains word-aligned even
if supplied a byte declaration. The shared matcher also accepts an
unaligned data address when the unchanged compiler output declares that
external object with `.extern name, 1`. Direct byte accesses and address loads
are permitted; direct halfword/word accesses still require their effective
symbol-plus-constant address to be aligned to two/four bytes. Direct code
targets and unsupported unaligned operand forms fail closed. Object size
alone does not establish the alignment of larger arrays or incomplete types,
so those keep the legacy check. Names, PS1 address bounds, grouped settings,
allocated-data rejection, function extents and exact fingerprints are still
checked. This is a linker-validation capability, not reconstructed C credit
or a claim about original data types, allocation sizes or runtime behavior.

The collision-center C marks one read of the output Y word volatile to retain
the reload present in retail MIPS. This models an observed access; it does not
establish that the original field or pointer was declared volatile.

`config/shared_functions.json` records the full SF3 retail fingerprints and
corresponding addresses in the August prototype, October review prototype,
and both demos. Of the recovered routines, 122 have identical code bytes in
those five SF3 executables. `iTextGetWindowOffsets` has no full exact PAL-S demo hit.
`EGSDisplayDeleteMovie` has an exact NTSC demo hit but no full exact hit in the
August prototype, October prototype, or PAL-S demo. `SaveVerifyData` has
full matching bodies in retail and both prototypes, but none found in
either demo. These absent matches are recorded as null addresses rather
than inferred matches.
`EGSDisplayBuildPoly4FTrans`, `GameSysIsTime`, `SYSGameInit`, and
`GameSysTableHook` are separately verified with their documented code,
absolute-data, and GP-relative relocations. Code and data addresses differ
by build and should never be mixed. The two retreat predicates are likewise
verified with their per-build data and internal J26 relocations.
`EGSMemAvail` and `UnpauseTerrainStream` also use independently verified
per-build GP/absolute data relocations rather than raw-identical bodies.
The allocator initializer is likewise independently verified in all five
builds. The other three allocator C bodies match only retail, October,
and PAL-S with their observed GP, internal jump, and external-call bindings.
FastWalkBack also needs its actual actor-word and FullRetreat call bindings.
The sound excite pair likewise has independently verified GP-word bindings,
not raw-identical bytes across all five builds.
The two heap accessors also require their actual per-build GP/cursor bindings.
The list initializer has actual per-build pool/count/cache and jump bindings,
while retaining the independently verified SF3 node count and marker.
The insertion helpers likewise need actual cache/count and internal jumps.
Remove additionally binds the actual Find entry and is C-matched in only
three builds; Flush is C-exact in all five with each actual Remove callee.
BitCopy has internal jump relocations; both music wrappers bind each build's
already verified actual word-getter/store-only sound entries.
Fog close binds separate actual pointer/header words and the separately
C-verified Close callee; buffer-size uses its relocated internal jump.
FindFreeFile binds its actual pool/init byte and internal jump. Close binds
each build's streaming byte, stream word, and independently identified pause
entry, without claiming a full reconstruction of that external callee.
The retry helper binds actual SDK/callback entries. Rewind reuses the actual
stream flag/pause entry and separately matched retry helper, while the callback
wrapper binds each build's observed callback word.
Open and Read likewise use each build's independently grounded stream/data
and complete callee bindings. Their actual internal jumps are checked
relative to their own entries, not masked into unrestricted addresses.
The three movement routines copy four-word blocks and update observed fields
through byte offset `0x7c`. These accesses bound the current structure view;
they do not establish the original type or every field meaning.
`movementGobjIsStopMoving` checks two observed flag words and whether three
movement axis values lie within the inclusive `-0x1800` to `0x1800` range.
Its register binding reproduces the retail compiler allocation; it does not
establish an original local declaration.
The SF2-sourced `movementGobjIsStopMovingAndRotating` extends that test to
translation, rotation, and pivot axes. Its complete 288-byte retail body occurs
once in each of the five supplied SF3 main executables and once in SF2 January.
The SF2 disc4 map names the routine at `0x800639E0`, but its body differs and
is not credited as an exact match. The copied SF2 C, with only the include path
changed, compiles to the full SF3 retail interval at `0x80068754`; the SF3
tracker previously held this interval as unrecovered. The observed field
offsets and register choice do not establish original structure declarations.
The joystick animation check reads an observed type byte and bit 3 of its
animation record. Its register bindings and empty compiler barrier reproduce
the retail instruction selection; they do not establish original declarations.
The two fuzzy distance functions have identical 140-byte bodies in each build.
Their separate names are inferred from the order of neighboring named
functions in the SF2 prototype map, not distinguishable from their bytes alone.
`EGSGeometry_GetFuzzyDistancePoint2Point` uses the same fuzzy distance
calculation and writes the result through its third argument. Its distinct
148-byte body matches in every supplied SF3 build.
The SF2 map assigns 64 bytes to `GetTPage`; its final four bytes are an
alignment `nop` after the return delay slot. The 60-byte C function matches
the executable body, and the padding is excluded from the matched count.
The SF2 map also assigns 64 bytes to `AddPrim`. Its last four bytes are
an alignment `nop`; the 60-byte C body matches exactly and excludes that padding.
`a_prim` uses the same tag-linking algorithm, with the final store placed
before the return. Both are graphics helper routines; their register bindings
and empty compiler barrier express observed instruction selection.
`TextSpriteInitialize` reserves eight stack bytes in retail. Its volatile
local reproduces that frame size; the original local declaration is unknown.
`iTranslateString` also reserves eight stack bytes and uses explicit register
bindings to match retail allocation; these do not establish original locals.
SF2 commit `c2b6309cdc2f80070f41f1fb126320b9f5e11480` independently
rebuilt `EGSDisplayHAGetHipMotionArray`,
`iFaceCollisionClearOutTempProximityBits`, `snd_ToneOwnerProc`, and
`TextSpriteInitialize` as exact SF2 retail matches from the SF3 C.
SF2 commit `aed4e4d8bac3210906c6f870611f3a45929157f0` also rebuilt
`ShadowCalculateProjectionMatrixTranslation` exactly in SF2 retail.

The tracked C compiles with pinned `gcc-2.7.2-cdk` or `gcc-2.7.2-psx`,
maspsx, and GNU MIPS binutils to all 329 exact SF3 retail function bodies.
Compiler selections and assembler flags are recorded per function;
`SpriteSetMultiXY` also uses `--expand-div`. Reproduce locally with
the supplied retail executable:

```sh
python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
```

CI runs `python tools/match_shared.py --verify` without game inputs. It
rebuilds each function and compares its linked byte hash with the committed
retail fingerprint. Local target verification separately checks the complete
retail executable hash and each function's original bytes. Build objects,
compiler downloads, and game inputs stay ignored under `local/` and
`analysis/`.

For bounded peer-family triage, `tools/triage_candidates.py` accepts a
source `--map` and `--source-exe`, repeatable `--target PROFILE=EXE`,
optional mapped `--names`, and an ignored JSON `--out`. Supported profiles
are `retail`, `august`, `october`, `demo_ntsc`, and `demo_pal_s`.
It normalizes each target once per invocation, excludes overlapping
manifest-credited intervals, and ranks uncovered landmarks by regional
coverage then bytes. Every run reads fresh inputs and records map,
manifest, payload hashes, load addresses, and policy identity; no persisted
cache can certify a match. J/JAL, LUI, and GP-immediate masks are discovery
heuristics and can hide differing constants or bindings. Own J26 relative
targets remain checked. A landmark is never C credit: independently prove
boundaries, every field/callee/global/ABI, and complete matching C against
actual inputs. Explore only affected source groups, then retain all full
regression, accounting, provenance, and actual/regional publication gates.

The linker map supplies function names and addresses. It does not supply
local variable names, complete types, or original source bodies. The current
structure views are bounded by observed field accesses, and the
[source layout](SOURCE_LAYOUT.md) indicates current organization rather than proven original
module ownership. Of the 30,908 exact bytes, 30,856 lie in the main code scope
tracked by ByteMatch; 52 are in an overlay. The provisional function inventory
is described in [the ByteMatch notes](BYTEMATCH.md).

`EGSMiscMemset` differs from SF1 retail: SF3 and SF2 repeat the supplied
byte value across complete words, while SF1 retail writes `0xFFFFFFFF`.
The SF2 matching C reproduces all 68 SF3 retail bytes and is included above.

The adapted packet builders retain SF2's volatile accesses and register
bindings to reproduce the observed instruction order. These are matching
constraints, not evidence that the original source used those declarations.

`iTextGetWindowOffsets` sums byte-sized glyph widths from the observed linked
list, applies the window's scale and alignment flags, and writes two halfword
offsets. Its register bindings and empty barriers retain retail's explicit
byte sign extension and delayed read of the multiplication result from LO.
The null check around one flag read is retained from the executable; earlier
accesses still require a non-null window.

The NPC path helpers build an X/Z delta with a zero Y component and call the
map-named `GTEMath_VectorNormal` at `0x80010B14`. Per-function `linker_symbols`
resolve the genuine direct `JAL`; the callee is not reconstructed or counted
as matched C. Its prototype body is not byte-identical to SF3 at that address.
`MovementGobjRegisterCharacterFacing` uses the same direct external callee
after copying a four-word direction block and clearing a nonzero Y component.
It preserves the observed null checks on the object, movement, and facing
record. `iObjectRestorePosition` copies three signed halfword coordinates
into full-width outputs and tests Y against the `-32768` sentinel.
Its `gcc-2.7.2-psx` selection and empty operand barriers reproduce the
signed stack loads; the volatile accesses model the observed reloads, not
proof of original volatile declarations. No instruction-emitting assembly
is used.
The linker-symbol mechanism is adapted from SF2's matching tools and rejects
invalid symbol names, redefinitions of any grouped function, unaligned or
out-of-RAM addresses, and inconsistent symbol maps in one source file.
`iMovementGobjUpdateMovement` conditionally accumulates observed translation
and rotation fields through offset `0xe8`; their original complete type is
not established.
