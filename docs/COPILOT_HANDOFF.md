# Syphon Filter 3 — GitHub Copilot handoff

## US contextual stubs and opaque link after 77bb062b

[24 unowned intervals](DATA.md#us-initialized-section-alignment) remove
136 bytes from the US data denominator, with no new matches. The 144-byte
camera-to-animation gap is [linked but not recovered](DATA.md#opaque-us-read-only-span).

For the nine withdrawals in `fd1f9e08`, rebuild the sources and manifest
rows from `02bcbd4ced2aeb7f1e39e3b3f377c68ccb23f4a2` in an isolated
directory with `match_shared.compile_worker`. Include the preceding
80-byte `ssNearestChainObjectWithin` from the same revision for the last
row. Its source uses `--dont-force-G0`. Compare each linked symbol (not
the assembler fill) directly with the eight bytes at the indicated US
address. All nine are exact. Compiler columns refer to GCC 2.7.2 variants.

| Address | Entry | Compiler | Body / copies in EXE | Native reference | Context SHA-256 prefix |
| --- | --- | --- | --- | --- | --- |
| `8002D5C8` | GameSysFrameInit | CDK | empty / 2,158 | `gameSysTable+28` at `8010F37C` | `6a35bcd12afa7581` |
| `800336F8` | iGameCameraModeInit | PSX | return 1 / 13 | `mGameCameraModeDefinition` at `80110884` | `fa3f03ad76af7dc7` |
| `80042088` | PlayerFailMission | PSX | empty / 2,158 | LevelMissionFailed `8002E6C8` | `75e0397ac6fe03a2` |
| `80089C4C` | NPCDamagedByPC | CDK | empty / 2,158 | WeaponTaser `8006709C`, DamageGobjCAS2 `8008BBD4` | `8e88ab1901efb0cb` |
| `80089E74` | NPCFlashlightToggle | CDK | empty / 2,158 | ssNpcFlashlight `800B5810` | `b27628e6eabb6044` |
| `800B2F4C` | ssXAIsDone | CDK | return 0 / 42 | `ssCondArray+8` at `80117DD8` | `4e283f8dbe91d0ee` |
| `800B3B4C` | ssNpcRadarBlink | CDK | empty / 2,158 | `ssCmdArray+1B8` at `80118108` | `456aadd74238ad78` |
| `800B5634` | ssDo | CDK | empty / 2,158 | `ssCmdArray+140` at `80118090` | `81a5407d06990f69` |
| `800B5AF0` | BuildOpcodeDictionaries (historical `ssNearestChainNop`) | PSX | empty / 2,158 | INIT ScriptInit `+CA6C`, JAL at `8016B3E4` | `ce22aa649dc3b1d7` |

Addresses and offsets are hex. For each entry, the 40-byte window from
16 bytes before the entry through 16 bytes after its body occurs once in
the authenticated MAIN image. No direct MAIN jump or branch into a second
word was found in `.text` outside the animation HOG; no initialized table
pointer targets a second word. The contexts and incoming references locate
the entries but do not establish standalone identity. The owner-approved
[closed exception](BYTEMATCH.md#us-contextual-stubs) restores only these
72 bytes. `tools/contextual_stubs.py` verifies the current sources, including
the corrected INIT target name. Neither context nor assembler tails add credit.

`iMovementUpdateLoop3_2` tests movement `+0x15C` at `8006B520` and calls
`PhysicsGobjUpdate` at `8006B5C8` on the nonzero path. The ordinary zero
path can apply gravity inline. A bounded adjusted-base scan of US MAIN and
37 overlay/module files found the constructor zero store at `80068EB0`
and both reads (`8006B520`, `8003A660`), not a positive setter. Gameplay
samples in all 19 campaign segments never reached the call or accessed
the opaque range after loading. This is not exhaustive execution evidence;
neither routine has a demonstrated dependency on the span.

## US 989SND mixer after 640cacb0

`snd_MakeVolumes` occupies `[0x800FE9C4, 0x800FECF8)`. Ten direct calls
enter the unique body and none enters its interior. The eight relocations
are four local jumps, one GP-relative mode load (`snd_SetPlaybackMode`
uses the same flag) and one shared high plus two low parts for `gPanTable`.
The isolated assembler's 12 trailing bytes are not part of the match.

The MIT SF2 implementation was adapted to forced C. GCC 2.8.1 can use
the native sign register without disrupting earlier volume scaling when
each branch keeps its divisor live through the quotient handoff. No
instruction-emitting assembly remains. Only the nine nonunique eight-byte
MAIN stubs remain uncredited in US code. The INIT `ScriptInit` call at
file offset `0xCA6C` identifies `0x800B5AF0` as `BuildOpcodeDictionaries`,
not the tentative `ssNearestChainNop`; it does not make the body unique.

## US limb dispatcher after 5fcb6cea

`iBonesModRotateLegsAndArms` completes the 5,200-byte rotation group.
The only external direct call to its unique 2,112-byte body is at
`0x800C29A8` in `iGameSysGobjForceFemaleSkeletonHackStep2`. All 23
relocations agree, including the two calls to each limb routine, three
local jumps and references to the three initialized rotation tables.
The SF3 player equipment index is at `+0xE4` rather than SF2's `+0xCC`.

The MIT SF2 dispatcher was adapted to forced C without emitting assembly.
The empty HI:LO constraints follow `iDrawSniperCursor`; the signed
reciprocal calculation agrees with division by 360 for all 54 table
elements after scaling. No additional data or alignment bytes are counted.

## US leg and arm rotation after 78eea802

`iBonesModRotateLeg` (`0x800C356C`, 1,760 bytes) and `iBonesModRotateArm`
(`0x800C3C4C`, 1,328 bytes) occupy the contiguous interval between
`iBonesModGetSkeletonState` and the dispatcher at
`0x800C417C`. Its two leg calls (`0x800C47E0`, `0x800C4804`) and two arm
calls (`0x800C4968`, `0x800C4984`) are the only external direct entries
in MAIN code, excluding the documented animation HOG. Both bodies are
unique. All 20 leg and 11 arm relocations agree with the native placements.

The MIT SF2 team implementations and Claude's retained leg draft supplied
the starting points. Both SF3 implementations use forced C with no emitting
assembly. As in `movement_gobj_update_position.c`, an address-taken label
keeps GCC from reusing the matrix pointer across `EGSQuatToMatrixRot`.
The leg uses its actual scratch matrix, not a numeric stack address.

## US NPC line of sight after a6b99149

`sf_func_8002B138` calls `NPCLosCheck` at `0x8002B4A4`. The complete
8,508-byte body lies between `GetSortOrder` and `NPCInitSlot`. All 245
relocations agree, including the call to `LOSCopySortedHits` after the
last directional query. Four bytes of isolated assembler fill are unowned.

The SF3 player stride is `0x594`. Other changes from the SF2 team source
include the level 20 exception, direction copy at target +252, signed
health checks and mode 12 hit priority. The fallback reads the type at
the last hit address plus eight even when the address is zero; this is
PS1 behavior, not a host-safe API. The original scratchpad call to
`NPCLosUpdateOtherStuff` at `[0x80088E74, 0x80088E98)` is forced C under
the existing scratch-call rule.

## US data boundaries after ceaf7fed

[Native references](DATA.md#us-music-table-and-cd-error-buffer) correct
the prototype-derived boundaries through `cdError`. Only four additional
bytes are covered: the end of the 40-byte buffer before `ssCondArray`.
The remaining 25 zero runs (280 bytes) stay uncredited.

## US glass shatter after 3e65f27b

`ParticleGlassPaneWall` calls `ParticleGlassPaneWallShatter` at `0x80075988`.
The unique 1,620-byte body starts at `0x80075228` after `particleMakeMask`
and ends at `0x8007587C`, with no outside call into its interior. The
isolated assembler's 12 fill bytes overlap the next retail function and
are explicitly unowned.
All 54 relocations agree, including the texture bounds at `0x80122502` through
`0x80122508` also used by the caller. This supersedes the old 156-word hold.

The SF2 team source needed the SF3 particle link at +28, the actor matrix
path through +248, level 40 texture selection and the level 28 texture,
size, lifetime, extent and angle overrides. The three mask calls, color
selection and return are C, not the SF2 instruction-emitting sequences.
The remaining non-emitting constraints are disclosed as forced C.

## US sorters after ebdbd391

`iEGSDisplaySort` calls `SortEMDs` at `0x800134CC` and `SortGs` at
`0x800134F8`. Each has a unique complete US body and no direct interior
call. The SF2 team sources at `1a7b9297` needed more than new bindings:

* `SortEMDs` (2,352 bytes, 137 relocations) uses a single tilt ladder,
  loads the low-tilt limit from `D_80121A9C` and tests camera bit `0x20`
  after `0x10`. `InitPointSources` establishes `gPointSourceArray` at
  `0x80123338`, stride 44; the two frame and position pairs are at +4/+16.
* `SortGs` (4,728 bytes, 99 relocations) uses player offsets `0x3B0` and
  `0x21C` and lacks the SF2 type-50 special case. The unsigned lighting
  shift and s6 binding avoid an extra copy. Its four `gte_ldbkdir` uses
  are the existing hardware macro (12 control-register transfers).
  The following eight bytes belong to `EGSDisplayRegisterLevel`.

Both are forced C. The new MAIN forced subtotal is 52 routines, 137,896 bytes.

## US SDK data after 6e888a7e

[Five original SDK exports](DATA.md#us-psyq-scalar-exports) add 18 data
bytes without changing code. All 284 remaining MAIN data bytes are zero;
do not presume the 144-byte interval at `0x8010C260` is alignment.

## US ParticleWind after 351838a3

`ParticleWind` at `0x80072680` adds 660 forced C bytes. Unlike the withdrawn
version, the compiler generates all loads, stores and products. The final X
product is an input to an empty LO constraint before the phase stores. All
53 compiler asm blocks are empty. The isolated link's 12 extra bytes are
not credited: `ParticleExplosion` begins immediately at `0x80072914`.
MAIN forced C: 50 routines, 130,816 bytes.

## US inherited SCEN after 21556bff

All 303,604 supported overlay code bytes match on disc. [SCEN](formats/BNR.md#sf3-senate2-inherited-sf2-code)
accounts for 3,032 inherited bytes, **not** an SF3 native link. The kind-113
MAIN evidence below still applies. MAIN was unchanged in this round.

## US SDK alignment after 763a650c

[Nine verified SDK gaps](SDK.md#us-main-sdk-alignment) total 80 bytes,
without any increase to matched bytes. Only the 820-byte 989snd
`snd_MakeVolumes` remains unmatched in the SDK category. The nine
nonunique MAIN stubs de-credited in `fd1f9e08` are not padding.

## US ParticleTracer after 70447817

`ParticleTracer` at `0x800713D0` adds 2,196 forced C bytes. The SF2 Matcher F
source needs two different player field offsets and SF3-specific ID checks.
The four separate comparisons account for the additional word. Both typed
aliases and the empty scheduling barrier are disclosed; the following 12
assembler fill bytes are not credited. MAIN forced C: 49 routines, 130,156 bytes.

## US LIBCD BIOS after 4659f49d

The [private LIBCD entry](SDK.md#libcd-bios-private-entry) adds 1,380 SDK
bytes. Local report generation now requires the pinned `LIBCD.LIB` beside
the three 4.5 signature archives. Do not substitute the whole 4.5 member.

## US standalone alignment after 2588dca1

All six standalone code scopes are complete. [Six alignment gaps](OVERLAYS.md#unowned-us-alignment)
remove 40 bytes from the denominator without new matches. US overlay code
is 300,572 / 303,604. Only `OBJ_SCEN.BNR` remains unmatched (3,032 bytes).

## US particle return and SDK metadata after 2588dca1

`ParticleUpdateGlass` adds 16 hand-written return bytes. The 192-byte
allocation contains 96 bytes of runtime storage that earn no credit.
Three eight-byte PsyQ 4.5 signatures move from code scope to initialized
data. See [SDK verification](SDK.md#psyq-45-signatures) for the additional
private input and the uncredited LIBCD BIOS prefix. The 4.5 member diverges
at `CD_initintr`; private entry and binding proofs are still required.

## US 989snd global-pointer switches after b1541071

`StoreMyGP`, `MyGP` and `TheirGP` add 56 hand-written assembly bytes
between `EnableEvent` and `OpenEvent`. SF3 `snd_StartSoundSystem` saves
the driver base; `snd_SoundTickHandler` brackets its callback with the
other two routines. Existing data owners `D_80120D10` and `D_80120D14`
remain unchanged. No C or PsyQ archive match is claimed for these routines.
US MAIN is 818,880 / 846,536 (96.73%); overall 1,119,452 / 1,150,180 (97.33%).

## US edge validation after a0e7d96f

`iEdgeValidate` adds 3,956 forced MAIN C bytes at `0x800BD764`. The call
at `0x800BF78C` is in `iFriendlyGobjHandleEdges`. All 137 text relocations
are included in the comparison; the next routine starts at `0x800BE6D8`,
so the 12 assembler fill bytes are not credited.

* `EdgeGobjInit` copies 1,341 words from `mEdgeDetectionInfo` (`0x80118350`).
  The next three 16-byte vectors at `0x80119844`, `0x80119854`, `0x80119864`
  give +20 Z, +20 Y and -20 Z before `mEdgeConstrainInfo` at `0x80119874`.
* The 336-byte work area, 32-byte matrix and 84-byte face start at
  `0x80140FE8`, `0x80141138`, `0x80141158`. Respectively 26, 13 and 5
  high/low relocation pairs agree. They fit between `negatedList` at
  `0x801409A8` and INIT `EGSLensFlareInitSystem` results at `0x801411B0`,
  with four bytes after the face. No BSS credit.
* The 32 read-only bytes match existing `D_8010E20C` and `D_8010E21C`
  before `jtbl_8010E22C`. Both retain their existing data ownership.

US MAIN is 818,824 / 846,536 (96.73%); overall 1,119,396 / 1,150,180 (97.32%).

## US aim animation after 1b3d12b6

`iAnimateGobjAim` adds 11,516 forced MAIN C bytes at `0x8009F988`.
Only the compatibility include changed from SF2 round 187. `AnimateProcess`
calls this routine and `iAnimateGobjSimple` identifies its zero vector.
The four assembler fill bytes overlap `sf_func_800A2684` and are excluded.
US MAIN is 814,868 / 846,536 (96.26%); overall 1,115,440 / 1,150,180 (96.98%).

## US particle callback after fd7561c8

`ParticleUpdateExplosion` adds 1,984 forced MAIN C bytes at `0x800768C8`.
`ssUpdateAndDisplay` dispatches it through `updateFunc[0]`. The SF3 next
pointer is at +28, not +12. The existing GP store hazard recipe covers the
`fireLightScale` store. This does not credit `ParticleWind`.
US MAIN is 803,352 / 846,536 (94.90%); overall 1,103,924 / 1,150,180 (95.98%).

## US collision push after aa4950ec

`iCollisionPhysicsGobjGetPush` adds 2,164 forced MAIN C bytes between
`iCollisionGobjGetRelativeVelocityAndRelativeForce` and
`iCollisionPhysicsVectorProjectOnFaces`. The caller at `0x80099500`
still matches. The camera pointer is at +248 rather than SF2's +224.
The 12-byte linker overrun is uncredited. US MAIN is 801,368 / 846,536
(94.66%); overall 1,101,940 / 1,150,180 (95.81%).

## US NPCKill after b92f1f7e

`NPCKill` adds 2,112 forced MAIN C bytes at `0x80083C78`, called by
`DamageGobjCAS2` at `0x8008C0D4`. Both `DamageGOBJ` sites use the signed
short prototype. The level 18 movement exception uses whole vector copies
including padding, not a read of an uninitialized scalar. No linker overrun.
US MAIN is 799,204 / 846,536 (94.41%); overall 1,099,776 / 1,150,180 (95.62%).

## US NPCIQ after 245ebbb7

`NPCIQ` adds 1,980 forced MAIN C bytes at `0x800809B8`. The caller is
`NPCLosUpdateOtherStuff` at `0x80086020`. The SF2 draft lacked SF3's level 6
surrender check; action 86 and the live AI flag agree with `NPCSurrender`.
All snapshot and tagged-bit operations are C. The four-byte linker overrun
belongs to `NPCFaceDirection`. US totals: 797,092 / 846,536 MAIN (94.16%)
and 1,097,664 / 1,150,180 overall (95.43%). Overlay and PAL totals unchanged.

## US collision update and scenery routing after 9eeaeaea

`CollisionGobjBasicUpdate_LOS` adds 3,700 forced MAIN C bytes at `0x800964F8`.
Claude's `lo10` draft differed at +0x7E0 and +0x7E8. Reusing the object
register for the push component after loading the base component matches
the X sum. The 12-byte linker overrun belongs to the following routine.
US totals: 795,112 / 846,536 MAIN and 1,095,684 / 1,150,180 overall (95.26%).

SENATE2's DLF has three objects using three kind-113 models. `AllocateGOBJ`
copies that model field to object-info byte +0x2A. `InitFunction_036F8`
posts message 2 at priority 5; `SysPostMessage` selects dispatch slot 113,
which points directly to MAIN `RELOC_OBJ_SCEN` (`0x800C583C`), not a loader
stub. `RegisterScenery` queues `SysSceneryUpdate`, which posts message 9
through the same table. The separate 5,160-byte HOG entry at DLF +0x203CC
is present, but nine of its 14 distinct direct call targets fall inside
other matched MAIN routines rather than at their entries.

The linked `.text` excesses after `SysInitMenuSoundBank`, `MenuExecute`,
`MovieClose`, `_card_create2`, the original LIBCARD PATCH member and
`TitleSaveScreen` are 8, 0, 4, 12, 0 and 4 bytes respectively. None extends
a function symbol into the six zero runs. Keep the overlay denominator intact.

## US overlay integration after Claude round 45 (2026-12-13)

The US report now covers 300,572 / 303,644 overlay bytes (98.99%) and
1,091,984 / 1,150,180 overall (94.94%). MAIN and PAL credit did not change.
INIT `LevelCreateGOBJ` at `+0x31F8` adds 1,280 forced C bytes under the
December 13 rule. Its five constructs are disclosed in `overlay_ovlb.json`;
the pre-existing INIT reference has the same address, size and fingerprint.
MOVIE adds 4,772 register-pinned SDK C bytes and 68 SDK assembly bytes
([entry and switch evidence](SDK.md#movie-newer-revision-libmcrd--libcard-routines-sdk-c-match-ovl-r22)).
The SDK subcategory grows by 4,840 total and matched bytes, not additional
physical code. Earlier INIT, MOVIE, FNPC and INTR holds below are historical.

The remaining 3,072 bytes are `OBJ_SCEN` (3,032) and the six zero runs
listed below (40). The SF2 remnant proposal skips native dispatch checks:
identical payloads and foreign addresses do not prove SF3 ownership.
Do not use the draft exception or count linker fill as code.

## US overlay holds after 52d2537a (no new credit)

**MOVIE Accept:** SF2's `--gas-reorder` is a custom textual MOVE expansion followed by
GNU scheduling. SF3's adapter and four published MOVIE SDK C recipes have no such mode.
Even with the seven isolated MOVE differences removed, the five words at `+0x1B8..+0x1CC`
still differ. No compiler or assembler recipe changed. The PAL placements documented in
`REGIONAL_VERSIONS.md` do not change US credit.

**INIT player setup has a caller.** MAIN's switch uses the table at
`0x8010CB90` and jumps at `0x8003B518`. Its first destination, `0x8003B520`, passes
`s2` and `sp+32` to `0x8016A05C` (INIT `+0xB6E4`) via the JAL at
`0x8003B524`. The two calls at INIT `+0xB810` and `+0xB888` reach
`0x8001B94C..0x8001B994`, the last 72 bytes already covered by
`EGSDisplaySortHMD`. The preceding jump and delay slot end at the entry;
the leaf ends with its own return and delay slot. Treat this as an interior
binding, not new MAIN credit. The missing `ib6e4/e3` draft is described below.

**INIT `+0x31F8`**: the older r156 PSX 2.7.2 probe *emitted* 1,268 bytes;
that was not a count of matched bytes. The retained r165 probe emitted
1,296 (PSX) or 1,284 (CDK). Retail uses a 128-byte frame, block at `sp+72`
and animation at `sp+76`. The r156 frame is 120 bytes; r165 also reverses
the two slots. With PSX 2.7.2 the r135 indexed loops give a 136-byte
frame, the r156 pointer loops give 120, and using one of each gives 128.
The r156 object loop with the r135 generator loop, SF1 `16d11e59`'s
signed-short ID and an explicit resource stride recovers the frame, slots
and `s7`/`s8` assignments. This 1,272-byte variant matches 259 of 320
words by sequence but only 15 in place. At `+0x0C` it narrows into `v1`
before saving `s8`; retail saves `s8` first and narrows in `a0`. The first
five calls are four bytes early and the next two are eight bytes early.

**MOVIE**: for the existence callback, last result/retry are `0x8014BF44`
and `0x8014BF40`; prior status/current flag are `0x8014BED0` and
`0x8014BED4`. The invalid-state string is at `0x801469F8`. For acceptance,
the five clears are in `BF4C, BF50, BF48, BF58, BF54` order (high half
`8014`); retry is `BF4C`, new-card flag `BF58`, event `BF54`. Removing
the constraints on the result pointer and channel/mask restores the saved
registers. GCC 2.8.1 with `-mno-split-addresses` reproduces the dispatch
instructions for the 51-entry table at `0x80146A00`. The initial four-byte
displacements of entries 10 and 50 were independent: the address low half
preceded `UserFuncOpen` instead of occupying its delay slot, while the
error path copied the return value a second time. Keeping the channel live
before deriving the state pointer restores the nested branch delay. Keeping
the error result live separately from the owner and completion flag removes
the extra copy. Separate raw and tested event values restore the case 50
store order. As a diagnostic, stock GNU scheduling via the pinned
`--passthrough` option then gives 680 bytes and all 51 exact destinations,
but only 158 of 170 words match in place. Seven moves use OR rather than
ADDU and `+0x1B8..+0x1CC` uses different registers. Splitting addresses
instead misses the switch at callback `+0x24`. No opcode substitutions.

**BNR**: both OBJ_INTR indirect calls (`+0x580`, `+0xA58`) load the
zero-initialized `D_80122018`, skip null, and pass the signed object ID
at `+2`, as in `sf_pickup_complete_notify`. `UseSetLevSpecObjCallback`
writes the slot; `PickupInitData` clears it. That does not establish a
non-null callback target. The same OBJ_SCEN payload occurs in all six
builds; none of their MAIN or standalone images names `OBJ_SCEN`, while
all six MAINs name both `OBJ_INTR` and `OBJ_FNPC`.

Checking all 256 dispatch entries in each build gives 36 distinct relocation
stubs, including FNPC kind 24 and INTR kinds 11, 12, 49, 103, 107 and 119.
None selects SCEN. The two class descriptor hashes match across regions.
Packed checks now verify 23 indexed FNPC references (four-word groups at
`+0x2780` and `+0x27E0`, halfwords at `+0x2840`) and five indexed INTR
halfword references (`+0x14C8`, `+0x1508`). These are displacements, not
proof of array lengths or runtime index bounds. The direct module adapter
does not cover indexed accesses. No additional US bytes are credited.

`NPCInit` resets all 11 words of `npcList` (`0x80138460` US) to -1.
`NPCListAdd` scans the first five. FNPC's allocation path at `+0x12CC`
starts at `npcList + 5` and tests the remaining six words. A free slot
branches to `+0x1270` and records its zero-based index within that suffix
in the low nibble of `gameObjectsInfo[id] + 0x28`. On that path the
index is 0..5: six 512-byte strides from `+0x1B80` reach `+0x2780`, and
six 16-byte strides reach each of `+0x27E0` and `+0x2840`. The later
signed nibble extractions alone allow -8..7.

The type-9 path at `+0xA8` rejects negative nibbles at `+0xB4` before
the six indexed access groups at `+0x2F0`, `+0x540`, `+0x5FC`, `+0x790`,
`+0x7F4` and `+0xF58`. It does not reject 6 or 7 or check that the list
still names the object. Removal selects either the AI list index or the
nibble plus five, clears the selected word at `+0x17CC`, then sets the
nibble to -1 at `+0x1804`. Allocation exhaustion exits at `+0x12FC`
without writing the nibble; resetting the list does not reset that field.

Using `LevelLoadWorldBin` and `AllocateGOBJ` on the four US DLF world
tables gives 15/5/2/1 kind-24 objects in AFGHAN1/JUNGLE/LONDON2/LONDON3.
All 23 start with nibble zero, not -1. Their maximum counts per individual
sector activation list are 4/1/2/1. That is not a simultaneous activity
bound. In particular, a fresh zero passes the sign test without proving
ownership of slot zero. A dispatch-order or active-object proof is still
needed before treating the guard as a live-slot guarantee.

For PARA physics, GCC 2.7.2's first CSE pass merges the two independent
stack-address expressions for `w.orientation` (SP+264). The resulting
value lives across `EGSQuatToMatrixRot` in S0 and is reused for
`ApplyMatrixLV`. The extra word is not introduced by the assembler or
delay-slot pass. Changing pointer aliases alone did not remove that reuse.

INTR registration at `+0x13B4` calls exact `INTERACTObjInit`. Its first-ID
fields for kinds 11 and 107 agree with `PlayerResetActionRecords` at
`0x80121D5C` and `0x80121D68`. The stores use the old count at record +2;
the cursor loads use +4. The gaps from `+0x14C8` to `+0x1508` and then
`+0x1528` would fit 32 and 16 halfwords, respectively, but neither the
reset nor these increments proves such caps. In each PAL MAIN the only
direct JAL found to the callback setter is also `PickupInitData` passing
null. The two guarded calls are evidence of slot use, not a target.

**Zero runs**: INIT `+0x100EC`, MENU `+0x8D5C`, MOVIE `+0x13EC` and
TITLE `+0x6494` each follow a verified function by four zero bytes.
The respective rebuilt `.text` excesses are 8, 0, 4 and 4 bytes, not
uniform proof of retail ownership. MOVIE `+0x4304` follows the now-verified
`_card_create2` and `+0x4554` follows the exact end of the 464-byte PATCH object;
each has 12 zeros before the next SDK export. All six runs follow a return
and delay slot. A scan of MAIN and each enclosing overlay found no aligned
pointer, direct jump, branch or nearby high/low address pair targeting them.
This does not rule out computed references. Keep all 40 bytes in scope
and uncredited.

## MOVIE card I/O and format

US code reaches **930,748 / 1,150,180 bytes (80.92%)**. The 2,924 new
MOVIE SDK bytes bring US overlays to **276,168 / 303,644 (90.95%)**.
The five packed mission overlays were already complete. No MAIN, PAL,
data, or padding credit changes.

The original LIBMCRD member verifies four read/write exports and their
four callbacks at `+0x2034..+0x28CC`, then `MemCardUnformat` and the
private error mapper at `+0x2DC8..+0x2ED0` and the path helper at
`+0x2F7C..+0x2FD8`. The two switch tables supply 46 checked destinations
but no credit. `MemCardCreateFile` (252 bytes) and `MemCardFormat`
(116 bytes) at `+0x2C58..+0x2DC8` adapt SF2 `77f5c047` C without forced
registers and with independent US bindings. See [SDK](SDK.md).

## MOVIE memory card routines

US code reaches **927,824 / 1,150,180 bytes (80.67%)** across 3,112
placements. All 472 new bytes belong to the US MOVIE SDK. SF2 `b449fb44`
provided the two C routines and identified the two card checks. The SF3
build resolves their references to the retail US addresses.

| Routine | MOVIE offset | Bytes | Verification |
|---|---|---:|---|
| `MemCardInit` | +0x18C0 | 48 | PsyQ INIT object with three calls |
| `MemCardExist` | +0x19A0 | 104 | LIBMCRD object through the return delay slot |
| `MemCardAccept` | +0x1D24 | 104 | LIBMCRD object through the return delay slot |
| `InitCARD` | +0x2FD8 | 144 | C with ten resolved calls |
| `StartCARD` | +0x3068 | 72 | C with four resolved calls |

The two card checks register callbacks at +0x1A08 and +0x1D8C. The
callbacks and the +0x4340 patch helper receive no credit. `StartCARD`
ends where `UserFuncInit` begins. Eight compiler alignment bytes are
excluded. The MOVIE SDK total is 4,900 bytes.

SF1 `b670e210` added three MAIN functions and a MENU handler. SF3 has
already recovered `InterfaceUpdate` at 0x8005DC60. The other two MAIN
functions had no whole match. The four remaining bytes in MENU cannot
hold the 448-byte handler.

## TITLE2 settings, tally and SDK disc type

US code reaches **927,352 / 1,150,180 bytes (80.63%)** across 3,107
placements. Both TITLE2 functions also rebuild exactly in all five PAL
versions, adding 2,200 bytes per version.

- The memory card callback at TITLE2 +0x2D7C, `Title2LoadSettingsComplete`,
  matches 780 bytes. It restores the control mappings and refreshes the
  settings. The caller at +0x3088 now names the callback. The PS1 build
  reserves two unused stack words to reproduce the retail save offsets.
- `iSetupTally` matches 1,420 bytes at +0x6F40 in the US and +0x6F20
  in PAL. The mode table points to the entry in each build. The SF2
  implementation from `b1fae538` needed SF3 layout and line break changes.
- `CdGetDiskType` matches 360 bytes at 0x80101CDC using the SF2 source
  from `84ff2d4d` with SF3 bindings. It stays in the SDK total. The SDK
  verifier now compiles the C source in CI and can additionally compare
  the 275 archive routines locally with the private PsyQ libraries.

The three matches exclude all trailing alignment. SF1 `80e81190` prompted
a check of ParticleUpdate and PlayerReinit. Their SF3 entries already
include the initial loads.

## OBJ_GEN complete and TITLE data boundaries

US code is **924,792 / 1,150,180 bytes (80.40%)** across 3,104
placements. OBJ_GEN adds 1,812 bytes. Its full dispatcher matches at both
load addresses and in all 28 packed placements. The nine object kinds
share this entry. The checker verifies the initialized MAIN byte and
halfword references against their own data objects. No provider bytes,
data or 12-byte trailing alignment are added to code.

The BNR total is 57,840 / 73,008 bytes, with 23 of 26 modules complete.
The remaining gaps are OBJ_FNPC, OBJ_INTR and OBJ_SCEN.

TITLE's final format string and nine-entry switch table now have independent
boundaries. Ten bytes of alignment are excluded. The overlay data build
reproduces all 23,350 scoped bytes across 39 objects.

## Terrain, HUD bars and private SDK routines

US code reaches **922,980 / 1,150,180 bytes (80.25%)** across 3,103
placements. This round adds 6,636 exact US code bytes. Each of the five
PAL overlays gains 1,668 bytes from the same terrain source.

- INIT `SetupTerrain` at +0xA0D0 ends at +0xA754. The caller at +0x4E3C
  passes the sector block size and preload flag. SF2 `a285b07e` supplied
  the control flow. The SF3 port expresses the operations in C with empty
  scheduling constraints and uses `EGSHogOpenDirectoryOnly`. All six
  builds reproduce their respective retail bytes.
- MAIN `iInterfaceUpdateBars` at `0x8005AE54` adds 2,020 bytes. SF2
  `379ddc6a` provided the starting point. SF3 uses a different visibility
  mask and different HUD and player offsets. Both callers still match.
- The original CDREAD and PADIF members prove nine private routines
  totaling 2,948 bytes. Their offset names are authored. See [SDK](SDK.md)
  for the caller and callback evidence. The two C functions and PADIF
  each exclude 12 trailing bytes of assembler alignment.
- Following the SF2 menu audit, LHU and SH accesses confirm a halfword
  repeat step at MENU +0x925C and MENU2 +0x8D50. Excluding the next two
  bytes in each overlay reduces the verified overlay data total to 23,360.

## OBJ_SNOW complete at both load addresses

US code is **916,344 / 1,150,180 bytes (79.67%)** across 3,092
placements. The 776-byte dispatcher completes all six OBJ_SNOW routines.
The linked bodies reproduce the first 3,548 bytes of the packed module
at both addresses. The following eight fill bytes remain excluded.

SF2's snow dispatcher supplied the control flow. SF3 drops two level-17
checks and moves the module state. The verifier checks the entry stub,
MAIN references and S7-relative byte loads and stores against retail.
The BNR total is 56,028 / 73,008 code bytes. Only OBJ_FNPC, OBJ_GEN,
OBJ_INTR and OBJ_SCEN still have gaps.

Treat the SENATE2 OBJ_SCEN payload as a possible SF2 remnant. All
5,160 file bytes match SF2 at `4b76b63c`, including 3,032 code bytes.
The US executable has no `OBJ_SCEN` name for the normal class lookup.
Eight distinct JAL targets and the callback at `0x8002D9A4` land inside
owned SF3 routines. For example, `0x800265F4` is EGSListRemove +0x94.
Keep the payload in scope and uncredited pending SF3 binding evidence.

## Display defaults in the MAIN text range

US code is **915,568 / 1,150,180 bytes (79.60%)** across 3,091
placements. The matched instruction count is unchanged. Following
SF1 `c3ad730a` and SF2 `c98527cc`, the display words between the return
at `0x8001D798` and the next entry at `0x8001D7B0` are excluded from
code. The flash and ambient initializers add eight verified data bytes.
Two runtime slots receive no credit. See [the SF3 references](DATA.md#display-defaults-embedded-in-text).


## Complete US vehicle and parachute modules, movement and HUD markers

US code now matches **915,568 / 1,150,196 bytes (79.60%)** across 3,091
placements. This round adds 13,264 bytes, including 172 from PsyQ.

- All 31 OBJ_VEH functions (11,560 bytes) and 25 OBJ_PARA functions
  (10,872 bytes) reproduce the packed US modules at both test addresses.
  Their code intervals end at +0x2D28 and +0x2A78 respectively. Data
  following those boundaries is excluded. The vehicle dispatcher adds
  SF3's type-132 handler and moving fire effect to the SF2 control flow.
- The BNR verifier now checks module-relative address formation, word
  accesses and callback targets. The two nested dispatch paths preserve
  the original message. The parachute handler's LevelCreateGOBJ reference
  is bounded by two owned INIT neighbors and confirmed from RELOC_OBJ_SCEN.
  It earns no new INIT credit. The dispatcher uses the existing scratchpad
  stack switch.
- SF2 `8d07936a` and `1208c668` supplied the starting points for
  `iInterfaceMoveMarker` (1,796 bytes) and `MovementGobjUpdatePosition`
  (2,500 bytes). The retail marker routine reads an existing stack word
  when positioning an offscreen caption. The host fallback uses zero.
- The original PsyQ 4.4 objects verify AddPrim, GetTPage, GetVideoMode
  and TransMatrix through their return delay slots. The SDK verifier
  checks and excludes 32 bytes of trailing alignment across these four.

Peer checks through SF1 `c3ad730a` and SF2 `19eb0444` found no further
whole US transfers from the latest data and regional updates.


## Player actions, text layout, face transforms and retail vehicles and multiplayer

US code now matches **902,304 / 1,150,196 bytes (78.45%)** across 3,079
placements. These eight functions add 11,804 bytes.

- MAIN gains `PlayerUseCAS` at `0x8003D708`, `iTextAddStringCommon` at
  `0x800A8F18` and `iFacelistTransformEmdGameObjectFaces` at `0x800BC194`.
  The 17-entry jump table for player actions was checked separately and
  receives no additional credit. All four text callers share the recovered
  six-argument declaration.
- Retail OBJ_VEH gains crash handling at `+0xF7C`, path updates at
  `+0x147C` and driving at `+0x16F8`. SF2 provided the starting points.
  SF3 uses its own sound cue, table offsets and path tracking. The drive
  routine retains the native conditional after the constant mode selection.
- ARENA1 gains `MultiPlayerDoDeath` at `+0x7D8` and `MultiPlayerDamageRadius`
  at `+0xD30`. All 9,748 currently scoped FOG code bytes match. The level
  verifier distinguishes signed quotient and remainder sequences.

The comparison used SF1 `a4c59f94` and SF2 `4ea7526c`. All eight ranges
exclude linker fill. The overlays were checked against the packed US disc.


## CAS animation, shadow vertices and snow particles

US code now matches **890,500 / 1,150,196 bytes (77.42%)** across 3,071
placements. The 1,912-byte `iCASProcessAnim` at `0x80043E98` adapts the
action handler from SF2 `af7c3b0c`. The caller at `0x80044940` and all nine
direct providers were checked. Eight alignment bytes at the start of
`iCASProcessAnimDep` remain excluded.

The 1,992-byte `iShadowCalculateVertices` at `0x800B129C` follows SF2
`59d08563` with the SF3 position and bone checks. Its caller now declares
the fourth argument, a vertex count. Both callers still reproduce their
retail code. The eight bytes following the shadow routine are excluded.

The 1,616-byte snow update at `OBJ_SNOW +0x78C` ends at the
code boundary `+0xDDC`. The dispatcher at `+0x0` remains open.

SF2 `143c3614` supplied the update loop. SF3 uses a different camera field
and stores the next particle pointer at byte 28. The module's wind flag is
at `+0xE28`. For declared BNR byte loads, the assembler adapter preserves
the two-word reference and relocates the load relative to S7. The verifier
checks the empty high-word slot, the load and the data offset at both link
bases. The flag receives no code credit. The five PAL totals are unchanged.

## OBJ_GLSS and OBJ_TGT code complete

The two dispatchers add **2,712 US retail bytes**, bringing the total to
**884,980 / 1,150,196 (76.94%)** across 3,068 function placements.

| Module | New dispatcher | Total matched code | Packed copies checked |
| --- | ---: | ---: | ---: |
| OBJ_GLSS | 1,204 | 2,256 / 2,256 | 17 |
| OBJ_TGT | 1,508 | 3,508 / 3,508 | 14 |

Both SF2 ports use the SF3 class tables, guarded INIT calls and native sound
indices. OBJ_TGT also handles the level-specific loop and damage cues. The
verifier checks all local calls and reproduces both modules at two load
addresses. Each dispatcher excludes 12 trailing alignment bytes. Each uses
one empty PS1 register constraint to schedule the message load.

SF1 `3def13d` covers briefing selection, already matched as `iChangeBriefing`
in both SF3 menu overlays. The dispatcher sources came from SF2 `2defb29a`.
SF2 `e52fc41c` adds NPC generator creation. SF3 already owns the entire
324-byte `NPCCreateGenerator` at `0x80082BAC`, despite the older note on
its caller `NPCGenerate`.

## Directional input, grid, lens flares, spawn selection and glass

Six placements add **3,512 US retail bytes** for a total of
**882,268 / 1,150,196 (76.71%)**.

* MAIN gains 1,076 bytes for directional joystick input and 276 for the
  interface grid. Both use C with register constraints on PS1. The three
  movement and camera helpers called by the joystick routine remain uncredited.
* INIT gains 1,088 bytes for camera lens flare setup at `+0xEA60`.
* ARENA1 gains 440 bytes for spawn selection at `+0x27C`. The native code
  computes an excess distance but uses the full distance for scoring.
* OBJ_GLSS gains 392 bytes at `+0x534` and 240 at `+0x6BC` for impact and
  shattering. Both match at both link bases with SF3 sound and camera bindings.

The report excludes 40 bytes of compiler alignment. SF1 `6c317625` and SF2
`2defb29a` were checked. The SF2 grid and glass impact routines in `a3138425`
and the INIT camera routine in `cd1b9a0d` supplied new matches.

## MENU map and OBJ_TGT glass effect

The US retail report reaches **878,756 / 1,150,196 code bytes (76.40%)**.

The MENU initializer at `+0x587C` adds 1,632 bytes. It shares the MENU2
source, with six text handles and a 0x17000-byte stream buffer. The packed
MENU mode table at `+0x9120` selects the function.

The SF2 target helper adapted for OBJ_TGT adds 208 bytes at `+0x650`.
Both link bases reproduce the native body. The verifier checks the full
1,620-byte MAIN glass-particle callee against its neighbours and a separate
call from `ParticleGlassPaneWall`. Only the overlay helper receives credit.
The five PAL reports retain their existing totals and refresh the digest of
the BNR verifier.

## Animation, HUD markers and the MENU2 map

The US retail build gains **3,604 bytes** and reaches **876,916 / 1,150,196
code bytes (76.24%)**.

| Retail entry | Routine | Exact bytes |
| --- | --- | ---: |
| MAIN `0x800A2B04` | `AnimateProcess` | 1,052 |
| MAIN `0x80064230` | `iInterfaceUpdateMarkers` | 924 |
| MENU2 `+0x54D0` | `iPreinitializeMap` | 1,628 |

The MAIN ports adapt SF2 source. Both animation modes call the recovered
entry, and two calls use the existing PS1 scratchpad stack macro. The
marker routine calls the native movement helper at `0x80063B2C`. The MENU2
mode table at `+0x8C1C` selects the map initializer. Each routine excludes
four bytes of trailing compiler fill.

## AFRICA2 boulder dispatcher

The 1,468-byte SF3 boulder dispatcher completes the **1,984 scoped code bytes
in AFRICA2.OVL**. The US retail report now covers **873,312 / 1,150,196
code bytes (75.93%)**.

The source adapts the COLO dispatcher published in SF2 commit `1361f005`.
Three packed AFRICA2 boulder models use class 112, whose MAIN dispatch-table
entry selects `AFRICA2.OVL +0x48`. The SF3 routine resets its smoke counters
on message 17 and uses sound cues 19 and 20. The packed reference check covers
24 direct callees and one callback address across MAIN, INIT and AFRICA2.
The function ends immediately before the owned trigger routine at `+0x604`.
Four bytes of compiler fill are excluded.

## DamageGOBJ

The SF2 port of `DamageGOBJ` adds **1,432 US MAIN code bytes** at
`0x8008DC04`, bringing the report to **871,844 / 1,150,196 (75.80%)**.
All 25 direct calls in MAIN enter at the start of the routine. The native
calls to the particle launchers pass both a source ID and a position pointer.
The final call binds to `DamageGobjCAS` at `0x8008CCC0`, independently
identified by its prototype counterpart and the owned `DamageGOBJDestroy`
caller. Eight bytes of compiler fill after the return belong to the following
retail routine and are excluded.

## ARENA1 player cues and two SF2 MAIN ports

The US retail report reaches **870,412 / 1,150,196 code bytes (75.68%)**.
The three recovered routines add 2,252 bytes.

| Retail location | Routine | Exact bytes |
| --- | --- | ---: |
| MAIN `0x800447B4` | `iProcessActionReqList` | 988 |
| MAIN `0x800916DC` | `iCollisionGobj2Faces` | 736 |
| ARENA1 `+0x6C` | `SF3FOG_Arena1PlayPlayerCue` | 528 |

The two MAIN routines use MIT-licensed SF2 source. Their manifests record the
native calls and each external binding. Four bytes of compiler fill following
the action request loop are excluded. The packed ARENA1 caller at `+0xC30`
selects the cue routine, which calls the retail random-number and XA playback
routines. Its complete linked body matches the packed module.

The private PsyQ 4.4 audit identified the 84-byte `movieCardResultCode` and
92-byte `movieCardMakeDeviceName` as internal LIBMCRD code. Withdrawing those
two US MOVIE game-C credits brings the net gain to **2,076 bytes**.
The alignment ledger now records the four unowned fill bytes after
`EGSDisplayStopLevel` at `0x8001701C`, where `EndFlash` begins.

## JUNGLE3 threat reaction

`SF3FOG_Jungle3ReactToThreat` adds **1,828 unique US FOG code bytes**, reaching
**868,336 / 1,150,196 (75.49%)**. Two packed JUNGLE3 callers select the
exact C body at `+0x3E0`; all three registered JUNGLE3 callbacks and eleven
direct MAIN callees are already owned. The verified native address bindings
add no data credit, and MAIN, SDK, and PAL counts are unchanged.

## AFRICA2 trigger chain

`SF3FOG_Africa2TriggerChain` adds **368 unique US FOG code bytes**, reaching
**866,508 / 1,150,196 (75.34%)**. The packed AFRICA2 scheduler call
receives the callback at `+0x604`; the complete plain-C body matches under
both pinned 2.7.2 compilers. Both direct MAIN callees already have ownership.
No MAIN, SDK, data, or PAL credit is added.

## Matching round 149

`SF3FOG_Jungle3FirstHook` adds **888 unique US FOG code bytes**, reaching
**866,140 / 1,150,196 (75.30%)**. The owned object event registers the
exact entry, and the five MAIN callees already have ownership. The native
address bindings cover two authenticated pre-code data views without
claiming the header, code, padding, or any data credit. MAIN, SDK, and PAL
counts are unchanged.

## Matching round 148

`SF3FOG_Arena1ClearInteraction` adds **448 unique US FOG code bytes**,
reaching **865,252 / 1,150,196 (75.23%)**.
The packed ARENA1 call at `+0xA94` selects the exact plain-C body at
`+0x618`; all four direct MAIN callees retain their existing ownership.
The code is counted once across the 20 identical ARENA1 placements.
MAIN BSS address bindings verify existing runtime storage without adding
data, SDK, or regional credit.

## December 11 matching round 129

`InitCasRetailTables` adds **356 unique US INIT code bytes**, reaching
**864,804 / 1,150,196 (75.19%)** across 3,048 matched placements.

Packed INIT verifies the initializer's call from `InitFunction_0479C` and
adjacent bounds; packed MAIN confirms its CAS action, animation, and sequence
tables. No MAIN, SDK, data, or regional credit is added.

This forward correction withdraws `ParticleWind` (660 bytes) and
`iInterfaceDoScope` (1,156 bytes). Both rebuilt byte-for-byte, but their
instruction-emitting inline assembly is outside the approved exceptions and
does not qualify for recovered C credit. Their original publication remains
in history at `26568836`.

## December 11 matching round 128

`PlayerCameraModeCAS` adds **1,532 unique US MAIN bytes**, reaching
**864,448 / 1,150,196 (75.16%)** across 3,047 matched placements.
The pinned MIT SF2 source matches after adapting three SF3 event paths and
rebinding actor state and call targets. Packed MAIN confirms slot 7 of the
owned `iCASProcessAnimDep` callback table, all sixteen direct providers, the
teleport function pointer, and the 105 existing switch entries. No overlay,
SDK, data, or regional credit is added.

## December 11 matching round 127

`EdgeGobjUpdateAfterDisplay` adds **780 unique US MAIN bytes**, reaching
**862,916 / 1,150,196 (75.02%)** across 3,046 matched placements.
The pinned MIT SF2 source matches after adapting the actor work-pointer
offset. Packed MAIN independently verifies the call from
`iMovementUpdateLoop0_0` and the existing `iEdgeGobjExtractEdgesFromNearFaces`
target. No overlay, SDK, data, or regional credit is added.

## December 11 matching round 126

`iPlayerRegisterPushForce` adds **1,600 unique US MAIN bytes**, reaching
**862,136 / 1,150,196 (74.96%)** across 3,045 matched placements.
The pinned MIT SF2 source matches after binding the SF3 data and calls.
The packed MAIN proves the entry from `PlayerJumpCASAnimCB` and the
existing MAIN and SDK call targets. No overlay, SDK, data, or regional
credit is added.

## December 11 matching round 125

Three routines add **3,552 unique US overlay bytes**, reaching
**860,536 / 1,150,196 (74.82%)** across 3,044 matched placements.

| Routine | Bytes | Packed copies |
|---|---:|---:|
| `SF3ObjRotDispatch` | 2,004 | 6 |
| `SF3ObjParaCheckAnchorProximity` | 500 | 1 |
| `SF3ObjParaAttachActor` | 1,048 | 1 |

Both load bases reproduce the pinned MIT SF2 adaptations. The packed proof
binds both ROT class kinds to the already-matched INIT provider and verifies
the PARA ingress routes, local calls, and all three `MovementGobjTeleport`
address sites. No additional MAIN, SDK, data, or regional credit is claimed.

## December 11 matching round 124

Five `OBJ_SNKF` routines add **1,164 unique US overlay bytes**, reaching
**856,984 / 1,150,196 (74.51%)** across 3,041 matched placements.

| Routine | Bytes |
|---|---:|
| `SF3ObjSnkfDispatch` | 452 |
| `SF3ObjSnkfFailMission` | 44 |
| `SF3ObjSnkfRaiseAlert` | 192 |
| `SF3ObjSnkfHitObject` | 316 |
| `SF3ObjSnkfFailSlot` | 160 |

The pinned MIT SF2 adaptation matches at both load bases. The packed
`RIDGE.FOG` copy authenticates the native dispatcher, its already-matched
INIT and MAIN providers, and the three-tick mission-failure callback with
null timer data. The module tail remains outside code credit; MAIN, SDK,
data, and regional credit are unchanged.

## December 11 matching round 123

Four routines add **2,620 unique US overlay bytes**, reaching
**855,820 / 1,150,196 (74.41%)** across 3,036 matched placements.

| Routine | Bytes | Packed copies |
|---|---:|---:|
| `SF3ObjLdetDispatch` | 500 | 1 |
| `SF3ObjLdetTrigger` | 268 | 1 |
| `SF3ObjPathDispatch` | 1,156 | 10 |
| `SF3ObjSnowUpdateParticles` | 696 | 1 |

The MIT SF2 adaptations match at both bases. Packed verification authenticates
the LDET and PATH class entries, their already-matched INIT providers, and
the SNOW helper's native entry. The SNOW dispatcher remains unclaimed;
its helper's call to SDK `rand` earns no new SDK credit. No MAIN, data,
or regional credit changes.

## December 11 matching round 122

Three object dispatchers add **6,192 unique US overlay bytes**, reaching
**853,200 / 1,150,196 (74.18%)** across 3,032 matched placements.

| Dispatcher | Bytes | Packed copies | SF3-specific behavior |
|---|---:|---:|---|
| `SF3ObjDoorDispatch` | 1,948 | 8 | Prompt 40 and a sound-field check before changing door side |
| `SF3ObjDorpDispatch` | 2,244 | 8 | Prompt 40 and damage cleanup on collision removal |
| `SF3ObjLitDispatch` | 2,000 | 33 | Type-specific animation flag and a live object-ID load |

The pinned MIT SF2 adaptations match at both load bases. Packed verification
checks the object-class entries, all MAIN and local providers, and each
message-2 call to the already-matched `DOORObjInit` or `LIGHTObjInit`.
No MAIN, SDK, data, or regional credit changes; compiler fill is not credited.

## December 11 matching round 121

`__relocDispatch` adds **192 unique US MAIN bytes**, reaching
**847,008 / 1,150,196 (73.64%)** across 3,029 matched placements.
Packed retail verifies its register-indirect entry from the owned
`__reloc` trampoline and both direct providers, `EGSHogGetBlockByName`
and SDK `sprintf`. Dynamic callback bodies are not credited. No SDK,
overlay, data, or regional credit changes.

## December 11 matching round 120

`iDrawSniperCursor` adds **1,320 unique US MAIN bytes**, reaching
**846,816 / 1,150,196 (73.62%)** across 3,028 matched placements.
The pinned MIT SF2 adaptation uses SF3 interface offsets and
preserves the native division using C arithmetic and empty HI/HI:LO
constraints. Packed retail verifies the `iPlaceTargetCursor` call
and the sole direct provider, SDK `rand`. No SDK, overlay, data,
or regional credit changes.

## December 11 matching round 119

The queued radio dispatch routine at `0x800B5AF8` adds **356 unique
US MAIN bytes**, reaching **845,496 / 1,150,196 (73.51%)** across
3,027 matched placements. Its retail caller and the sole direct
provider, `PlayerRequestRadio`, were verified from native and packed
retail. The preceding eight-byte gap stays uncredited. No SDK,
overlay, data, or regional credit changes.

## December 11 matching round 118

Three routines add **1,808 unique US MAIN bytes**, reaching
**845,140 / 1,150,196 (73.48%)** across 3,026 matched placements.
`NPCCreateGenerator` adds 324 bytes and calls the previously matched
`NPCResetToPathStart`. `EGSDisplayStopLevel` adds 156 bytes.
`WeaponDrop` adds 1,328 bytes from a pinned MIT SF2 adaptation with
no instruction-emitting inline assembly. Packed retail ingress and
all direct providers were verified, with SDK ownership counted
separately. No SDK, overlay, data, or regional credit changes.

## December 11 matching round 117

`FindTarget` adds **1,240 unique US MAIN bytes**, reaching
**843,332 / 1,150,196 (73.32%)** across 3,023 matched placements.
The pinned MIT SF2 adaptation uses SF3's cop check and updated
player layouts, with no instruction-emitting inline assembly.
All three native direct ingress sites and five direct providers
were verified. No SDK, overlay, data, or regional credit changes.

## December 11 matching round 116

`NPCResetToPathStart` adds **1,436 unique US MAIN bytes**, reaching
**842,092 / 1,150,196 (73.21%)** across 3,022 matched placements.
The pinned MIT SF2 adaptation matches SF3's expanded movement-mode
initialization and path-type remapping. The native caller and all
five direct providers were verified. No SDK, overlay, data, or
regional credit changes; four compiler fill bytes remain uncredited.

## December 11 matching round 115

`CheckStreamRequests` adds **1,200 unique US MAIN bytes**, reaching
**840,656 / 1,150,196 (73.09%)** across 3,021 matched placements.
The pinned MIT SF2 adaptation uses C loads and stores in place of
instruction-emitting assembly. Seven native ingress sites and all
14 direct game/SDK callees were verified. No SDK, overlay, data,
or regional credit changes.

## December 11 matching round 114

Two complete routines add **1,792 unique US retail code bytes**, reaching
**839,456 / 1,150,196 (72.98%)** across 3,020 matched placements.
`TargetAimCAS` adds 1,144 MAIN bytes, with its native callback slot
and outgoing bindings verified. `iFaceListInitBoundingBoxPool` adds
648 packed INIT bytes, with the `FaceListGobjInit` call and adjacent
fake-face helper checked. Both MIT SF2 adaptations compile without
instruction-emitting inline assembly. No SDK, data, or regional
credit changes; compiler alignment fill remains uncredited.

## December 11 matching round 113

`iInterfaceUpdateRadar` adds **1,116 unique US MAIN bytes**, reaching
**837,664 / 1,150,196 (72.83%)** across 3,018 matched placements.
The pinned MIT SF2 adaptation matches the complete SF3 retail body
including the SF3 highlight blink and sound behavior. Both native
callers and all 15 direct bindings were verified, including the
threat-position helper from round 112. No SDK, data, or regional
credit changes; four compiler fill bytes remain uncredited.

## December 11 matching round 112

`iInterfaceThreatSetPosition` adds **864 unique US MAIN bytes**, reaching
**836,548 / 1,150,196 (72.73%)** across 3,017 matched placements.
The pinned MIT SF2 adaptation matches the complete SF3 retail body
with SF3's position helper and shifted radar fields. The native radar
caller and all outgoing bindings were verified; the radar caller itself
remains uncredited. No SDK, data, or regional credit changes.

## December 11 matching round 111

`ParticleGrenadeLauncher` adds **988 unique US MAIN bytes**, reaching
**835,684 / 1,150,196 (72.66%)** across 3,016 matched placements. The
independently authored SF3 routine matches the full retail body and
binds to four owned callees. `DamageGOBJ` now has this provider but
still awaits `DamageGobjCAS` at `0x8008CCC0`. No SDK, data, or regional
credit changes.

## December 11 matching round 110

`iMovementGobjShouldExitCrawl` adds **736 unique US MAIN bytes**, reaching
**834,696 / 1,150,196 (72.57%)** across 3,015 matched placements. The
pinned MIT SF2 source matches the full SF3 body. Its native caller and
geometry callee were verified; the following 2,352-byte routine at
`0x8006C324` remains uncredited. No SDK, data, or regional credit changes.

## December 11 matching round 109

`iPlayerHandleWeapons` (624 B) and `EGSDisplayCalculateHMDTerrainLighting`
(524 B) add **1,148 unique US MAIN bytes**, reaching **833,960 /
1,150,196 (72.51%)** across 3,014 matched placements. Both pinned MIT
SF2 adaptations match their full SF3 retail bodies and bind to verified
providers. The exact 736-byte `iCollisionGobj2Faces` remains uncredited
pending its native providers at `0x80099420` and `0x800B8E60`. No SDK,
data, or regional credit changes.

## December 11 matching round 108

`playerWeaponActionUpdate` adds **1,124 unique US MAIN bytes**, reaching
**832,812 / 1,150,196 (72.41%)** across 3,012 matched placements. The
pinned MIT SF2 adaptation uses SF3 action IDs 29 and 30 and two updated
weapon-state offsets. Its retail caller and outgoing bindings were
verified; the caller itself remains uncredited. No SDK, data, or
regional credit changes.

## December 11 matching round 107

`iGameCameraScrimUpdate` adds **1,912 unique US MAIN bytes**, reaching
**831,688 / 1,150,196 (72.31%)** across 3,011 matched placements. The
independently authored draft now matches the complete retail body;
its two native callers and all direct outgoing calls were verified.
The existing rotation, SDK, and data owners retain their credit.

## December 11 matching round 106

The joystick camera-basis conversion (840 B) and `PlasmaRun` (848 B)
add **1,688 unique US MAIN bytes**, reaching **829,776 / 1,150,196
(72.14%)** across 3,010 matched placements. Both pinned MIT SF2
adaptations match the complete SF3 retail bodies. Native MAIN callers
and outgoing bindings were verified; PsyQ upload calls, alignment
padding, data, and regional builds add no credit.

## December 11 matching round 105

`EGSDisplaySortFogScrim` adds **784 unique US MAIN bytes**, reaching
**828,088 / 1,150,196 (72.00% rounded)** across 3,008 matched placements.
The pinned MIT SF2 adaptation matches the complete SF3 body at
`[0x80013D44, 0x80014054)`. The retail `GetTPage` call uses the known
PsyQ entry; that SDK body remains uncredited because the available 4.4
object does not match SF3's extent. No SDK, data, or regional credit changes.

## December 11 matching round 104

The ELEV (1,480 B) and LSPT (1,284 B) dispatchers add **2,764 unique US
overlay bytes**, reaching **827,304 / 1,150,196 (71.93%)** across 3,007
matched placements. The SF2 adaptations match at both link bases.
Native class dispatch and message-2 guards bind the already-owned INIT
entries `ELEVATORObjInit` and `InitFunction_08CB8` across four packed
placements. Repeated copies, compiler fill, and the INIT bodies add no
new credit.

## December 11 matching round 103

The elevator activation and path-start helpers add **276 unique US
OBJ_ELEV bytes**, reaching **824,540 / 1,150,196 (71.69%)** across
3,005 matched placements. Both native dispatcher entries and the
same-module call chain were verified at both link bases. The caller
dispatcher and repeated FOG copies remain uncredited, as does compiler
alignment fill.

## December 11 matching round 102

The elevator path update (384 B), linked-door state (884 B), and
target path advance (220 B) add **1,488 unique US overlay bytes**,
reaching **824,264 / 1,150,196 (71.66%)** across 3,003 matched
placements. Each uses the now-owned `PathHandleEx`; packed ingress,
MAIN and local callees, and compiler output at both link bases were
verified. The SF2 linked-door port retains its MIT notice. Repeated
FOG copies, unowned callers, referenced data, and alignment fill add
no credit.

## December 11 matching round 101

`PathHandleEx` adds **1,032 exact US MAIN bytes**, reaching
**822,776 / 1,150,196 (71.53%)** across 3,000 matched placements.
The independently authored C matches the entire retail interval and
all nine direct callees are already owned. Eight compiler fill bytes
remain uncredited. No overlay, data, regional, or SDK credit.

## December 11 matching round 100

The camera constructor adds **524 exact US MAIN bytes**, reaching
**821,744 / 1,150,196 (71.44%)** across 2,999 matched placements. The SF2
port retains its MIT notice and uses SF3's GP-relative halfword camera
counter. Both native callers and the existing MAIN and PsyQ callees
were verified. Camera storage and defaults are BSS. Four compiler fill
bytes remain uncredited. No new data, regional, or SDK credit.

## December 11 matching round 99

The MOVIE buffer initializer (620 bytes), card result adapter (84), and
device-name builder (92) add **796 exact US overlay bytes**, reaching
**821,220 / 1,150,196 (71.40%)** across 2,998 matched placements. The SF2
ports retain their MIT notices. Packed MOVIE bytes and native callers
were checked independently; the initializer uses two already-matched
callees. The six-byte device template, 20 compiler fill bytes, and
unmatched callers receive no credit. No new regional or SDK credit.

## December 11 matching round 98

Four OBJ_PARA route helpers (velocity 412 bytes, initialization 336,
interpolation 284, advancement 200) add **1,232 exact US overlay bytes**,
reaching **820,424 / 1,150,196 (71.33%)** across 2,995 matched placements.
The SF2 ports retain their MIT notices. Route advancement forwards the
native third argument to the already-matched route condition. Unmatched
callers and 16 bytes of compiler fill remain uncredited. No new data,
regional, or SDK credit.

## December 11 matching round 97

The OBJ_PARA opening progression (380 bytes), stop/list transition (156),
and route condition (184) add **720 exact US overlay bytes**, reaching
**819,192 / 1,150,196 (71.22%)** across 2,991 matched placements. The SF2
ports retain their MIT notices. Both opening progression calls within the
module are verified against matched bodies. The remaining OBJ_PARA gaps
and 16 bytes of compiler fill remain uncredited. No new data, regional,
or SDK credit.

## December 11 matching round 96

The OBJ_PARA player visibility helper adds **776 exact US overlay bytes**
for **818,472 / 1,150,196 (71.16%)** across 2,988 matched placements. The
SF2 port retains its MIT notice. The two MAIN player slots and three
already-owned PsyQ exports are verified separately. Eight compiler fill
bytes and the caller remain uncredited. No new data, regional, or SDK credit.

## December 11 matching round 95

The interface border setup (500 bytes) and packet builder (272) add
**772 exact US MAIN bytes**, and `VEHICLEObjInit` adds **596 exact US
INIT bytes**, for **817,696 / 1,150,196 (71.09%)** across 2,987 matched
placements. The SF2 ports retain their MIT notices. The initializer
keeps SF3's level-11 exception. `PathSetupEX` was already credited, and
the INIT callee at +0x31F8 remains uncredited. The 276-byte MAIN suffix
and 24 compiler fill bytes remain uncredited. No new data, regional,
or SDK credit.

## December 11 matching round 94

The OBJ_BEAM (316 bytes), OBJ_PART (364), and OBJ_LIR (408) dispatchers
add **1,088 exact US overlay bytes** for **816,328 / 1,150,196 (70.97%)**
across 2,984 matched placements. The SF2 ports retain their MIT notices.
Packed INIT verification resolves all callees through the existing retail
code partition, and LIR's two exclusive INIT branches are verified.
Sixteen compiler fill bytes are excluded. No new INIT, data, regional,
or SDK credit.

## December 11 matching round 93

The OBJ_DOOR rotation (504 bytes), side test (264), and song selection
(172) add **940 exact US overlay bytes** for **815,240 / 1,150,196
(70.88%)** across 2,981 matched placements. The SF2 ports retain their
MIT notices. The eight packed copies and local calls are verified
against SF3; the enclosing dispatcher remains uncredited. Twenty bytes
of compiler fill are excluded. No new data, regional, or SDK credit.

## December 11 matching round 92

The OBJ_FIRE dispatcher (576 bytes), OBJ_SND dispatcher (548), OBJ_LIR
light switch (152), and OBJ_VEH health tier (176) add **1,452 exact US
overlay bytes** for **814,300 / 1,150,196 (70.80%)** across 2,978 matched
placements. FIRE and SND use already-owned INIT routines; both native FIRE
branch entries into the message-2 guard are verified. The three SF2 ports
retain their MIT notices. Twenty compiler fill bytes are excluded. No new
data, regional, or SDK credit.

## December 11 matching round 91

The OBJ_VEH linked-fire start (176 bytes), stop (128), and spawn (316),
hazard update (368), and movement finish (332) add **1,320 exact US
overlay bytes** for **812,848 / 1,150,196 (70.67%)** across 2,974 matched
placements. Four SF2 ports retain their MIT notices; the SF3-specific
spawn code was independently reconstructed. The level test uses the
existing signed halfword in MAIN BSS. Eight compiler fill bytes are
excluded. No new data, regional, or SDK credit.

## December 11 matching round 90

The OBJ_VEH fire-update (500 bytes), enable (64), and sound-start (104)
routines add **668 exact US overlay bytes** for **811,528 / 1,150,196
(70.56%)** across 2,969 matched placements. The update and enable ports
retain their SF2 MIT notices. SF3's eight packed copies, relative call
chain, existing MAIN bindings, and both build bases verify independently.
Twenty compiler fill bytes are excluded. No new data, regional, or SDK credit.

## December 11 matching round 89

The switch, night-vision, and effect dispatchers add **3,312 exact US
overlay bytes**: OBJ_SWIT (2,504), OBJ_NVIS (320), and OBJ_EFX (488).
The result is **810,860 / 1,150,196 (70.50%)** across 2,966 matched
placements. Each module is counted once across packed copies.

The verifier ties the guarded message-2 calls to owned functions in the
disc's packed INIT.OVL, passing through the native object-kind table,
class stub, and S7-relative dispatcher. The switch timer callback is a
verified MAIN code address, not data. Sixteen compiler fill bytes are
excluded. No new data, regional, or SDK credit.

## December 10 matching round 88

The OBJ_VEH part destruction callback `[+0xE28, +0xEDC)` adds 180 exact
US overlay bytes for **807,548 / 1,150,196 (70.21%)** across 2,963 matched
placements. Registration passes the S7-relative callback in A3 to the
existing hierarchical part consumer. Twelve compiler fill bytes are
excluded. No new data, regional, or SDK credit.

## December 10 matching round 87

The OBJ_LIT light cycle `[+0x818, +0x9A4)` adds 396 exact US overlay
bytes for **807,368 / 1,150,196 (70.19%)** across 2,962 matched placements.
The flare call uses the existing PS1 scratchpad stack helper; it and the
linked-light call bind to already matched functions in the same module.
Four compiler fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 86

The OBJ_TGT fall helper `[+0x720, +0x850)` adds 304 exact US overlay
bytes for **806,972 / 1,150,196 (70.16%)** across 2,961 matched placements.
Both references to the existing MAIN effect vector and the MAIN BSS tick
load are verified. No alignment, data, regional, or SDK credit was added.

## December 10 matching round 85

The OBJ_TGT destruction handler `[+0x850, +0xC14)` adds 964 exact US
overlay bytes for **806,668 / 1,150,196 (70.13%)** across 2,960 matched
placements. The [MIT-licensed SF2 source](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/b33ccf7970b4af413c9ed385bbb01de331a139ca/src/recovered/bnr_obj_tgt_damage.c)
was rebuilt against SF3's own packed bytes, ingress, and MAIN references.
Twelve compiler fill bytes are excluded. The call to `rand` does not add
SDK credit, and the separate dispatcher remains uncredited.

## December 10 matching round 84

The OBJ_PARA motion reset `[+0x1D4, +0x25C)` and OBJ_VEH fire sound
teardown `[+0x25F4, +0x265C)` add 240 exact overlay bytes for
**805,704 / 1,150,196 (70.05%)** across 2,959 matched placements.
Both local calls are checked; the motion reset also verifies the
address of the existing MAIN BSS counter-callback list. Sixteen
compiler fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 83

The OBJ_PARA detail reset `[+0x25C, +0x2A8)` and OBJ_VEH fire disable
helper `[+0x24D8, +0x258C)` add 256 exact overlay bytes for
**805,464 / 1,150,196 (70.03%)** across 2,957 matched placements.
Both use checked relative calls to already-matched functions in their
own modules. Sixteen compiler fill bytes are excluded. No new data,
regional, or SDK credit.

## December 10 matching round 82

The OBJ_LIT linked-light loop matches `[+0x9A4, +0xA94)`, adding
240 overlay bytes for **805,208 / 1,150,196 (70.01%)** across 2,955
matched placements. The verified dispatcher call at `+0x264` reaches
the helper. It walks the linked object IDs and updates each admitted
model's state, clearing the timer when enabled. Both native loads of
`gameObjectsInfo` and the load of `gGobjArray` are checked. No new
data, regional, or SDK credit.

## December 10 matching round 81

The OBJ_LIT flare helper matches `[+0xA94, +0xAFC)`, adding 104
overlay bytes for **804,968 / 1,150,196 (69.99%)** across 2,954
matched placements. The verified dispatcher call at `+0x234` reaches
the helper, which selects the flare size from the object flag and light
kind. Eight compiler fill bytes are excluded. No new data, regional,
or SDK credit.

## December 10 matching round 80

The OBJ_GLSS damage model selector matches `[+0x7AC, +0x844)`, adding
152 overlay bytes for **804,864 / 1,150,196 (69.98%)** across 2,953
matched placements. The verified dispatcher call at `+0x474` reaches
the helper. It uses one-third and two-thirds damage thresholds and
changes the model only when the selected state differs. Eight compiler
fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 79

The OBJ_SNOW group creator matches `[+0x674, +0x74C)`, adding 216
overlay bytes for **804,712 / 1,150,196 (69.96%)** across 2,952
matched placements. The verified dispatcher call at `+0x244` reaches
the helper. It prepares the emitter at the player's position and
starts the group through a checked `bal` to the already-matched snow
initializer. The assembler binds that named call to the same module
at both synthetic load bases. Eight compiler fill bytes are excluded.
No new data, regional, or SDK credit.

## December 10 matching round 78

The OBJ_GLSS detail helper matches `[+0x4B4, +0x534)`, adding 128
overlay bytes for **804,496 / 1,150,196 (69.94%)** across 2,951
matched placements. The verified dispatcher call at `+0x404` reaches
the helper. It updates the glass state for message 41 or chooses
between setting the object's detail flag and showing the model's
detail definition. No new data, regional, or SDK credit.

## December 10 matching round 77

The OBJ_VEH fire cleanup matches `[+0x28C8, +0x2924)`, adding
92 overlay bytes for **804,368 / 1,150,196 (69.93%)** across 2,950
matched placements. The verified dispatcher call at `+0x55C` reaches
the helper. It checks the signed fire field in the `gameObjectsInfo`
record and calls `ParticleFireHide` with the low 12 bits of the object
ID. No new data, regional, or SDK credit.

## December 10 matching round 76

The OBJ_PARA route reader matches `[+0x2394, +0x2430)`, adding
156 overlay bytes for **804,276 / 1,150,196 (69.93%)** across 2,949
matched placements. The verified native route reaches the call from
`+0x2760`; calls at `+0x2774` and `+0x28D8` also reach the reader. It
copies three signed coordinates from either route layout. Four compiler
fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 75

The OBJ_PARA route successor matches `[+0x2430, +0x248C)`, adding
92 overlay bytes for **804,120 / 1,150,196 (69.91%)** across 2,948
matched placements. The verified native route reaches the final call
at `+0x273C`. The helper advances a sequential route or reads a signed
successor from the alternate route layout. Four compiler fill bytes
are excluded. No new data, regional, or SDK credit.

## December 10 matching round 74

The OBJ_TGT display restore `[+0x5E4, +0x650)` and OBJ_VEH fire
position helper `[+0x2260, +0x22A4)` add 176 exact overlay bytes for
**804,028 / 1,150,196 (69.90%)** across 2,947 matched placements.
Both use opt-in PC-relative handling of compiler-local jumps, following
the SF2 BNR assembler approach. Fourteen target and eight vehicle copies
count once per body; sixteen compiler fill bytes are excluded. No new
data, regional, or SDK credit.

## December 10 matching round 73

Three OBJ_VEH part callbacks match `[+0xD88, +0xE28)`, adding
160 overlay bytes for **803,852 / 1,150,196 (69.89%)** across 2,945
matched placements. Two S7-relative registration sites pass the mode
predicate and part actions to `ObjectHierarchialPartsProcessing`, whose
native indirect calls are verified. Eight identical packed copies count
once; sixteen compiler fill bytes are excluded. No new data, regional,
or SDK credit.

## December 10 matching round 72

The OBJ_VEH contact gate matches `[+0x2924, +0x29A4)`, adding
128 overlay bytes for **803,692 / 1,150,196 (69.87%)** across 2,942
matched placements. The native call from `+0x654` reaches the helper,
which checks the moving-object kill gate and updates the player flags
before destroying the contacted object. Eight identical packed copies
count once. No new data, regional, or SDK credit.

## December 10 matching round 71

The OBJ_VEH proximity-message check matches `[+0x29A4, +0x2A6C)`,
adding 200 overlay bytes for **803,564 / 1,150,196 (69.86%)** across
2,941 matched placements. The native route reaches the helper at
`+0x2B10`, with a second player call at `+0x2B34`. It posts message 12
when the player is alive, within range, and the MAIN BSS fire flag is
clear. Eight identical packed copies count once; eight compiler fill
bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 70

The OBJ_BEAM flare helper matches `[+0x13C, +0x1C4)`, adding
136 overlay bytes for **803,364 / 1,150,196 (69.85%)** across 2,940
matched placements. The native call from `+0x78` reaches the helper,
which chooses flare size and occlusion from the linked source type.
Eleven identical packed copies count once; eight compiler fill bytes
are excluded. No new data, regional, or SDK credit.

## December 10 matching round 69

The OBJ_SNOW particle initializer matches `[+0x5C0, +0x674)`, adding
180 overlay bytes for **803,228 / 1,150,196 (69.83%)** across 2,939
matched placements. The native call from `+0x720` reaches the helper.
It copies the packed S7-relative direction vector and sets the MAIN BSS
radius with a halfword store. Twelve compiler fill bytes are excluded.
No new data, regional, or SDK credit.

## December 10 matching round 68

The OBJ_GLSS linked-object helper matches `[+0x844, +0x8D0)`, adding
140 overlay bytes for **803,048 / 1,150,196 (69.82%)** across 2,938
matched placements. The native call from `+0x414` reaches the helper,
which destroys a linked object only when its type is 64. Seventeen
identical packed copies count once; four compiler fill bytes are excluded.
No new data, regional, or SDK credit.

## December 10 matching round 67

The OBJ_SNOW particle cleanup matches `[+0x74C, +0x78C)`, adding
64 overlay bytes for **802,908 / 1,150,196 (69.81%)** across 2,937
matched placements. The native call from `+0xF8` reaches the helper.
The verifier checks the MAIN BSS word load, word store, and byte store
by opcode and address, without awarding any BSS credit. No new data,
regional, or SDK credit.

## December 10 matching round 66

The OBJ_VEH proximity helper matches `[+0xEDC, +0xF7C)`, adding
160 overlay bytes for **802,844 / 1,150,196 (69.80%)** across 2,936
matched placements. Two native calls reach the helper, which destroys
a still-live vehicle when its fuzzy distance is at most 640.
Eight identical packed copies count once. No new data, regional,
or SDK credit.

## December 10 matching round 65

The OBJ_DORP song transition matches `[+0xCE8, +0xDC0)`, adding
216 overlay bytes for **802,684 / 1,150,196 (69.79%)** across 2,935
matched placements. The native call from `+0xB70` reaches the helper,
which posts the transition, conditionally clears the detail flag,
stops song 1, and starts song 2. Eight identical packed copies count
once. No new data, regional, or SDK credit.

## December 10 matching round 64

The OBJ_DOOR song transition matches `[+0xB48, +0xBF8)`, adding
176 overlay bytes for **802,468 / 1,150,196 (69.77%)** across 2,934
matched placements. The native call from `+0x910` reaches the helper,
which posts the transition, stops song 1, and starts song 2.
Eight identical packed copies count once. No new data, regional,
or SDK credit.

## December 10 matching round 63

The OBJ_DORP song initializer matches `[+0xC38, +0xCE8)`, adding
176 overlay bytes for **802,292 / 1,150,196 (69.75%)** across 2,933
matched placements. The native call from `+0x5A8` reaches the helper,
which sets a conditional detail flag and starts the first two songs.
Eight identical packed copies count once. No new data, regional,
or SDK credit.

## December 10 matching round 62

Two adjacent OBJ_LIT mode filters match `[+0x7D0, +0x818)`, adding
72 overlay bytes for **802,116 / 1,150,196 (69.74%)** across 2,932
matched placements. The primary predicate excludes 99, 57, and 62;
the secondary excludes 53, 59, and 60. Seven native calls bind the
two leaves. Thirty-three identical packed copies count once; eight
compiler fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 61

`SF3ObjVehStopLoop` matches OBJ_VEH `[+0x15F0, +0x16A8)`, adding
184 overlay bytes for **802,044 / 1,150,196 (69.73%)** across 2,930
matched placements. The verified timer registrar passes `S7 + 0x15F0`.
The callback looks up the vehicle song and stops it only if it loops.
The matcher verifies the initialized `gameObjectsInfo` pointer load
and the indexed `mSndBankList` load from MAIN BSS. Eight identical packed
copies count once; no MAIN data, regional, SDK, or compiler fill credit.

## December 10 matching round 60

`SF3ObjTgtHideFire` matches OBJ_TGT `[+0xD60, +0xDB4)`, adding 84
overlay bytes for **801,860 / 1,150,196 (69.72%)** across 2,929 matched
placements. The native caller is at `+0x294`. The helper clears the fire
flag, hides the particle effect, and stops its looping sound; the matcher
verifies the initialized MAIN sound-block address `0x80116CD0` and its
first native word. Fourteen identical packed copies count once. Twelve
compiler fill bytes are excluded; no new data, regional, or SDK credit.

## December 10 matching round 59

`SF3ObjVehHideCallback` matches OBJ_VEH `[+0x13C8, +0x1410)`, adding
72 overlay bytes for **801,776 / 1,150,196 (69.71%)** across 2,928 matched
placements. The matcher verifies that the reachable native registrar
passes `S7 + 0x13C8` to `SysExeTickQueueTimer`. The callback clears
flag mask `0x20` and posts message 16. Eight identical packed copies
count once; eight compiler fill bytes and all data and SDK credit are
excluded from this change. Regional reports remain unchanged.

## December 10 matching round 58

`SF3ObjVehHideAndQueue` matches OBJ_VEH `[+0x1410, +0x147C)`, adding
108 overlay bytes for **801,704 / 1,150,196 (69.70%)** across 2,927
matched placements. Native callers at `+0x9B8` and `+0x15B8` bind the
display change, message 23, and timer registration. Eight identical
packed copies count once. The S7-relative callback at `+0x13C8` and
four compiler fill bytes are excluded; no new data, regional, or SDK credit.

## December 10 matching round 57

`SF3ObjIntrPostUse` matches OBJ_INTR `[+0x140C, +0x148C)`, adding
128 overlay bytes for **801,596 / 1,150,196 (69.69%)** across 2,926
matched placements. Native callers at `+0x10E0` and `+0x1104` bind this
use-string and flag check before message 17. Twenty-nine identical
packed copies count once; no new data, regional, or SDK credit.

## December 10 matching round 56

`SF3ObjElevStartSongs` matches OBJ_ELEV `[+0x90C, +0x990)`, adding
132 overlay bytes for **801,468 / 1,150,196 (69.68%)** across 2,925
matched placements. The verified relative call chain reaches the helper
via `+0x344`, `+0x844`, and `+0x8C4`. Twelve compiler fill bytes are
excluded. No new data, regional, or SDK credit.

## December 10 matching round 55

`SF3ObjTgtShowFire` matches OBJ_TGT `[+0xCF0, +0xD60)`, adding 112
overlay bytes for **801,336 / 1,150,196 (69.67%)** across 2,924
matched placements. Native callers at `+0x174` and `+0x4C4` bind this
flag-gated fire effect. Fourteen identical packed copies count once;
no new data, regional, or SDK credit.

## December 10 matching round 54

`SF3ObjElevChangeSong` matches OBJ_ELEV `[+0x990, +0xA0C)`, adding
124 overlay bytes for **801,224 / 1,150,196 (69.66%)** across 2,923
matched placements. The native route calls this helper at `+0x720`;
it stops song 41 and plays song 42 with the supplied source. The three
identical packed placements count once. Four compiler fill bytes are
excluded; no new data, regional, or SDK credit.

## December 10 matching round 53

Two adjacent OBJ_ELEV helpers match `[+0x748, +0x7F8)`, adding 176
overlay bytes for **801,100 / 1,150,196 (69.65%)** across 2,922 matched
placements. They post messages 36 and 35 and clear or set flag mask
`0x2`, respectively. The module occurs in three identical packed
placements and the code counts once. No new data, regional, or SDK credit.

## December 10 matching round 52

Two OBJ_VEH helpers add 164 overlay bytes for
**800,924 / 1,150,196 (69.63%)** across 2,920 matched placements.
`SF3ObjVehSetDisplayMode` `[+0xC84, +0xCD8)` updates a flag nibble and
conditionally shows animation detail. `SF3ObjVehStartSoundCheck`
`[+0x16A8, +0x16F8)` registers a timer with the module-relative callback
at `S7 + 0x15F0`. The callback and twelve compiler fill bytes are excluded.
Both bodies count once across eight packed placements; no new data,
regional, or SDK credit.

## December 10 matching round 51

`SF3ObjVehReadMode` matches OBJ_VEH `[+0x221C, +0x2260)`, adding 68
overlay bytes for **800,760 / 1,150,196 (69.62%)** across 2,918 matched
placements. Native `bal` calls at `+0x22FC` and `+0x2504` bind this
flag-nibble reader. The body counts once across all eight identical
FOG/FOG2 placements. Neither the twelve compiler fill bytes nor any data,
regional, or SDK bytes receive new credit.

## December 10 matching round 50

`SF3ObjParaUpdateMode` matches `[+0x2A8, +0x2D4)` in OBJ_PARA, adding
44 overlay bytes for **800,692 / 1,150,196 (69.61%)** across 2,917 matched
placements. The relative call at `+0x28C` binds the helper. It preserves
the high flag bit while updating mode and looks up a word in MAIN at
`0x80116D10`. The native instructions and first table word bind the
address, not the table length. No new data, regional, or SDK credit.

## December 10 matching round 49

`SF3ObjParaClearMainWords` matches `[+0x1BC, +0x1D4)` in OBJ_PARA,
adding 24 overlay bytes for **800,648 / 1,150,196 (69.61%)** across
2,916 matched placements. The native `bal` at `+0x2378` binds the helper.
The two absolute stores clear words in MAIN BSS, not BNR data. Both
words and eight compiler fill bytes remain outside the credit.

## December 10 matching round 48

Four OBJ_PARA helpers add 272 overlay bytes for
**800,624 / 1,150,196 (69.61%)** across 2,915 matched placements.
The transform at `[+0x2114, +0x21C0)` reads its 16-byte template at
`S7 + 0x2AA8`; the native MAIN dispatcher sets `S7` to the BNR base.
The three contiguous leaves at `[+0x2A14, +0x2A78)` copy a link vector,
read link field `+0x124`, and compare two signed link fields. Their
names are descriptive. The template and compiler fill are not credited,
and data, regional and SDK totals are unchanged.

## December 10 matching round 47

`SF3ObjParaDetach` matches OBJ_PARA `[+0x2048, +0x2114)`, adding 204
overlay bytes for **800,352 / 1,150,196 (69.58%)** across 2,911 matched
placements. The packed module comes from AFRICA1's DLF.RFF and its
relative call at `+0x228C` binds the helper. The SF3 sound ID is 68.
Both synthetic linker bases reproduce the same bytes; neither is a
retail load address. The surrounding code and four compiler fill bytes
remain uncredited. No new data, regional, or SDK credit.

## December 10 matching round 46

`iTextConvertCharToSprite` matches `[0x800AB6CC, 0x800AB858)`, adding
396 MAIN bytes for **800,148 / 1,150,196 (69.57%)** across 2,910 matched
placements. Native callers at `0x800A9310` and `0x800AAF00` bind the entry.
The published SF2 implementation at `867cb724` also rebuilds the distinct
US jump table at `0x8010DCD8` after binding SF3's own table and font data.
The 360-byte jump table is already owned within `jtbl_8010DA98`, and four
compiler fill bytes are excluded. No new data, regional, or SDK credit.

## December 10 matching round 45

`SF3FOG_Arena1ClaimResult` matches ARENA1 `[+0xCA4, +0xD30)`, adding
140 bytes for **799,752 / 1,150,196 (69.53%)** across 2,909 matched
placements. Native MAIN `0x8003BCB4` calls the entry and consumes its byte
result. The first object claims the result screen, sets mode 12, and
registers the native `+0x7D8` callback; later calls check the same owner.
The label is descriptive. Four compiler fill bytes and both surrounding
ARENA1 gaps remain uncredited. No regional or SDK credit changes.

## December 10 matching round 44

`iInterfaceThreatSetLevel` matches `[0x80059DF8, 0x80059FDC)`, adding
484 MAIN bytes for **799,612 / 1,150,196 (69.52%)** across 2,908 matched
placements. Native `iInterfaceUpdateRadar` calls the entry at `0x8005ACA8`.
The helper classifies targets for either player, clamps their threat level,
and fades the radar color. The volatile pointer read preserves the native
reload at `0x80059ED8` instead of reusing the pointer from the target ID
checks. Twelve compiler fill bytes are excluded; the 864-byte successor
`iInterfaceThreatSetPosition` remains unmatched. No regional or SDK credit changes.

## December 10 matching round 43

`PushScriptState` matches `[0x800B5C5C, 0x800B5CB4)`, adding 88 MAIN bytes
for **799,128 / 1,150,196 (69.48%)** across 2,907 matched placements.
`iScriptEvent` calls the entry at `0x800B68C0`; its updated typed call also
rebuilds exactly. The callee stacks the previous script and event and
preserves the current event when the incoming low halfword is 11.
Ordinary C swapped the registers holding the two array offsets; a
matching-only empty constraint preserves the native assignment. Eight
compiler fill bytes at `PopScriptState` are excluded, and the preceding
364-byte gap remains unmatched. No regional or SDK credit changes.

## December 10 matching round 42

The US report restores `ssVarSetInfo` at `[0x800B26D4, 0x800B27E0)`,
adding 268 MAIN bytes for **799,040 / 1,150,196 (69.47%)** across 2,906
matched placements. Native `ssCmdArray` slot 254 (`0x80118348`) points to
the entry. The instruction writes player, position, or level state into
the selected script's variable slot. The project-authored C from `61ac9b3`
rebuilds exactly under PSX GCC 2.7.2. Its empty matching-only register
barrier keeps GCC from filling two native NOP delay slots with the next
selector constants. The four trailing compiler fill bytes are excluded:
`ssLevelDisableNPCs` begins at `0x800B27E0` and retains its own lease.
No regional or SDK credit changes.

## December 10 matching round 41

The US report restores `StallFadeCallback` at `[0x8002C1D4, 0x8002C22C)`,
adding 88 MAIN bytes for **798,772 / 1,150,196 (69.45%)** across 2,905 matched
placements. The project-authored C from `41e880d` rebuilds exactly with CDK
and `-G16`. Native `SysStall` materializes the callback in `A1` at
`0x8002C28C/0x8002C290` and registers it at `0x8002C294`. The callback marks
the stall faded and clears infrared mode when the camera flag requests it.
The eight zero bytes at the end of the compiler section are unowned
alignment padding; the next retail function, `SysStall`, remains unchanged.
No regional or SDK credit changes.

## December 10 matching round 40

The US report adds one 148-byte MAIN function, reaching
**798,684 / 1,150,196 code bytes (69.44%)** across 2,904 matched placements.
`iInterfaceAddMessageWindow` matches `[0x800637DC, 0x80063870)` under PSX.
Native `InterfaceMessage` calls the complete entry at `0x800638AC`. The
helper centers a 210-by-60 window, adjusts its height offset when its left
edge would fall outside the interface, binds the existing background packet
and records the window handle. The 12 compiler pad bytes and the existing
caller, callees, data and SDK ledgers receive no new credit.

The ARENA1 hint cleanup, ARENA1 spawn selector and MAIN `PushScriptState`
drafts remain uncredited. The latest SF1 weapon-strip step has no qualifying
SF3 twin: the native next/previous pair is already owned by `WeaponSelect`
and lacks the SF1 strip geometry.

## December 10 matching round 39

The US report adds one 380-byte MAIN function, reaching
**798,536 / 1,150,196 code bytes (69.43%)** across 2,903 matched placements.
`ssNearestChainObjectUpdate` matches `[0x800B5924, 0x800B5AA0)` under PSX.
The owned wrapper calls it at `0x800B5AB0`, and the retail command table
contains the entry pointer at `0x80118038`. Its descriptive name is
authored, not MAP-attested. Starting the 76-byte record stride before
the distance comparison reproduces the remaining branch delay slot
without assembly. The adjacent matches and data and SDK ledgers are
unchanged; four compiler padding bytes receive no credit.

## December 10 matching round 38

The US report adds one 228-byte ARENA1 callback, reaching
**798,156 / 1,150,196 code bytes (69.39%)** across 2,902 matched placements.
`SF3FOG_Arena1Done` matches `+0x434..+0x518` under the existing PSX profile.
Both native callback-address loads bind the same complete body. The
`GameSysEOL` call's zero argument is corroborated by a separate MAIN caller;
the recovered MAIN function and all data and SDK ledgers are unchanged.

The adjacent AFRICA2 chain callback at `+0x604..+0x774` remains uncredited:
ordinary C is 356 bytes under CDK or 360 under PSX versus 368 native. The
current mismatch is in the index's saved register and conditional tick
update, not its pointer entry or whole-body boundaries.

## December 10 matching round 37

The US report adds one 116-byte AFRICA2 function, reaching
**797,928 / 1,150,196 code bytes (69.37%)** across 2,901 matched placements.
`SF3FOG_Africa2Smoke` matches `+0x774..+0x7E8` with the existing CDK profile.
Two native calls reach its entry. The verifier distinguishes the MAIN
direction and local shake address materializations from the existing tail
word store and two MAIN calls. Scope, data credit, SDK credit and regional
source digests are unchanged.

SF2 `dfb1600be1b3f1768e3a67c7651a8daf422a3e94` withdrew game-C credit for
MOVIE `_clr_card_event`. The SF3 body independently verifies at
`+0x34F0..+0x35F8` with eight `TestEvent` calls and is already owned by
`LIBMCRD.LIB:BIOS`; no SF3 ownership change was needed.

## December 10 matching round 36

The US report adds one 280-byte JUNGLE3 function, reaching
**797,812 / 1,150,196 code bytes (69.36%)** across 2,900 matched placements.
`SF3FOG_Jungle3Destroyed` matches the entire callback at `+0xB04..+0xC1C`.
The installer passes this exact entry to `DamageSetDestroyedCallback`.
The existing CDK compiler reproduces the local coordinate copies and keeps
the first point's address live across the native distance call. Whole callee
references, MAIN data, sector scope and alignment padding receive no credit.

SF1 `399a09366b311650cad5ddd627dc6fdd6f7e745c` adds an interface step and
a guarded child flag clear. The SF3 step-shaped hits in MAIN, MENU and MENU2
are already owned; the child-flag signature produced no qualifying hit.
SF2 remained at `9644fc6e4a6be952ee201645ed2ca7f2d48e69fa`.

## December 10 matching round 35

The US report adds one 56-byte JUNGLE3 function, reaching
**797,532 / 1,150,196 code bytes (69.34%)** across 2,899 matched placements.
Pinned INIT slot 2 points at the full installer at `+0xD9C..+0xDD4` in
JUNGLE3. `LevelSpecificInit` calls it through the indexed table. The installer
sets the object-event callback in the existing MAIN BSS slot and registers a
separate destroyed callback; the PSX profile matches all 56 bytes. No credit
is added for the destroyed callback, the BSS slot, or compiler padding.
The next JUNGLE3 candidate is the referenced 280-byte destroyed callback at
`+0xB04..+0xC1C`. SF1 and SF2 did not advance from the round 34 review.

## December 10 matching round 34

The US report adds 236 game-code bytes: **797,476 / 1,150,196 (69.33%)**
across 2,898 placements. Data, SDK credit and regional ledgers are unchanged.

`SF3FOG_Jungle3ObjectEvent` matches the entire retail JUNGLE3 callback at
`+0xCB0..+0xD9C` using the existing PSX compiler profile. The native installer
materializes the callback entry at `+0xDA0/+0xDA4`; no direct edge enters its
interior. Unlike the earlier CDK draft, the PSX build reproduces both hook
address loads and the native setup-call delay slot. Its four zero alignment
bytes are not credited. The verifier checks address-only same-module code
references separately from direct calls. The installer remains uncredited.

SF1 `cb284f3027c619626331eb4db2db258522e430e9` adds a 12-byte particle
setter. Its GP-relative byte-store and return sequence occurs in SF3 as the
tail of the already-owned 32-byte `ParticleTaserSetTarget`, which also handles
negative targets. No new standalone SF3 match was admitted. SF2 remained at
`9644fc6e4a6be952ee201645ed2ca7f2d48e69fa`.

## December 10 matching round 33

The US report adds 968 code bytes: **797,240 / 1,150,196 (69.31%)** across
2,897 placements. Code and data denominators and regional ledgers are unchanged.

TITLE2 `Title2Function_00C9C` matches the entire separate mode-8 window reveal
at `+0xC9C..+0x1064`. The dispatcher calls it at `+0x180C`; no other direct
edge enters the routine. It builds 27 border pieces, updates their packet
positions, and builds the grid and initial interface lines. The existing
PSX recipe emits 976 bytes of `.text`, including eight unowned zero padding
bytes. The retail target came from the round-32 target ELFs, whose TITLE2
placements reconstruct the full file to its pinned retail SHA-256. The
objdiff report reuses unchanged units from the verified round-32 baseline.

The peer check reached SF1 `f37d5f2fdcdaed46deca7e14ac7c7d88810fdf8d` and SF2
`9644fc6e4a6be952ee201645ed2ca7f2d48e69fa`. SF1's `SysPostMessage` already
has authored SF3 coverage at `0x8002B608`. SF2's new MOVIE reset sequence
corresponds to SF3 `+0x183C..+0x18B8` inside the verified original LIBPRESS span,
so no C credit is added. GARAGE is not in the SF3 module scope; no shared
routine ownership was established from the new SF2 GARAGE matches.

## December 10 matching round 32

The verified US report is **796,272 / 1,150,196 code bytes (69.23%)** across
2,896 placements, a gain of 1,024 bytes from `bfd9d1b2`. Data totals and all
global denominators remain unchanged.

TITLE2 `Title2Function_009B8` now matches the complete 740-byte window-reveal
routine at `+0x9B8..+0xC9C`. The older 1,708-byte target-only interval contains
two independent functions: a separate dispatcher call targets the following
968-byte routine at `+0xC9C`, which remains uncredited. This admission follows
the first routine's complete return boundary. The dispatcher establishes its
`uint8_t (uint8_t start, int32_t step)` contract. The source builds border/grid
packets and invokes existing interface animation APIs, preserving the mutable
line cursor across setup phases. The existing PSX recipe emits only 752-byte
`.text`: 740 exact function bytes and 12 explicitly unowned zero padding bytes.
The parent rebuilt it and verified the complete TITLE2 ledger: 107 functions /
37,204 bytes. No original SF3 name or independent data credit is claimed.

Original SDK `MemCardStart` adds 112 MOVIE bytes at `+0x18F0`; its complete
private VSync callback adds 172 bytes at `+0x2ED0`. Both match pinned original
LIBMCRD source sections and all 16 new relocation operands. The new private
span rule requires a complete retained original caller, consecutive original
HI/LO callback references, canonical VSync registration and literal slot 7.
It also checks original and retail frame/return boundaries, complete structural
reachability and outside direct interior references. Original jumps are resolved
from original relocation expressions. A named original export's JAL establishes
the next private leaf's entry; that leaf earns no credit. Unknown or escaping
control flow, clipped/interior spans and unsupported expressions reject.
Existing complete-prefix/whole-section rules remain unchanged. See [SDK proof
details](SDK.md#memory-card-sdk-objects-in-movie).

MOVIE SDK coverage is now 4,428 bytes across 41 spans, with 423 verified
relocation operands. Global SDK tracking is 99,852 / 105,692 bytes. There is
no new data credit or global denominator expansion. All 110 Linux unit tests,
including 43 SDK tests, pass. Independent reviews passed for the SDK closure
and TITLE2 source, including original/native boundaries, API contracts,
allocated sections and library classification. The full original-library audit
reports zero errors across 2,586 game-source placements. Scope/padding and
all five unchanged regional reports pass. Existing MAIN source rows, headers
and compiler recipes are unchanged from the preceding verified checkpoint.

The substantial MAIN `ParticleUpdateTaser` reconstruction remains uncredited.
Its best complete draft has the correct 2,712-byte body size and 208-byte frame,
but 18 instruction words differ in endpoint interpolation/amplitude setup.
Depth, color, particle-loop and final-hit phases align. The sole allocated
section is 2,720-byte `.text`, including eight unowned zero alignment bytes.
The full 678-instruction native CFG, callback-table entry and neighboring
boundaries were rechecked. Main worker evidence is preserved under
`D:/Claude/SF3/agents/codex-aim-round26/local/ROUND32-PARTICLE-UPDATE-TASER-HOLD.md`
and `local/particle-update-taser-hold-proof.json`; no tracked source was admitted.
The parent also held natural control-flow and existing-CDK retries of
`ssVarSetInfo`; code size alone did not establish a match. Private notes:
`local/var-info-round32/HOLD.md`. No register forcing, assembly, barriers,
added compiler options or dummy operations were used in these attempts.

The larger TITLE2 match-setup input handler at `+0x5CC4..+0x6688` remains
nonmatching. Its 740-byte window setup sibling is the only new C admission.
Overlay worker `local/ROUND32-HOLDS.md` records the 2,500-byte input draft and
the separate 968-byte window routine. Earlier MAIN/overlay holds remain open.

Post-round committed peer checks reached SF1
`4fdf0ee921508db1aa86eb96795f751aede296e9` and SF2
`fa847368daf8e289cca72ee84f857a74c19a00b2`. SF1's new fire constructor role
is already covered by `ParticleFireShow` at `0x80072DF4` (924 bytes), with SF3
path, scale and tint differences. The new SF2 map-availability role is already
covered in MENU `+0x6618` and MENU2 `+0x6268`; SF3 adds the level-limit guard.
SF2's new movie event poll is already covered as the original SDK
`LIBMCRD/BIOS::_clr_card_event`, 264 bytes at MOVIE `+0x34F0`; its volatile
C draft is not imported or credited again. The mission callback additions
require native ownership review before any import. No prototype-only or
similarity-only source was admitted. Continued peer triage is recorded in the
private lead notes.

## December 10 matching round 31

The verified US report is **795,248 / 1,150,196 code bytes (69.14%)** across
2,893 placements, a gain of 1,408 code bytes from `512b52e8`. Reconstructed
data also gains 384 bytes: MAIN plus scripts now match 239,382 / 239,684 bytes,
or 262,746 / 263,048 including overlay data. All denominators remain fixed.

TITLE2 `iTitleJoystick` now matches all 1,344 retail bytes at
`+0x8E18..+0x9358`. The existing TITLE handler supplied shared controller
repeat and unaligned bit-array idioms; SF2 MAP order confirms the name.
SF3's mode-15 controls, two unlock chords and multiplayer routing follow its
own native body. Buttons are loaded as 16 bits and retained for 32-bit
comparisons/history. The sole allocated `.text` is exactly 1,344 bytes, with
no padding, data or extra exports. The actual frame dispatcher calls its
entry at `+0x95E0`; no outside branch, jump or interior call enters the body.
The preceding routine ends at `+0x8E18`, and the next owned routine begins
at `+0x9358`. Callee contracts were reviewed separately. The controller-read
declaration now agrees with the recovered MAIN return and port types; this
cleanup leaves the emitted bytes unchanged. Parent canonical compilation and
the complete TITLE2 ledger verify 106 functions / 36,464 bytes.

The complete original `LIBMCRD::MemCardStop` export adds 64 MOVIE SDK bytes
at `+0x1960..+0x19A0`. Its four new relocation operands bind the original BSS,
MAIN `VSyncCallbacks` and the registered original MOVIE `_card_stop` export.
It needs no omitted read-only or initialized-data section. All 39 SDK spans,
4,144 bytes and 407 retained operands verify against pinned original objects.
Global SDK tracking is 99,568 / 105,408 bytes. No SDK data credit or global
denominator expansion was added. Larger memory-card exports remain held when
their referenced read-only data or private callback closure is unproven.

The 384-byte `_nrm_dat` table at MAIN `0x800C1184..0x800C1304` now has a
complete C definition. All 192 halfwords independently satisfy
`floor(32768 / sqrt(n))`, for `n=64..255`, and match the actual SF2 prototype
table. Native `LOSVectorNormal` indexing and both neighboring boundaries
confirm its role and full extent. The canonical ELF contains only the exact
384-byte read-only object. The data loader admits text data only when its
symbol, address, size and fingerprint cover a complete existing named
initialized-data exclusion; duplicate named exclusions reject. The source is
tracked under `main_text_data`, with code and data denominators unchanged.
Runtime reservations and unowned alignment gaps receive no new credit.
The complete source-data ledger verifies 1,380 objects / 93,466 bytes.
See [data reconstruction details](DATA.md#normalization-table-embedded-in-text).

All 102 Linux unit tests passed. Independent SDK, TITLE2 and normalization-table
reviews passed; the parent verified the actual original SDK bytes and every
retained affected overlay/data artifact. Scope and padding checks pass, as do
all five unchanged regional reports. New US source rows are not added to the
regional discovery ledgers by this round. The full original-library audit
reports zero errors across 2,585 game-source placements. US report generation,
ByteMatch readiness and rebuilt report verification passed. The final eight
data tests were rerun on Linux after duplicate-exclusion hardening.

Post-round peer review reached SF1
`c03011f71089b8a88b38231a2f4cc5df55e053b4` and SF2
`1f7645cfdc502608123348f1f62f96b3a0637fed`. New SF1 electronic destruction
and aiming-mode classification already correspond to owned SF3
`ObjectElectronicDestruction` and `sf_func_800A2684`; SF2's NPC selector and
object lighting also have existing SF3 coverage. The SF1 breakable-explosion
helper has no established standalone SF3 counterpart. No similarity-only
credit was added. The final SF1 advance contains regional verification of the
same aiming selector, with no additional recovered source body.

The nearest-chain update at `0x800B5924..0x800B5AA0` was held this round: its best
ordinary C draft has the correct 380-byte size but three instructions differ
in index normalization/multiplication scheduling. A full-width chain-word
alternative worsened the result and was rejected. The descriptive
`ssNearestChainObjectUpdate` name is an authored guess, absent from both maps.
MAIN worker `D:/Claude/SF3/agents/codex-aim-round26` preserves the evidence in
`local/ROUND31-NEAREST-CHAIN-HOLD.md`. The camera constructor
remains held at PSX 512 bytes or CDK 528 bytes versus native 524; its header
return-type follow-up remains open. Earlier overlay and MAIN holds remain.

The fresh MAIN `ssVarSetInfo` lead at `0x800B26D4..0x800B27E0` is also held.
Both SF2 MAPs and the existing script function table corroborate its name.
SF2 has an ordinary 136-byte counterpart; SF3 expands the selector handling.
The bounded SF3 draft remains 244 bytes versus native 268 because the compiler
shares two magnitude blocks and orders selectors differently. Standard absolute
value spelling did not resolve it. No source or byte credit was admitted.
Its command-table pointer at `0x80118348` lies inside the owned `ssCmdArray`.
The same MAIN worker preserves `local/ROUND31-VAR-INFO-HOLD.md` and
`local/round31-var-info-hold-proof.json` for the next attempt.

## December 10 matching round 30

The verified US report is **793,840 / 1,150,196 code bytes (69.02%)** across
2,891 placements, a gain of 1,252 bytes from published `ee4d7b76`.

`ObjectSetLightState` now matches the complete 852-byte MAIN body at
`0x80048684..0x800489D8`. Its source adapts SF1's committed ordinary C
counterpart (`b1815287`), with SF3's terrain-sector cache traversal, mask `0x12`,
light subtypes and single-player render-list animation refresh. SF2 MAP evidence
and the native SF3 blinking-light caller corroborate the role. The existing
compiler recipe reproduces the body without register forcing, assembly,
barriers or added flags. Its sole allocated section is 864-byte `.text`; the
12 unowned zero alignment bytes receive no credit. Independent native extent,
caller, internal-edge and predecessor/successor checks passed. The complete
MAIN source ledger verifies 1,963 functions and 535,116 bytes.

The original `LIBMCRD.LIB/LIBMCRD` exports `MemCardCallback` (20 bytes) and
`MemCardSync` (284 bytes) add 304 MOVIE SDK bytes at `+0x2B28..+0x2C58`.
All 16 retained operands resolve inside retained text or its 144-byte BSS
binding. Original `.rdata` (656 bytes) and `.data` (32 bytes) are source-only
unreferenced sections. The verifier checks their original identities and full
extents, forbids retail addresses or credit metadata on omissions, and walks
every retained relocation expression recursively. Referencing an omitted
section, or encountering an unknown expression, fails validation. Larger
exports requiring changed read-only data remain held. MOVIE SDK coverage is
4,080 bytes across 38 spans, with 403 verified relocation operands. Global SDK
tracking is 99,504 / 105,344 bytes; there is no new data credit or global scope
expansion. Independent SDK source-closure review passed.

Twelve independently identified empty retail callbacks add 96 code bytes across
TITLE, TITLE2, MENU and MENU2. Each follows a complete native return and has its
own original callback-table reference; none is a shared epilogue or padding.
The new scope alternative verifies original table pointers, both boundaries
and every scoped direct branch/jump/call into the entry or delay slot. It
establishes entry identity only; C signature/return-use contracts were reviewed
separately from original dispatchers. The ordinary repeated-body check remains.
See [the callback evidence](OVERLAY_EMPTY_CALLBACKS.md). TITLE2 `+0xB6DC`
reuses its existing source/export and gains an unused player formal. That
source rebuilds unchanged in all five regional versions; existing regional
reports and ledger fingerprints remain unchanged. New US entries have not
been added to regional discovery ledgers.

All 99 Linux unit tests pass, including 35 SDK tests and six new callback-entry
rejection tests. The parent rebuilt every changed US source, rechecked all
retained MAIN and affected overlay body fingerprints, and verified the complete
merged build ledgers. Scope and padding checks pass (1,675 explicitly unowned
pads and two pads inside native leases). The full original-library byte audit
reports zero errors across 2,584 game-source placements. The changed shared
TITLE2 source was independently checked against all five original regional
files, with both function fingerprints unchanged.

Post-round committed peer checks reviewed SF1
`7231af6c6b258123523d6d12030e9f354e37f51f` and SF2
`1c2b4e609c795426cd0abd59a20953d6a1be6db2`. Their frame dispatcher, save
callback, CAS initialization and targeting additions correspond to already
owned SF3 functions. SF1 screen clipping (732 bytes) remains an investigation
lead; no concrete retained SF3 counterpart was established and no credit was
added from similarity alone. Read committed peer objects rather than their
uncommitted worktree files. Independent MAIN, SDK and callback-entry reviews
passed, including native callback return-use contexts reviewed separately
from the entry-identity checker.

The parent camera constructor draft (`EGSCameraCreate`, native 524 bytes at
`0x80015DBC`) remains 512 nonmatching bytes and earns no credit. Its current
header declares a void result while native returns status; any future admission
must reconcile the canonical declaration and rebuild affected callers.
Private source/evidence: `local/camera-create/ROUND30-HOLD.md`. Worker-held
TITLE2 settings (780 bytes), INIT bounding-box pool (648 bytes), vehicle, radar,
threat, map, CAS and terrain-lighting drafts also remain uncredited.

## December 10 matching round 29

The verified US report is **792,588 / 1,150,196 code bytes (68.91%)** across
2,876 placements, a net gain of 1,584 bytes from published `c1b660d8`.

`iSaveCreateContinue` now matches all 1,388 MAIN bytes at `0x800AFFE4`.
The owned `SaveCreateContinue` wrapper registers this exact callback with
`EGSDisplayQueueInterrupt`; the SF2 prototype MAP corroborates its name.
The snapshot saves player/script state, seven objective words, countdown and
tick values, object/NPC/generator records, hotbox bits, weapons, VRAM and fog.
The existing inverse `SaveRestoreContinue` and SF1 timer work supplied field
and lifecycle context. The source follows SF3's own accesses and record limits.
The standard existing compiler recipe reproduces it without register forcing,
assembly, barriers or added options. Its sole allocated section is 1,392-byte
`.text`, comprising the complete native body and four declared unowned zero
alignment bytes. The following function retains ownership at `0x800B0550`.
The complete MAIN source ledger verifies 1,962 functions and 534,264 bytes.

The MENU initializer at `+0x3834` is now credited as the complete 36-byte
`MenuFunction_03834`. The old 16-byte `PlayerClearNoFallFlag` overlay row
began inside its conditional store tail at `+0x3848`. The actual mode-table
pointer targets `+0x3834`; its signed-byte sentinel check is preserved.
Replacing the suffix adds 20 net bytes. The separate MAIN function with that
old name remains unchanged. MENU2's full 36-byte counterpart was already
correct. All five regional MENU records were migrated, rebuilt against actual
retail bytes and included in regenerated reports. The obsolete store-only
source was removed after checking that no source manifest or regional ledger
still referenced it. The complete MENU ledger verifies 77 functions / 30,552 bytes.

Eight complete original `LIBCARD.LIB` objects add 176 MOVIE SDK bytes.
`CARD` resolves two calls through named exports in the same overlay; seven
16-byte BIOS API objects have explicitly checked zero relocation counts.
The verifier checks the targets' pinned original exports before returning
linked code. MOVIE SDK coverage is now 3,776 bytes across 36 spans, with
387 resolved relocation operands. Global SDK tracking is 99,200 / 105,040
bytes. These changes add no data credit or denominator expansion.

All 88 Linux tests passed, including 30 SDK tests. The 30 SDK tests were also
rerun successfully in the integrated checkout. Scope and alignment checks pass,
and the original-library audit reports zero errors across 2,571 game-source
placements. Independent reviews passed for the MAIN callback and SDK binding
changes. The other 13 tiny overlay credits start after complete native returns;
the bounded review found no further guarded suffix. Missing incoming references
alone were not treated as evidence of invalid ownership.

US report generation, ByteMatch readiness and rebuilt verification passed.
All five regional reports were regenerated and verified in the active checkout.
Their unchanged MAIN ledgers were rechecked from the previously verified source
artifacts, with every retained body fingerprint and original retail comparison
validated. Overlay sources were rebuilt. The restored Linux build workspace is
`/home/zachminton/sf3-codex-round29-build`; the earlier temporary directory was
gone. Export/import checked 2,111 matching source and recipe inputs. Mirror use
requires synchronizing current source, manifests and deletions first.

The post-round peer checks reviewed SF1
`b1815287fcb8aeef9b51da62c2b6f74c030e9364` and SF2
`d83b44b5b1024946b5977fba9a09fabf958e2376`. Their new bodies correspond to
existing SF3 shadow initialization, weapon tables, scrim setup, joystick turning
and glass-ceiling particles. No new complete source twin was established.
SF2 MAP evidence supports naming existing INIT `InitFunction_0F6EC` as
`ShadowInit`; this remains a naming and source-fidelity follow-up.

`VEHICLEObjInit` at INIT `+0x96BC` remains held at the correct 596-byte size
with 26 differing instruction words. The parent HUD threat-position draft also
remains uncredited, with differing constant allocation and frame layout.
Earlier radar, threat-level, terrain-lighting, map and CAS initializer holds remain.

The next bounded MAIN lead is `ObjectSetLightState` at `0x80048684`, 852 bytes,
between owned `ObjectGlassForceShatter` and `ObjectSetSectorLighting`.
`ObjectBlinkingLightUpdateForShow` calls its entry at `0x80048BD8`.
SF1's committed ordinary C counterpart is 692 bytes. SF3 adds cached terrain
sector handling, animated light subtypes and render-list refresh behavior.
Native evidence and reuse notes are preserved in the MAIN worker's ignored files.

## December 10 matching round 28

The verified US report is **791,004 / 1,150,196 code bytes (68.77%)** across
2,867 placements, a net gain of 2,756 bytes from published `08eda61`.

| Change | Retail location | Verified bytes |
|---|---|---:|
| `ShadowCreateTexture` C port | INIT `+0xF9B4` | 360 |
| Complete `iInitializeChooser` C routine | TITLE2 `+0x76FC` | 48, replacing the former 20-byte suffix |
| Original `LIBCARD/PATCH` SDK object | MOVIE `+0x4384` | 464 |
| Original `LIBMCRD/USERFUNC` SDK object | MOVIE `+0x30B0` | 272 |
| Retained `LIBMCRD/BIOS` SDK exports | MOVIE `+0x31C0` | 1,632 |

The shadow source is unchanged from published SF2 commit
`5fdc733690f8313f9074ecef44da1ebea4451866`, blob
`59b340327e4dd3e586e7831ecf419478fe69a1e6`, except for its SF3 texture alias
and two linker bindings. All 360 native bytes verify. Its eight emitted
alignment bytes receive zero credit. The complete INIT ledger verifies
130 functions and 52,524 source bytes, with unchanged prior sources, headers
and compiler recipes checked against `08eda61`.

The former TITLE2 chooser entry at `+0x7718` began in a branch delay slot.
Its actual mode-table initialize callback starts at `+0x76FC` and guards the
mode-word store with a state check. The full 48-byte routine and its entire
allocation now match. TITLE's separate 20-byte initializer is a genuine entry
and remains unchanged. All five regional TITLE2 records were corrected to
their complete 48-byte routines and verified against the original retail files.
Complete regional MAIN and overlay source ledgers were rebuilt, and all five
reports were regenerated and verified again in the active checkout.

The SDK additions use the existing original-object verifier. MOVIE now has
28 registered SDK spans, 3,600 code bytes and 385 fully resolved retained
relocations. The BIOS placement omits the original `_card_open` and
`_card_close` exports that are absent from retail. The PATCH private prefix
is explicitly an original object text span. Writable and BSS bindings add
no data credit. Global SDK tracking is 99,024 / 104,864 bytes. See `docs/SDK.md`.

All 80 Linux tests passed. The 22 SDK tests were rerun successfully on Windows
and Linux after adding the BIOS metadata. Scope and alignment checks passed,
and the original-library audit found zero errors across 2,570 game-source rows.
The full TITLE2 and MENU ovl-b rebuilds passed. MAIN gains no new credit this
round and retains its previously verified 1,961-function source ledger.
US report generation, ByteMatch readiness and rebuilt report verification passed.

The post-round peer refresh checked SF1
`9f24eecf464001d276925478c081dde6042f8f4e` and SF2
`f71fe961adbef68184854a353bcdad902eea1e16`. SF2's new floor quad, MOVIE
strip callback and INIT briefing already have SF3 implementations. SF1's
objective and timer work supplies context for the unowned
`iSaveCreateContinue` at `0x800AFFE4`; no new complete twin was established.

MAIN drafts remain held and uncredited. `iInterfaceUpdateRadar` at
`0x8005A8E8` has a 1,116-byte native extent and a 1,088-byte semantic draft.
The related SF1 source explicitly documents scheduler-forcing self-copies,
which were excluded. `iInterfaceThreatSetLevel` at `0x80059DF8` reaches
480 / 484 bytes, with one unresolved native pointer reload. The neighboring
`iInterfaceThreatSetPosition` at `0x80059FDC` has an 864-byte native extent.
Worker evidence is in ignored `agents/codex-aim-round26/local/ROUND28-MAIN-HOLDS.md`.
The INIT `CASInitOnceOnly` and MENU2 map initializer also remain uncredited.

## December 10 matching round 27

The verified US report is now **788,248 / 1,150,196 code bytes (68.53%)**
across 2,843 placements. This round adds 2,544 net matching bytes.

`iInterfaceUpdatePointers` matches all 1,336 retail bytes at MAIN `0x8005B638`.
The SF2-derived source uses SF3 interface offsets and its eight-entry level
direction switch. The standard `gcc-2.7.2-psx` profile reproduces it without
register constraints or added options. Its 32-byte switch table also verifies.
The eight-byte emitted alignment tail receives zero credit. The complete local
MAIN ledger verifies 1,961 functions and 532,876 source code bytes, with prior
source and recipe identities checked against published checkpoint `6653d57`.

SF2's MOVIE findings led to an original PsyQ 4.4 `LIBPRESS.LIB` member match
in the retail MOVIE overlay. Five export spans cover 1,232 bytes, including
`DecDCTReset`, `DecDCTBufSize`, `DecDCTin`, `DecDCTout`, and the retained
`DecDCToutCallback` span with its private helpers. All 90 retained relocation
operands, nonrelocated bits and original object bytes verify against retail.
The existing 24-byte `movieGetPointedWordGuess` lies inside this SDK object.
Its source remains available for callers and regional verification, while its
separate game-C credit was removed. This makes the SDK increase 1,208 net bytes.

The new `tools/match_overlay_sdk.py` reconstructs code from the pinned original
object and explicit relocations. Its ROM-free `--verify` checks authored metadata
in CI. Run without that flag and supply `--analysis-root D:/Claude/SF3/analysis`
for the original SDK and retail proof. The verified 80-byte read-only section
receives no new data credit. The 336-byte writable section supplies addresses
only because two original words differ. Global SDK tracking now includes both
MAIN and MOVIE exactly once, totaling 96,656 / 102,496 matched SDK bytes.

All 75 Linux tests passed without skips. Scope, alignment and original-library
audits passed, including zero errors across 2,569 scanned game-source rows.
Report generation, ByteMatch readiness and rebuilt report verification passed.

The overlay worker's `iPreinitializeMap` draft remains held. MENU2 `+0x54D0`
has a 1,628-byte native extent, while the draft emits 1,632 bytes. Its first
848 bytes match, but the arrow-quad loop still differs. It receives zero credit.
Worker notes and source remain in the ignored
`D:/Claude/SF3/agents/codex-sf1-20261210/local/ROUND27-HOLD.md` and
`local/menu2_preinitialize_map.c`. The previously held terrain-lighting draft
also receives zero credit. MAIN caller `0x8005AC70` is another bounded lead.

## December 10 matching round 26

Four new retail C placements add 8,876 code bytes.

| Function | Retail location | Bytes | Source evidence |
|---|---|---:|---|
| `NPCPointIQ` | MAIN `0x8007C7CC` | 2,096 | SF2 round 37 with SF3 follow-goal and grenade-alert behavior |
| `iSniperUpdateMode` | MAIN `0x8004970C` | 1,444 | Fresh SF3 reconstruction after reviewing SF1 aiming-mode entry |
| `iMenuDoController` | MENU2 `+0x42EC` | 2,668 | Fresh retail reconstruction with SF2 MAP name and instruction twin |
| `iMenuDoController` | MENU `+0x43AC` | 2,668 | Shared controller-editor source with the MENU runtime bindings |

The two MAIN sources use the existing PS1 compiler profiles. The controller
placements share one authored source. The native switch tables verify at
36 bytes for aiming and 60 bytes for each controller placement. Credited code
sizes follow the native function extents. The aiming allocation includes
twelve declared alignment bytes and each controller allocation includes four.

The local MAIN check validates all 1,960 function fingerprints. It rebuilds
the added sources through the standard compiler routine and checks existing
source and recipe identities against the published `212d532` checkpoint.
The broad cache warm-up was stopped when this batch's MAIN sources were ready.
An interrupted old sound artifact was rebuilt and verified against retail.

The verified combined US report is 785,704 / 1,150,196 code bytes (68.31%)
across 2,838 placements. Both affected overlay rebuilds passed. Scope and
alignment checks passed, and the PsyQ 4.4 byte audit found zero errors across
2,569 rows. All 57 Linux tests passed. Report generation, the ByteMatch CI
readiness check, and rebuilt report verification passed.

The terrain-lighting draft remains held with three differing store operands.
Its current source and detailed follow-up notes are in ignored `local/terrain/`
and `local/NEXT-MAIN-LEADS-20261210.md`.

## December 10 pickup

Codex resumed from published Copilot round 23 (`310ed32`) and recovered the
unfinished round 24 from the Copilot worktree. Work continues in
`D:\Claude\SF3\agents\codex-resume-20261210` on `codex/sf3-resume-20261210`.
The four round 24 routines were rebuilt against the local retail overlays.
The interrupted build failed because the two sprite-loader rows listed their own
defined functions as external linker symbols. Those two redundant assignments
have been removed. The existing multiplayer initializer retains its external
binding to `iMpSpriteLoader` and remains byte-exact after the rename.

The peer review checked SF1 main `b21f83ff1dd9648ffd829e218dc65e6126a3eb7d`
and SF2 main `930bed25a48efd802c0dd5407433d78d5fe00071` from December 10.
SF2's newly recovered `iCameraSeekToTarget` already has an SF3 implementation.
The review selected SF2's `iCollisionGobjGrabEdgeInitCallback`, whose SF3
callback binding is `0x80093330`. `iInterfaceUpdatePointers` is another lead
that requires review of the SF2 source's register constraint before reuse.

The callback port now matches all 1,080 retail bytes at `0x80093330` using
the existing `gcc-2.7.2-psx` profile and SF3 edge-intersection helpers.
The source records SF2 commit and retail address provenance. Its emitted
`.text` is 1,088 bytes. The declared eight-byte alignment tail receives zero
credit. The worker's full PsyQ 4.4 audit passed with zero errors across 2,559
scanned rows, and its alignment audit passed.

The second SF1 review included round 66 at
`7e31c432c7e83f32806136ab39ed3c9423e2138d`. None of the 22 new MAIN rows
from rounds 63 through 66 yielded a new complete normalized instruction twin.
Several already have SF3 implementations. SF1's 104-byte kill helper
`sub_8006A330` corresponds by call role to the already credited 120-byte SF3
`DamageGOBJDestroy`, which includes null-attacker handling.
`NPCPickHostageTarget`, `GameSysJoystickInit`, and
`UseMsgUpdate4FlashlightChange` remain leads requiring SF3-specific work.
This comparison adds zero matching credit.

SF2 advanced during the review to round 42 at
`a8838ade3702c92cb0c780df59c63927d90d023e`. Its new `iAnimateScopeNoZoom`
ports to SF3 `0x8005F518`, matching all 652 bytes after two retail-evidenced
interface offsets change from `0xC5C` to `0xC60` and `0x60` to `0x64`.
The ordinary compiler profile reproduces the routine with no extra flags.
The four-byte emitted alignment tail receives zero credit. Its retail
fingerprint, entry reference, boundaries, allocation and PsyQ audit passed.

The newer SF2 source also resolves the previously held
`NPCPutFireOnNPCMove` at SF3 `0x8007BD0C`, matching all 1,020 bytes.
The port follows the retail weapon offset, weapon ID and signed health
checks. Its four emitted alignment bytes receive zero credit.

Together, the four recovered Copilot overlay routines and three new SF2 MAIN
ports add 7,432 code bytes across seven placements. The verified US report
total is 776,828 / 1,150,196 code bytes (67.54%) across 2,834 placements.
The complete local MAIN build verifies 1,958 functions and 528,000 bytes.
The full build finished before the two final source integrations were loaded,
so the two missing sources were then compiled with the same verification
routine. The combined compiler results were checked against every manifest
row and every compiled function before report generation resumed.
The US report generation, ByteMatch CI gate and rebuilt report verification
passed. The unit suite ran 57 tests with three skips and passed.
The Linux rerun passed all 57 tests with zero skips.

After the round, SF1 advanced to
`49524d293fd358ee23e59b5823f6f734c9420e27`. Its new
`PickupObjectIsNotMaxed` corresponds to the existing SF3 routine at
`0x800AE9E0`. SF1 `MovementWorldRelative` fills the same movement callback
role as SF3 `iMovementWorldRelative` at `0x8006DEB4`. SF3 also has separate
turning code in `iMovementGobjTurn`. These additions supply no new SF3 credit.
SF2 remained at `a8838ade3702c92cb0c780df59c63927d90d023e` after its port round.

The first publication's US GitHub CI job passed and uploaded the ByteMatch
artifact. The live badge reports 67.54%. Its five regional jobs exposed stale
`Title2Function_09818` linker keys for the renamed `iMpSpriteLoader` call.
Each regional initializer was relinked with the recovered name at its existing
regional binding and checked against all 688 original retail bytes and its
recorded hash. All five passed. The regional ledger keys and report provenance
were refreshed, with zero additional matching credit. Broad regional discovery
was stopped in favor of this verified repair to the five existing records.

**December 4, 2026.** Matching has resumed from the historical stop. This is the pickup for the USA retail PlayStation executable `SCUS_946.40` and its retail overlays.

**Resume update:** Matching has resumed. The four sound-global aliases
`gTransfering`, `gMIDIListHead`, `gPauseMIDIPlayback` and `gSEventsPaused` remain
naming-only changes, with zero new bytes. The previously published constructor
`iGameCameraScriptedCamCreateSplineFromPath` at `0x80038F58` adds 528 bytes.
The edge-caller pointer-width fix added zero new matching credit. Recent
revisions add twenty-three ovl-b overlay C functions / 8,696 code bytes (432 + 1,344
MENU/INIT, then 752 + 1,296 + 1,416 + 1,360 + 688 + 720 + 688 TITLE2). The held ports below are not included.
Bulk sweep round 1 adds ten more C functions / 3,608 bytes (see below).
SF2 port round 2 adds eight C functions / 3,288 bytes (see below).
SF2 port round 3 adds nine C functions / 6,640 bytes (see below).

## SF2-derived ovl-b ports

Twenty-three routines now match the complete retail routine and the entire
emitted `.text` allocation, with no other allocated sections and no profile
or assembler changes (`gcc-2.7.2-psx`, the existing ovl-b recipe):

| Function | File + offset | Link address | Bytes | Source |
|---|---|---|---:|---|
| `iMenuOptionVolumeChange` | `BIN/MENU.OVL+0x3E7C` | `0x8014A7CC` | 208 | [source](../src/recovered/menu_i_menu_option_volume_change.c) |
| `SetupMultiplayer` | `BIN/INIT.OVL+0x46BC` | `0x80163034` | 224 | [source](../src/recovered/init_setup_multiplayer.c) |
| `iMenuTextFinallyHere` | `BIN/MENU.OVL+0x7C94` | `0x8014E5E4` | 396 | [source](../src/recovered/menu_i_menu_text_finally_here.c) |
| `MenuFunction_07E20` | `BIN/MENU.OVL+0x7E20` | `0x8014E770` | 948 | [source](../src/recovered/menu_i_menu_text_finally_here.c) |
| `iReinitMpInfo` | `BIN/TITLE2.OVL+0x978` | `0x801512C8` | 64 | [source](../src/recovered/title2_i_reinit_mp_info.c) |
| `Title2Function_0195C` | `BIN/TITLE2.OVL+0x195C` | `0x801522AC` | 592 | [source](../src/recovered/title2_function_0195c.c) |
| `iKillCursor` | `BIN/TITLE2.OVL+0x1BAC` | `0x801524FC` | 96 | [source](../src/recovered/title2_function_0195c.c) |
| `Title2InitializeMpMain_B144` | `BIN/TITLE2.OVL+0xB144` | `0x8015BA94` | 412 | [source](../src/recovered/title2_mp_init.c) |
| `iInitializeMpOptions` | `BIN/TITLE2.OVL+0xB2E0` | `0x8015BC30` | 296 | [source](../src/recovered/title2_mp_init.c) |
| `iInitializeMpPlayer` | `BIN/TITLE2.OVL+0xB408` | `0x8015BD58` | 288 | [source](../src/recovered/title2_mp_init.c) |
| `iInitializeMpControl` | `BIN/TITLE2.OVL+0xB528` | `0x8015BE78` | 300 | [source](../src/recovered/title2_mp_init.c) |
| `Title2Function_0160C` | `BIN/TITLE2.OVL+0x160C` | `0x80151F5C` | 488 | [source](../src/recovered/title2_window_reveal_160c.c) |
| `Title2Function_017F4` | `BIN/TITLE2.OVL+0x17F4` | `0x80152144` | 140 | [source](../src/recovered/title2_window_reveal_160c.c) |
| `iSetSelection` | `BIN/TITLE2.OVL+0x1880` | `0x801521D0` | 220 | [source](../src/recovered/title2_window_reveal_160c.c) |
| `iTitleSetMode` | `BIN/TITLE2.OVL+0x201C` | `0x8015296C` | 432 | [source](../src/recovered/title2_i_title_set_mode.c) |
| `Title2Function_0B654` | `BIN/TITLE2.OVL+0xB654` | `0x8015BFA4` | 136 | [source](../src/recovered/title2_sprite_fade_b654.c) |
| `iQuery` | `BIN/TITLE2.OVL+0x2A58` | `0x801533A8` | 432 | [source](../src/recovered/title2_query_2a58.c) |
| `iSaveSettings` | `BIN/TITLE2.OVL+0x3178` | `0x80153AC8` | 928 | [source](../src/recovered/title2_save_settings_3178.c) |
| `Title2Function_056D0` | `BIN/TITLE2.OVL+0x56D0` | `0x80156020` | 688 | [source](../src/recovered/title2_mp_screen_init_56d0.c) |
| `iExecuteMpOptions` | `BIN/TITLE2.OVL+0xA388` | `0x8015ACD8` | 332 | [source](../src/recovered/title2_mp_execute_a388.c) |
| `iExecuteMpPlayer` | `BIN/TITLE2.OVL+0xA4D4` | `0x8015AE24` | 388 | [source](../src/recovered/title2_mp_execute_a388.c) |
| `iModifyMpMain` | `BIN/TITLE2.OVL+0xAA90` | `0x8015B3E0` | 276 | [source](../src/recovered/title2_i_modify_mp.c) |
| `iModifyMpOptions` | `BIN/TITLE2.OVL+0xABA4` | `0x8015B4F4` | 412 | [source](../src/recovered/title2_i_modify_mp.c) |
Names follow the SF2 sources; SF3 layout differences (slider table offset,
1428-byte player record) come from the retail disassembly. The MENU
`iMenuTextFinallyHere` port is paired in one source with its uncredited
948-byte successor, written from the retail disassembly (no SF1/SF2 source
exists for it), so the combined 1,344-byte `.text` is exactly the retail lease.
The TITLE2 cursor stepper at `+0x195C` and `iKillCursor` have no SF1/SF2
source; both are written from the retail disassembly and share one 688-byte
`.text`. The TITLE2 multiplayer initializers at `+0xB144..+0xB654` share one
1,296-byte `.text`: the three `iInitializeMp*` bodies are SF2 ports (SF3 uses a
50-byte handicap-string stride) and the main-menu initializer at `+0xB144` is
written from the retail disassembly. A further 1,416 credited TITLE2 bytes are
written from the retail disassembly (no SF1/SF2 source): the window-reveal
animator, its mode dispatcher and `iSetSelection` share one 848-byte `.text`
at `+0x160C`; `iTitleSetMode` is a 432-byte `.text` at `+0x201C`; and the
136-byte tally-sprite clear at `+0xB654` links with an 8-byte empty stub as one
144-byte `.text`. That stub (`Title2Function_0B6DC`) is verified but not
credited, because its `jr ra; nop` body recurs elsewhere in TITLE2 and so has no
unique per-function identity; the empty pair at `+0x7850` is left uncredited
for the same reason. Two more TITLE2 routines carry SF2 names but have no
SF1/SF2 source and are written from the retail disassembly: `iQuery`, the
432-byte query-window setup at `+0x2A58`, and `iSaveSettings`, the 928-byte
settings-save builder at `+0x3178`; each is its own `.text` allocation.
The 688-byte multiplayer-screen initializer at `+0x56D0` (three text windows,
the streaming hog open and the cheat-driven arena unlock bits) is also written
from the retail disassembly as its own `.text`; it keeps an offset placeholder
name because no SF1/SF2 name is attested. `iExecuteMpOptions` and
`iExecuteMpPlayer` share one 720-byte `.text` at `+0xA388`; their names come
from the execute slots of SF3's `mMpModes` table, which has the same layout as
SF2's. Both are written from the retail disassembly, and the options handler
follows SF2's flow plus SF3's extra settings-file checks. `iModifyMpMain`
(`+0xAA90`, 276 bytes) and `iModifyMpOptions` (`+0xABA4`, 412 bytes) share
one 688-byte `.text` and are written from the retail disassembly (no SF1/SF2
bodies); SF2's `title_mp_modes.c` names the matching `mMpModes` modify slots.
The options
handler's 24-byte switch jump table is verified byte-exact at its retail
`.rdata` address (`0x801512B0`) but is not credited as code. Its sibling
`iModifyMpPlayer` (`+0xAD40`, 460 bytes) is not credited: its best draft
differs only in one zero-extension (`andi` vs `move`) and one `and` operand
order inside the character-unlock loop. The fixed-menu cursor changer at
`+0x4EDC` (256 bytes, shaped like SF2 `iChangeOther`) is not credited: its best
draft differs only in an `s0`/`s1` swap between the `mCurItem` address and the
saved row-table base.
The mode-table enter
callback at `+0x5354` (608 bytes) is not credited: its best draft still
differs in one `and` operand order and the final count-store scheduling. This is C overlay credit only, with no data, ASM, SDK or regional credit.

Held, not credited: five further SF2 port placements (`iSetupMpOptions`, `iChangeMpMain`,
`SysInitMenuSoundBank`, `iLeaveTally` and the MENU2 copy of
`iMenuTextFinallyHere`) are symbol-exact, but the standalone recipe pads their
`.text` to a 16-byte multiple that exceeds the retail lease (240/228, 176/172,
304/296, 304/296 and 400/396). No contiguous uncredited neighbour yields a
16-byte multiple without restructuring published sources (TITLE2: 196 + 228
and 176 + 172 + 176; MENU2: 396 + 944; INIT: 816 + 296), so they stay out until
a whole-allocation-exact build exists.

## Bulk sweep, round 1

A TOS-style automatic sweep (normalized-shape clone search within SF3 and against
SF1/SF2 matched source, then per-function m2c drafts compiled across the known
profiles, then refinement of the best-ranked near misses) adds sixteen C functions / 4,356
code bytes. Every row was rebuilt and checked against the complete retail routine. Each
overlay row was also checked against its entire emitted `.text`:

| Function | Image + address | Bytes | Stage / source |
|---|---|---:|---|
| `NPCDoDamage` | MAIN `0x800844B8` | 696 | clone (SF2 twin), `npc_do_damage.c` |
| `npcReserveGrenade` | MAIN `0x8007EBEC` | 352 | clone (SF2 twin), `npc_reserve_grenade.c` |
| `iQuery` | TITLE `+0x1AB8` | 432 | clone (TITLE2 `iQuery`), shared `title2_query_2a58.c` |
| `MenuFunction_038D4` | MENU `+0x38D4` | 228 | clone (MENU2 `+0x3814`), grouped with `MenuOptionFromIndex_3858` (352-byte `.text`) |
| `InitFunction_082C4` | INIT `+0x82C4` | 436 | m2c draft, grouped with `NIGHTVISIONObjInit` (464-byte `.text`; both rows now `gcc-2.7.2-psx`) |
| `ParachuteCAS` | MAIN `0x8004247C` | 96 | near-miss refinement (two separate `SysPostMessage` calls); name from SF2 MAP order before `PlayerClearNoFallFlag` |
| `InitFunction_08CB8` | INIT `+0x8CB8` | 432 | near-miss refinement (statement order in the mode `0x72` branch); 432-byte `.text` |
| `GLASSObjInit` | INIT `+0x7418` | 616 | near-miss refinement (one ternary for `+0x26`); name from SF2 MAP order. Standalone it emits 8 zero pad bytes, as `HELICOPTERObjInit`/`IMAGEObjInit` already do. Compiled with the three following helicopter sources, the whole `0x7418-0x7868` allocation (1,104 bytes) is exact |
| `iMenuPopMenu` | MENU `+0x15D4` | 160 | near-miss refinement (decrement, then index the saved mode/item pair table); name from SF2 MAP order after `iMenuPushMenu` (same 160-byte extent) |
| `iMenuPopMenu` | MENU2 `+0x15B4` | 160 | same body as MENU `+0x15D4`; MENU2 `iChangeBriefing` already links it at `0x80147F04` |
| `iGetShownObjectives` | MENU `+0x4C0` | 40 | near-miss refinement (shown bits masked by completed/failed, `gObjectives` absolute); name from SF2 MAP order after the 72-byte `iMenuVolumeMusicStop`, same 40-byte extent |
| `iGetShownObjectives` | MENU2 `+0x478` | 40 | same body as MENU `+0x4C0` |
| `iCASIsAnimValid` | MAIN `0x800433B0` | 172 | near-miss refinement (nested tests returning 0/1, list count indexing); name from SF2 MAP order after `CASGetAnimSequence`, same 0xAC extent |
| `MovieWaitTillFinishDrawFrame` | MOVIE `+0x129C` | 128 | near-miss refinement (explicit bounded wait loop); name from the existing overlay label and SF2 MAP order before `MoviePause` |
| `InitFunction_06D28` | INIT `+0x6D28` | 188 | near-miss refinement (if/else-if chain, signed byte count defaulting to 1) |
| `MenuFunction_01E90` | MENU `+0x1E90` | 180 | near-miss refinement (switch with an empty `case 0`; the `+0x1E50` callee takes no argument, since its body never reads `$a0`) |

`npcReserveGrenade` covers `0x8007EC74`, which some old receipts list as `npcFindGrenade`. That
is the function's address in the October prototype. In retail it is `0x8007EB8C`, which is already credited.

Sweep exacts that are not credited:
- `jr ra; nop` stubs at TITLE `+0x4F20/+0x5590/+0x55E8` and TITLE2 `+0x7DAC/+0xA658`. Generic empty bodies have no unique identity.
- `EdgeGobjUpdateAfterDisplay` (MAIN `0x800BFF20`, 780). It is symbol-exact, but it lies inside the retained edge region, and the edge780/full784 closure stands.
- TITLE2 `+0x4DF0` `iTitleHighlightItem` (236). The lease needs the unsolved `+0x4EDC` (256) plus `wrap_item`.
- TITLE2 `+0x7E3C` (228) and `+0xB018` (228). No 16-byte grouping exists within one manifest.
- TITLE2 `+0x4AE4` / TITLE `+0x3EC0` (296). It is exact only when `c` is passed to `func_80152B8C`, but that callee and its subcallee never read `$a0`. That argument would be forced, so the function is held. The best honest form is a pure `$a0`/`$v1` swap, with 9 diffs.

## SF2 port round

A recheck against SF2 main `f7dc62a` found SF3-uncredited functions whose normalized-shape
SF2 twins now have matched source. Each SF2 body was extracted on its own and compiled with
SF3's `sf2/recovered.h` under the SF2 row's compiler and assembler flags. This adds fifteen C
functions / 9,968 code bytes, each rebuilt and checked against the complete retail routine.
Rows carry `source_project: "sf2"` and the SF2 retail address.

Six bodies needed SF3 adaptations, all visible in the target: the character-info fields move
+0x18 (`0xCC/0xD8/0xE0/0x204`) and +0x38 (`0x548-0x54C`), and the weapon ids are renumbered
(`0x13→0x1D`, `0x14→0x1E`, `0x15→0x18`, `0x16→0x1F`, `0x17→0x20`, `0x1C→0x1B`). The
`gObjectives` message tables move from words `0x26/0x38` to `0x29/0x3C`.

| Function | Image + address | Bytes | Adaptation / name source |
|---|---|---:|---|
| `EGSDisplayRegisterHMDDamage` | MAIN `0x80016704` | 592 | unchanged; SF2 MAP position and size |
| `iParachuteModifyPlayerCollisionRadius_Callback` | MAIN `0x800429F0` | 160 | unchanged; SF2 MAP position and size |
| `CASGetHipMotion` | MAIN `0x80043B80` | 524 | unchanged |
| `ObjectSoundBlockLoopStop` | MAIN `0x80046278` | 208 | unchanged |
| `iObjectSoundBlockLoopCallback` | MAIN `0x800463F8` | 888 | unchanged |
| `iMovementUpdateLoop1_0` | MAIN `0x8006B0A8` | 220 | unchanged |
| `iMovementUpdateLoop3_01` | MAIN `0x8006B398` | 216 | unchanged; existing SF3 linker label |
| `NPCDoShootingSchedule` | MAIN `0x800868E8` | 1,044 | unchanged |
| `iFinishBeamInit` | INIT `+0x66E0` | 872 | unchanged (SF2 overlay row) |
| `iAnimateBarBox` | MAIN `0x8005AD44` | 272 | unchanged; SF2 twin (same 0x110 extent) |
| `LevelMissionFailed` | MAIN `0x8002E528` | 668 | `gObjectives` tables; SF2 MAP order and SF3 label |
| `NPCChangeWeapon` | MAIN `0x8007ED8C` | 504 | weapon ids; SF2 MAP order and SF3 label |
| `TargetCalcProb` | MAIN `0x8004CF0C` | 1,728 | fields and weapon ids; SF3 label |
| `doShootingLogic` | MAIN `0x8007E228` | 1,432 | fields and weapon ids; SF3 label |
| `TargetAcquireCAS` | MAIN `0x8004E4A4` | 640 | fields; SF2 MAP order between `iTargetModeRelCB` and `TargetAcquireNoneCAS`, as in SF3 |

Partial-shape SF2 hits that are not credited: INIT `+0xABC8`, MENU `+0x34BC` and MENU2 `+0x3424`
(SF2 bodies of 352/444 bytes against SF3 768/732; 80-104 diffs).

## SF2 port round 2

A recheck against SF2 main `7e9def8` (bulk sweep rounds 7-8) and SF1 main `6c08bda` found five
more SF3-uncredited spans whose SF2 twins now have matched source. Three SF3 spans hold two SF2
routines each; the trailing routines (`ELEVATORObjInit`, `TGTObjInit`) are ported too and share one
source and `.text` with their predecessors, whose standalone builds would pad into them. SF1 adds
no new twins. A MOVIE near miss also resolves. This adds eight C functions / 3,288 code bytes, each
rebuilt and checked against the complete retail routine and its emitted `.text`:

| Function | Image + address | Bytes | Adaptation / name source |
|---|---|---:|---|
| `sf_func_80071C64` | MAIN `0x80071C64` | 996 | fields +0x18 (`0xE0/0x204`); SF2 `sf_func_8006F870`, not in the January MAP, so an address name |
| `iObjectInitCleanupAssociatedFireData` | INIT `+0x6014` | 368 | unchanged; SF2 INIT twin |
| `iAssociateFireWithObject` | INIT `+0x621C` | 352 | unchanged; SF2 INIT twin |
| `iFinishElevatorDoorsInit` | INIT `+0x6EB0` | 216 | unchanged; shares `init_elevator_obj_init.c` |
| `ELEVATORObjInit` | INIT `+0x6F88` | 368 | unchanged; whole `0x6EB0-0x70F8` allocation exact |
| `SWITCHObjInit` | INIT `+0x9148` | 448 | unchanged; shares `init_switch_tgt_obj_init.c` |
| `TGTObjInit` | INIT `+0x9308` | 488 | unchanged; whole `0x9148-0x94F0` allocation exact |
| `DecDCTReset` | MOVIE `+0x13F0` | 52 | sweep near miss rebased past `MovieClose`'s alignment word; natural C, exact only under `gcc-2.8.1-psx` (2.7.2 leaves the `jr` slot unfilled); SF2 MAP `DecDCTReset` directly before `DecDCTBufSize`, as here, and the existing ovl-b label |

Not credited: the 616 bytes after `iAssociateFireWithObject` (INIT `+0x637C`) have no SF2 source yet.
`DecDCTReset` was later identified as PsyQ `LIBPRESS` code and is no longer credited.
MOVIE `+0x183C` (132 bytes) stays at 14 diffs under every C form and profile: its epilogue is not
delay-slot scheduled, which points to a library or assembly origin.

## SF2 port round 3

A recheck against SF2 main `666d24b` (bulk sweep rounds 9-10) and SF1 main `f8446c8` found ten new
normalized-shape twins. Four port unchanged; five more match after SF3 constant and layout shifts
that are visible in the target. SF1 adds no new twins. This adds nine C functions / 6,640 code
bytes, each rebuilt and checked against the complete retail routine and its emitted `.text`:

| Function | Image + address | Bytes | Adaptation (name from SF2 SYPHON.MAP) |
|---|---|---:|---|
| `NPCViewConeCheck` | MAIN `0x8007D718` | 1,320 | unchanged |
| `GameCameraSetMode` | MAIN `0x800331D4` | 1,044 | unchanged |
| `LOSSortHits` | MAIN `0x8009D244` | 568 | unchanged |
| `InterfaceAddMarker` | MAIN `0x80063900` | 556 | interface marker list / line width +4 (`0x2E0/0xC64`) |
| `LevelCheckObjectives` | MAIN `0x8002EBC4` | 912 | 11-entry objective arrays and moved `mLevelObjectives` / `gObjectives` slots |
| `SetupMultiTextures` | INIT `+0xD9AC` | 344 | unchanged |
| `EGSAnimHMDCreate` | INIT `+0xE474` | 408 | initial intensity 143 (SF2 128) |
| `iMenuSetMenu` | MENU `+0x11E8` | 744 | interface mode 8 (SF2 7); fade byte at `+0x1E6B0` (SF2 `+0x1D958`) |
| `iMenuSetMenu` | MENU2 `+0x11C8` | 744 | same body as MENU; `iMenuPopMenu` already links it here |

Not credited: TITLE2 `+0xAA90` (1,148 bytes) is not a real twin of SF2 `iModifyMpMain`
(276 bytes, three cases).

## Re-split sweep and twin round

The bulk-sweep inventory often merges consecutive functions into one range. Cutting each
uncredited range at `jr ra` + delay slot (where no earlier branch targets past the cut) turned
77 merged ranges into 245 pieces / 213 m2c jobs. Re-running the SF2/SF1 normalized-shape twin
search over the pieces found 25 SF2 twins; 16 compile exactly under SF3's include tree with SF3
addresses. Every row is rebuilt and checked against the complete retail routine and its emitted
`.text`. SF2-address labels in ported source are renamed to their SF3 owners or addresses.

This round adds 29 C placements / 8,588 code bytes (US ByteMatch 534,632 bytes, 2,540 placements):

| Stage | Functions | Bytes |
|---|---:|---:|
| Near-miss / hand-ported twins (`iTitleSetMode` TITLE, `EGSDisplayGetAnimSector` MAIN, `iExecuteNamer` TITLE+TITLE2, `iLeaveTally`, `iChangeMpMain` TITLE2, `CollisionGobjInit`, `CollisionDetectorInitParams` INIT) | 8 | 2,120 |
| Re-split pieces, SF2 twins (`NPCDoAction` MAIN; INIT `iLevFileInitSounds`, `iLevFileSOLMSounds`, `SetupTextures`, `InitFunction_07F8C`, `InitFunction_08140`, `sf_func_80160F74`, `PICKUPObjInit`, `InitFunction_0A790`, `NPCInit`; MOVIE `UserFuncExecute`; TITLE `iRunSelection`, `iKillCursor`, `sf_func_8014F5EC`; TITLE2 `sf_func_8014F5EC`, `iChangeQuery`) | 16 | 5,932 |
| Re-split pieces, hand-cleaned m2c (INIT `InitFunction_02FAC`, `InitFunction_0C478`; MOVIE `movieOutputBackend`, `InitCARD`, `_card_stop`, the last three exact only under `gcc-2.8.1-psx` like `DecDCTReset`) | 5 | 536 |

The MOVIE `UserFuncExecute`, `movieOutputBackend`, `InitCARD` and `_card_stop` rows were later
identified as PsyQ library code and removed (next section), leaving 25 game-C placements / 8,016 bytes.

Notes:
* INIT `+0x1D70` and `+0x1E74` are both shape twins of SF2 `iLevFileInitSounds`; SF2 places the
  260-byte `iLevFileSOLMSounds` (its own sound-list global) directly after it, and that source is
  exact at `+0x1E74`.
* MOVIE names come from the SF2 MAP by position (SF3 MOVIE = SF2 + `0x3E0` in this region) or
  from the existing SF3 MOVIE linker labels.
* `CollisionDetectorInitParams` also links its 16-byte zero `.rodata` initializer at `0x8015EC60`.
* Not credited: six 8-byte empty routines (`jr ra; nop`: MENU/MENU2 `iChangeVertCentering`, TITLE
  `iUpdateVideo`, TITLE2 `+0x7850`, `+0x7858`, `+0x7D54`) compile exactly, but the overlay scope's
  unique-identity rule cannot place an 8-byte body that recurs throughout its file.
* Split near misses kept for later: MOVIE `+0x15E0` (1 diff), TITLE `iUpdateNewGame` (1),
  INIT `LevelLoadCallback` (2), MOVIE `StartCARD` (3), TITLE `AnimateMemCardScreen` (5),
  `AnimateLevel` (6).

## MOVIE PsyQ library routines removed from authored-C credit

A relocation-masked comparison of every credited overlay and MAIN row against the pinned
PsyQ 4.4 LIB objects (`tools/psyq_lib.py`; `jal`, `lui`/low-16 fields masked) shows that 24
credited `MOVIE.OVL` routines, 1,412 bytes, are Sony library code, not game C. This covers four
routines from the previous round (`UserFuncExecute`, `movieOutputBackend`, `InitCARD`, `_card_stop`).
Their rows, scope credits and sources are removed. Overlays have no SDK view yet, so these
bytes are currently unmatched. SF2 made the same correction for its MOVIE `LIBPRESS` routines.

| Library | Routines (MOVIE offset) | Bytes | Evidence |
|---|---|---:|---|
| `LIBPRESS` | `DecDCTReset` `0x13F0`, `DecDCTBufSize` `0x1424`, `DecDCTin` `0x1430`, `DecDCTout` `0x14AC`, `DecDCToutCallback` `0x14CC`, `movieOutputBackend` `0x1670` | 396 | equal to the named 4.4 functions; `0x1670` equals the unexported `.text` at `DecDCToutCallback+0x1A4`, in library order. SF3's LIBPRESS omits `DecDCTGetEnv`/`PutEnv`, so it is a different release |
| `LIBMCRD` | `MemCardInit` `0x18C0`, `MemCardStop` `0x1960`, `movieCardResultCode` `0x2E7C`, `movieCardMakeDeviceName` `0x2F7C`, `UserFuncExecute` `0x313C`, `UserFuncComplete` `0x31A8`, eight `funcEvSp*` `0x31C0-0x3260`, `_card_stop` `0x343C`, `MemCardEventStatusPrimary`/`Secondary` `0x37A8`/`0x37E4` (`_chk_card_event`/`_x`) | 872 | equal to the named functions; the whole `USERFUNC` module is placed at `0x30B0`; the two `movieCard*` bodies equal unexported `LIBMCRD` `.text` |
| libcard | `InitCARD` `0x2FD8` | 144 | SF2 MAP library name; it differs from the 4.4 `LIBCARD` object (108 bytes), so it is another release |

Whole-module placements also put `LIBCARD` `CARD` (`_card_clear`) at `0x3830` and `PATCH` at
`0x4384` (464 bytes). The near misses `StartCARD`, `UserFuncInit` and `_card_start` are library
code too and are no longer candidates.

Kept: `MovieResync` (`0xF58`, 32 bytes) is a generic wrapper shape that equals several unrelated
library stubs (`_card_close`, `MemCardEnd`, `DecDCTout`). It sits among game `Movie*` routines,
so that equality is not identity evidence. Short MAIN game routines with masked library shapes
are kept for the same reason. MAIN library routines rebuilt from C (`SetDrawMove`, `CdIntToPos`, ...)
follow the documented `docs/SDK.md` rule: they lie inside the `sdk_library` range and are
categorized there.

US ByteMatch is now 533,220 code bytes over 2,516 placements. Regional overlays are 378
functions / 62,868 bytes (`SCES_036.97`: 381 / 63,716).

## Twin round 6 (SF1 `3efe2ed`, SF2 `6a9c0dd`)

The shape hits for the original and re-split inventories were re-joined against the refreshed
SF1/SF2 manifests. Only SF2 contributed new sourced twins. 12 SF3 bodies (4,296 bytes) compile
exactly from the SF2 sources under SF3's include tree. None is contained in a PsyQ 4.4 library
`.text` section.

| SF3 site | Name | Bytes | SF2 twin |
|---|---|---:|---|
| MAIN `0x8005E8B8` | `InterfaceWeaponSelect` | 1,204 | `InterfaceWeaponSelect` (adapted) |
| MAIN `0x8009AE2C` | `LOSGetSortOrder` | 584 | `LOSGetSortOrder` |
| MAIN `0x80016BD4` | `sf_func_80016BD4` | 504 | `sf_func_80016778` |
| MAIN `0x80076778` | `sf_func_80076778` | 336 | `sf_func_80074288` |
| INIT `+0x9E38` | `InitFunction_09E38` | 352 | `init_09CB0` |
| INIT `+0x1CA4` | `InitFunction_01CA4` | 204 | `init_01D44` |
| MENU `+0x2438`, MENU2 `+0x23A0` | `MenuFunction_02438`, `MenuFunction_023A0` | 2 x 204 | `menu_02214` |
| MENU `+0x63C0`, MENU2 `+0x6010` | `MenuFunction_063C0`, `MenuFunction_06010` | 2 x 140 | `menu_06178` (adapted) |
| TITLE `+0x4B28`, TITLE2 `+0x55FC` | `iSetupLevel` | 2 x 212 | `iSetupLevel` (adapted) |

"Adapted" sources change only constants that the retail diff pins down. SF3's `iSetupLevel` builds
19 entries and selects interface mode 10 (SF2: 21 and 9). `menu_06178` tests the menu-global flag
at `+16000` (SF2 `+13672`). In `InterfaceWeaponSelect`, interface fields from `+0x64` sit 4 bytes
later, the gobj sub-object fields are at `+0xE4`/`+0xF4` (SF2 `+0xCC`/`+0xDC`), and the
weapon-select codes are 41/42 (SF2 35/36).

US ByteMatch is now 537,516 code bytes over 2,528 placements; shared MAIN C is 1,831 functions /
396,176 bytes. Regional overlays are 384 functions / 64,256 bytes (`SCES_036.97`: 387 / 65,104).

## Claude round 1 (SF2 `637040a`)

First Claude-era round: two matcher branches (`claude/sf3-match-main`, `claude/sf3-match-ovl`)
gated and published together. 10 exact C placements, 6,164 bytes. Every body was checked for
PsyQ 4.4 containment (none).

| SF3 site | Name | Bytes | Basis |
|---|---|---:|---|
| MAIN `0x800AA808` | `iTextUpdateWindow` | 1,084 | SF2 twin `sf_func_800A7BD4` (round 14); `--expand-div` |
| MAIN `0x8003E0C4` | `PlayerChangeWpnCAS` | 968 | SF2 twin `sf_func_8003D1CC` (adapted) |
| MAIN `0x8006DEB4` | `iMovementWorldRelative` | 764 | SF2 twin `sf_func_8006BA44`; re-split piece of `sub_8006DB90` |
| MAIN `0x80041DA0` | `PlayerReinit` | 580 | SF2 twin `sf_func_80040CBC` (adapted) |
| MAIN `0x80062B00` | `iAnimateFade` | 528 | SF2 twin `sf_func_80060798` (adapted); re-split piece of `sub_80062740` |
| MAIN `0x80052424` | `iJoystickRescaleDirectionalInput` | 488 | SF2 twin `sf_func_80050EC4` |
| MAIN `0x8001AC10` | `EGSDisplayHAnimate` | 436 | SF2 twin `EGSDisplayHAnimate` |
| MENU `+0xE9C` | `iDrawInstructions` | 444 | Own reconstruction (the parked `ne9c` near miss), grouped with `MenuMapSection_0E38` so the 544-byte `.text` is the retail allocation; one documented local register hint (`$3`) |
| MENU `+0x2504`, MENU2 `+0x246C` | `iChangeGeneric` | 2 x 436 | SF2 MAP order; grouped with `MenuFunction_02438` / `MenuFunction_023A0` (640-byte `.text` each) |

MAIN names come from the SF2 prototype SYPHON.MAP (disc4 PSRM0135.10) through the unique best
opcode-shape twin of each SF3 body. `MenuFunction_02438`/`MenuFunction_023A0` are SF2
`iHandleOffScreen` by map order (rename not done yet).

US ByteMatch is now 543,680 code bytes over 2,538 placements; shared MAIN C is 1,838 functions /
401,024 bytes. Regional MAIN grew by the 7 MAIN functions in every version (`SCES_036.97`: 1,642 /
341,932); regional overlays 385 functions / 65,028 bytes (`SCES_036.97`: 388 / 65,876).

## Claude round 2 (match-main `ea13045`..`9fbf7bd`, match-ovl `d9ebf24`..`b9f5bb9`)

95 exact placements, 59,464 bytes: 35 MAIN routines (24,232 bytes; 33 C and 2 hand-written
assembly) and 60 overlay C placements (35,232 bytes). Every body was checked for PsyQ 4.4
containment (none). `DecDCTvlcBuild3`/`DecDCTvlc3` are credited as game assembly: no 4.4
full-body or 32-byte-window hit, LIBPRESS 4.4 has no `3` routines, and both SF2's map and SF3
place them inside game code far below the library block (evidence on the rows). Several sources
were regrouped by match-ovl so the whole emitted `.text` equals the retail allocation (for
example `iSetSelection` moved into `title_function_00944.c`; MENU `iMenuStart` into
`menu_i_menu_text_finally_here.c`). "pad N" marks rows accepted under the new
unowned-alignment-pad rule (see [BYTEMATCH.md](BYTEMATCH.md)); credit is the routine's own size.

The same round introduces that rule: `tools/verify_alignment_pad.py` and a `match_shared.py`
check, and flags 1,540 sources that were already credited with such a pad (no credit change).

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8002203C` | `ReadController` | 2,204 | C; pad 4 |
| MAIN `0x80085CDC` | `NPCLosUpdateOtherStuff` | 1,708 | C; pad 4 |
| MAIN `0x800C4A08` | `DecDCTvlc3` | 1,288 | hand-written asm |
| MAIN `0x800668F0` | `WeaponSubRound` | 1,200 | C |
| MAIN `0x800424EC` | `GameCamDeathViewCASAnimCB` | 1,144 | C; pad 8 |
| MAIN `0x80034638` | `iGameCameraUpdateTargetCircleAngle` | 1,096 | C; pad 8 |
| MAIN `0x80058608` | `_LOSPoint2Point` | 992 | C |
| MAIN `0x80033700` | `GameCameraUpdateLeadAndWatchOffsets` | 988 | C; pad 4 |
| MAIN `0x8003C7C0` | `PlayerFootCB` | 892 | C; pad 4 |
| MAIN `0x8008355C` | `NPCTryToDeactivate` | 796 | C; pad 4 |
| MAIN `0x8007061C` | `ParticleTaser` | 796 | C; pad 4 |
| MAIN `0x80072048` | `ParticleHitFlakJacket` | 792 | C; pad 8 |
| MAIN `0x800830B4` | `NPCCheckGenerators` | 792 | C; pad 8 |
| MAIN `0x80033ADC` | `iGameCameraUpdateTargetOffsetAngle` | 748 | C; pad 4 |
| MAIN `0x8002AEAC` | `SysInit` | 652 | C; pad 4 |
| MAIN `0x8002BE6C` | `SysLoadOverlay` | 616 | C; pad 8 |
| MAIN `0x8003C590` | `PlayerLandCASAnimCB` | 560 | C |
| MAIN `0x8001778C` | `EGSDisplaySetAlternateViewpoint` | 556 | C; pad 4 |
| MAIN `0x8002D608` | `GameSysMoveOther` | 544 | C |
| MAIN `0x800B0BE0` | `SaveMemoryCardLoaded` | 516 | C; pad 12 |
| MAIN `0x80031CC0` | `iGameCameraVector_CameraRelativeToWorldRelative` | 508 | C; pad 4 |
| MAIN `0x80069398` | `iMovementGobjUpdateExtendedBodyInfo` | 488 | C; pad 8 |
| MAIN `0x80074394` | `ParticleSparkShower` | 476 | C; pad 4 |
| MAIN `0x80052ABC` | `iJoystickUpdateStrafeState` | 476 | C; pad 4 |
| MAIN `0x8002BA50` | `SysLoadData` | 464 | C |
| MAIN `0x800AA10C` | `iTextStringRect` | 424 | C; pad 8 |
| MAIN `0x8004AAF0` | `sf_func_8004AAF0` | 408 | C; pad 8 |
| MAIN `0x800228D8` | `EGSDeviceControllerPoll` | 392 | C; pad 8 |
| MAIN `0x80038BD4` | `iGameCameraScriptedCamGetPathFromGobj` | 372 | C; pad 12 |
| MAIN `0x80022BCC` | `EGSDeviceControllerVibrate` | 348 | C; pad 4 |
| MAIN `0x8005A33C` | `iInterfaceThreatAdd` | 312 | C; pad 8 |
| MAIN `0x800529A0` | `iJoystickModifyVirtualStickTurn` | 284 | C; pad 4 |
| MAIN `0x8003570C` | `iGameCameraUpdateShake` | 200 | C; pad 8 |
| MAIN `0x8005DEF8` | `iInterfaceCountdownPlace` | 124 | C; pad 4 |
| MAIN `0x800C49BC` | `DecDCTvlcBuild3` | 76 | hand-written asm |
| INIT `+0x146C` | `iLevFileParameters` | 380 | C |
| INIT `+0x15E8` | `iLevFileUseStrings` | 324 | C |
| INIT `+0x172C` | `iLevFileLockStrings` | 260 | C; pad 12 |
| INIT `+0x1830` | `iLevFileObjectStrings` | 260 | C; pad 12 |
| INIT `+0x1934` | `iLevFileNpcStrings` | 288 | C |
| INIT `+0x1A54` | `iLevFileUseObjectSounds` | 308 | C |
| INIT `+0x1B88` | `iLevFileAmbientObjectSounds` | 284 | C |
| INIT `+0x1F78` | `iLevFileEOLMSounds` | 220 | C |
| INIT `+0x3FCC` | `LevelLoadCallback` | 356 | C |
| INIT `+0x4130` | `iProgressSetValue` | 104 | C |
| INIT `+0xCF7C` | `InterfaceCreate` | 2,000 | C |
| INIT `+0xEF14` | `CameraInit` | 288 | C |
| INIT `+0xFFC4` | `SysInitMenuSoundBank` | 296 | C; pad 8 |
| MENU `+0x178C` | `iMenuQueryDirect` | 260 | C; pad 12 |
| MENU `+0x1D44` | `iExecuteMain` | 228 | C; pad 12 |
| MENU `+0x1F78` | `iExecuteOption` | 212 | C |
| MENU `+0x26B8` | `iChangeMain` | 684 | C; pad 4 |
| MENU `+0x32A4` | `iChangeWeapon` | 456 | C; pad 8 |
| MENU `+0x3678` | `iLeaveCentering` | 288 | C |
| MENU `+0x4050` | `iMenuSetController` | 692 | C; pad 12 |
| MENU `+0x5264` | `iWeaponLoader` | 492 | C |
| MENU `+0x5450` | `iSetupWeapon` | 636 | C |
| MENU `+0x5EDC` | `iSetupObjectives` | 744 | C |
| MENU `+0x61C4` | `iSetupParameters` | 508 | C |
| MENU `+0x644C` | `iSetupCentering` | 460 | C |
| MENU `+0x68AC` | `iInitializeController` | 388 | C; pad 12 |
| MENU `+0x6DA0` | `MenuFunction_06DA0` | 92 | C |
| MENU `+0x6DFC` | `iMenuMoveCursor` | 772 | C |
| MENU `+0x712C` | `iMenuJoystickHandle` | 2,920 | C |
| MENU `+0x829C` | `iMenuStop` | 1,092 | C; pad 12 |
| MENU `+0x8778` | `iMenuGenericStart` | 1,108 | C; pad 12 |
| MENU `+0x8BCC` | `MenuExecute` | 400 | C |
| MENU2 `+0xE7C` | `iDrawInstructions` | 444 | C; pad 4 |
| MENU2 `+0x172C` | `iMenuQueryDirect` | 260 | C; pad 12 |
| MENU2 `+0x2620` | `iChangeMain` | 684 | C; pad 4 |
| MENU2 `+0x320C` | `iChangeWeapon` | 456 | C; pad 8 |
| MENU2 `+0x35E0` | `iLeaveCentering` | 288 | C |
| MENU2 `+0x3F90` | `iMenuSetController` | 692 | C; pad 12 |
| MENU2 `+0x4EC8` | `iWeaponLoader` | 484 | C |
| MENU2 `+0x50AC` | `iSetupWeapon` | 628 | C |
| MENU2 `+0x5B2C` | `iSetupObjectives` | 744 | C |
| MENU2 `+0x5E14` | `iSetupParameters` | 508 | C |
| MENU2 `+0x609C` | `iSetupCentering` | 460 | C |
| MENU2 `+0x649C` | `iInitializeController` | 388 | C; pad 12 |
| MENU2 `+0x69EC` | `iMenuMoveCursor` | 772 | C |
| MENU2 `+0x6D1C` | `iMenuJoystickHandle` | 2,780 | C |
| MENU2 `+0x77F8` | `iMenuTextFinallyHere` | 396 | C |
| MENU2 `+0x7984` | `iMenuAllocate` | 944 | C |
| MENU2 `+0x7DFC` | `iMenuStop` | 1,092 | C; pad 12 |
| MENU2 `+0x82D8` | `iMenuGenericStart` | 1,108 | C |
| TITLE `+0x560` | `AnimateMemCardScreen` | 488 | C |
| TITLE `+0x748` | `AnimateLevel` | 508 | C |
| TITLE `+0xD10` | `TitleFunction_00D10` | 776 | C; pad 8 |
| TITLE `+0x4BFC` | `iInitializeTitle` | 300 | C |
| TITLE `+0x5350` | `iUpdateNewGame` | 412 | C; pad 4 |
| TITLE `+0x61D4` | `TitleFunction_061D4` | 596 | C; pad 12 |
| TITLE2 `+0x1410` | `AnimateLevel` | 508 | C; pad 4 |
| TITLE2 `+0x9358` | `Title2Function_09358` | 320 | C |
| TITLE2 `+0xB018` | `iSetupMpOptions` | 228 | C; pad 12 |
| TITLE2 `+0xB6E4` | `Title2Function_0B6E4` | 168 | C; pad 8 |

US ByteMatch is now 603,144 code bytes over 2,633 placements (MAIN code 491,340, of which
37,368 hand-written assembly; overlay code 111,804). `config/shared_functions.json` holds
1,873 rows / 425,256 bytes (C and assembly).
Regional MAIN: `SCES_036.97` 1,673 functions / 363,800 bytes, the other versions 1,639-1,640; regional overlays `SCES_036.97` 376 / 64,020, others 368 / 61,384.

## Claude round 3 (match-main `893a562`..`cabb738`, match-ovl `86a67eb`..`79e64ee`) and two audits

26 new exact placements, 19,584 bytes: 7 MAIN C routines (5,912 bytes) and 19 overlay C placements
(13,672 bytes). Every body passed the PsyQ 4.4 containment check (none). "pad N" marks rows accepted
under the unowned-alignment-pad rule; credit is the routine's own size. `InitFunction_05894` joins
`AnimateLoadingScreen` in one 672-byte whole allocation, so `AnimateLoadingScreen` lost its pad flag.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8003879C` | `iGameCameraFixUpLastPathPointOfScriptedCamera` | 1,080 | C; pad 8 |
| MAIN `0x8007793C` | `ParticleDisplayPolyFlat` | 968 | C; pad 8 |
| MAIN `0x800775E4` | `ParticleDisplayLine` | 856 | C; pad 8 |
| MAIN `0x80077250` | `ParticleUpdateMovement` | 844 | C; pad 4 |
| MAIN `0x80078B94` | `ParticleUpdateShell` | 768 | C |
| MAIN `0x8006EFBC` | `ParticleFree` | 720 | C |
| MAIN `0x800519A8` | `JoystickGobjShouldCollideWithEdges` | 676 | C; pad 12 |
| INIT `+0x2E7C` | `iLevelLoadStringDatFile` | 304 | C |
| INIT `+0x3000` | `iLevelLoadDatFile` | 252 | C |
| INIT `+0x30FC` | `iLoadCommonDatFile` | 252 | C; pad 8 |
| INIT `+0x36F8` | `InitFunction_036F8` | 1,568 | C |
| INIT `+0x3D18` | `AllocateGOBJ` | 416 | C |
| INIT `+0x5738` | `FinishSettingUpGameObjects` | 348 | C; pad 4 |
| INIT `+0x5894` | `InitFunction_05894` | 420 | C |
| INIT `+0xB078` | `iPlayerCollisionInit` | 740 | C; pad 12 |
| TITLE `+0x1DDC` | `iSaveCheats` | 756 | C; pad 12 |
| TITLE `+0x20D0` | `iLoadSettingsComplete` | 616 | C; pad 8 |
| TITLE `+0x4028` | `iExecuteNewGame` | 564 | C; pad 12 |
| TITLE `+0x56AC` | `TitleFunction_056AC` | 812 | C; pad 4 |
| TITLE2 `+0x1C0C` | `Title2Function_01C0C` | 880 | C |
| TITLE2 `+0x8104` | `Title2Function_08104` | 920 | C |
| TITLE2 `+0x849C` | `Title2Function_0849C` | 760 | C |
| TITLE2 `+0x8794` | `Title2Function_08794` | 1,668 | C; pad 12 |
| TITLE2 `+0x9498` | `Title2Function_09498` | 488 | C |
| TITLE2 `+0x9680` | `Title2Function_09680` | 408 | C |
| TITLE2 `+0xB78C` | `iProgramMpController` | 1,500 | C; pad 4 |

**Renames (no bytes):** MENU `MenuFunction_07E20` -> `iMenuAllocate`; MENU `MenuFunction_02438` and
MENU2 `MenuFunction_023A0` -> `iHandleOffScreen`; MENU2 `MenuUpdate` -> `MenuExecute`; INIT
`InitFunction_01CA4` -> `iLevFileFootSounds`; TITLE2 `Title2Function_09358` -> `iTitleLeave`
(evidence in each row's `name_source`). Not applied: TITLE `TitleFunction_01D94` -> `iSaveComplete`,
because that name already labels TITLE `0x801526B4`.

**Audit: 8-byte MAIN routines.** Nine rows (72 bytes) are de-credited by the unique-identity rule: seven bare
`jr ra; nop` stubs (`ssNearestChainNop`, `ssDo`, `ssNpcRadarBlink`, `NPCDamagedByPC`,
`NPCFlashlightToggle`, `GameSysFrameInit`, `PlayerFailMission`), plus `ssXAIsDone` (`return 0`, 42
occurrences) and `iGameCameraModeInit` (`return 1`, 13 occurrences). Nine MAIN rows and INIT
`InitFunction_02FAC` stay. Each has real content, and every occurrence of its body is credited.

**Audit: library code credited as game C.** Eleven MAIN rows (860 bytes) were PsyQ routines. Seven of them
(688 bytes) are now credited in SDK scope (`config/sdk_functions.json`, linked from the 4.4 LIB objects):
`GsInitCoordinate2`, `SetDrawMove`, `CheckCallback`, `CdLastPos`, `TransposeMatrix`, `CdIntToPos`,
`CdPosToInt`. The other four (172 bytes) are de-credited: `AddPrim`, `GetTPage`, `TransMatrix` and
`GetVideoMode` equal the start of the 4.4 routine of the same name, but the 4.4 `.text` is longer, so SF3's
library release cannot be linked from 4.4.

`tools/audit_main_library.py` (in CI through `tests/test_audit_main_library.py`) now fails any MAIN row that:
* overlaps an SDK-scope routine;
* has the name or address of a PsyQ routine in the SF2 map; or
* sits in a PsyQ run without recorded evidence.

Locally (`--lib`) it also byte-scans every MAIN row and overlay credit. Two rows are kept as 989snd game code,
each with its evidence recorded: `snd_CDPosToLong` and `snd_GetDopplerPitchMod`.

**Regional tools.**
* `match_regional_overlays.py` credits the unchanged members of a grouped source when another member
  changed in the region (rows `group_member`/`group_offset`). This undoes round 2's shrink of the PAL
  overlay ledgers.
* `match_regional.py` now rebuilds routines that have a switch jump table (the regional `.rdata` address
  is decoded from the routine's own HI16/LO16 sites, and the linked table must equal the regional bytes) or
  link-time constants. It no longer reports these as `us_rebuild_differs` / `non_text_relocations`.
US ByteMatch is now 622,484 / 1,150,196 code bytes (54.12%) over 2,646 placements; `config/shared_functions.json` holds 1,860 rows / 430,236 bytes, overlay C credits 517 / 124,872 bytes, SDK scope 262 routines / 66,824 bytes.
Regional MAIN: `SCES_036.97` 1,692 functions / 383,524 bytes, the other versions 1,654-1,655; regional overlays `SCES_036.97` 399 / 73,680, others 395 / 71,688.

## Claude round 4 (match-main `b172e1a`..`fb15a71`, match-ovl `5f114ca`..`2de774c`)

37 new exact placements, 18,388 bytes: 7 MAIN C routines (5,668 bytes; three are 989snd driver routines, which
are decompiled as game code) and 30 overlay C placements (12,720 bytes). Every body passed the PsyQ 4.4
containment check (none). match-ovl regrouped the INIT level-file readers into whole allocations
(`init_i_lev_file_subobjectives.c`, 2,688 bytes; `iLevFileFootSounds` + `iLevFileInitSounds`, 464 bytes), so the
LockStrings/ObjectStrings/InitSounds pad flags are dropped. No bytes changed.

**Evidenced link-time constants.** `match_shared` now accepts an `absolute_symbols` entry only when it meets all
of these:
* the value is non-zero, word-aligned and below `0x00200000`;
* the value is used only to materialise it;
* the row records its identity in `absolute_symbols_evidence`.

`tests/test_absolute_symbols.py` covers these rules, and the regional overlay tool decodes the constants per region.
INIT `ClearHeapBelow` uses one: `0x00011DB0` is exactly the size of `BIN/INIT.OVL`. Retail loads it with a
`lui`/`addiu` %hi/%lo split, which a C literal never produces, and it does so here and at `0x801B3120`.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800FD278` | `sf_func_800FD278` | 1,020 | C; pad 4 |
| MAIN `0x8010128C` | `snd_MIDINoteOn` | 1,004 | C; pad 4 |
| MAIN `0x80048E70` | `ObjectTeleportPlayer` | 908 | C; pad 4 |
| MAIN `0x800AC2C4` | `FriendlyGobjGetReferenceY` | 900 | C; pad 12 |
| MAIN `0x80072360` | `ParticleInitEffectTexture` | 800 | C |
| MAIN `0x80072914` | `ParticleExplosion` | 660 | C; pad 12 |
| MAIN `0x800FFC3C` | `snd_StartVoiceAllocation` | 376 | C; pad 8 |
| INIT `+0x524` | `LevelLoadWorldBin` | 868 | C |
| INIT `+0x888` | `iLevelLoadDatFileInit` | 684 | C |
| INIT `+0xC54` | `iLevFileTextures` | 664 | C |
| INIT `+0xEEC` | `iLevFileBriefing` | 372 | C |
| INIT `+0x1060` | `iLevFileObjectives` | 452 | C |
| INIT `+0x1224` | `iLevFileSubobjectives` | 584 | C |
| INIT `+0x2198` | `iLevFileMovieData` | 212 | C |
| INIT `+0x226C` | `iCmnFileStringTable` | 688 | C |
| INIT `+0x251C` | `iCmnFileItemStringTable` | 404 | C; pad 8 |
| INIT `+0x4654` | `ClearHeapBelow` | 104 | C; pad 8 |
| INIT `+0x637C` | `iFinishAssociatedFireInit` | 264 | C; pad 8 |
| INIT `+0x6484` | `iObjectAssociatedFireObjectModelCheck` | 352 | C |
| INIT `+0x7930` | `INTERACTObjInit` | 640 | C |
| INIT `+0x7CE0` | `LIGHTObjInit` | 500 | C; pad 12 |
| INIT `+0x8924` | `InitFunction_08924` | 160 | C |
| INIT `+0x8F18` | `SOUNDObjInit` | 336 | C |
| INIT `+0x9648` | `InitFunction_09648` | 116 | C; pad 12 |
| INIT `+0xA754` | `WeaponInit` | 452 | C; pad 12 |
| INIT `+0xC13C` | `ParticleInit` | 756 | C; pad 12 |
| INIT `+0xDF6C` | `FindMasterAnim` | 396 | C |
| INIT `+0xE12C` | `EGSAnimCreateHMDCache` | 676 | C; pad 12 |
| INIT `+0xF034` | `InitFunction_0F034` | 212 | C; pad 12 |
| TITLE `+0x26E4` | `TitleFunction_026E4` | 268 | C; pad 4 |
| TITLE `+0x2D98` | `TitleFunction_02D98` | 384 | C |
| TITLE `+0x3A30` | `TitleFunction_03A30` | 396 | C; pad 4 |
| TITLE `+0x3D30` | `TitleFunction_03D30` | 368 | C |
| TITLE2 `+0x36B8` | `Title2Function_036B8` | 268 | C; pad 4 |
| TITLE2 `+0x3928` | `Title2Function_03928` | 388 | C; pad 12 |
| TITLE2 `+0x4954` | `Title2Function_04954` | 368 | C |
| TITLE2 `+0x7894` | `Title2Function_07894` | 388 | C; pad 12 |
US ByteMatch is now 640,872 / 1,150,196 code bytes (55.72%).
Regional MAIN: `SCES_036.97` 1,699 functions / 389,192 bytes, the other versions 1,661-1,662; regional overlays `SCES_036.97` 416 / 80,412, others 412 / 78,420.

## Claude round 5 (match-main `5627b44`..`2a4f21f`, match-ovl `976d226`..`c4c054d`)

22 new exact placements, 15,812 bytes: 13 MAIN C routines (11,632 bytes; `snd_ProcessMIDITick` and
`snd_AMEFunction` are 989snd driver routines, decompiled as game code) and 9 TITLE/TITLE2 overlay C placements
(4,180 bytes). Every body passed the PsyQ 4.4 containment check (none). The batch was screened for forcing: no new
`volatile`, no empty `__asm__` barriers, no compiler extra flags.

**Renames (no bytes):**
* TITLE `TitleFunction_01D94` -> `iSaveComplete`. The wrong `iSaveComplete` label on TITLE `0x801526B4` /
  TITLE2 `0x80153654` in `title_card_write_file.c` and the peer rows is now `iTitleOpenWindowB`.
* INIT `InitFunction_05894` -> `LevelSpecificInit` (shape-identical SF2 twin).

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800FDE9C` | `snd_AMEFunction` | 2,472 | C; pad 8 |
| MAIN `0x80100B2C` | `snd_ProcessMIDITick` | 1,816 | C; pad 8 |
| MAIN `0x80059730` | `iInterfaceThreatMaxFlash` | 960 | C |
| MAIN `0x80017200` | `EGSDisplayRegisterDamage` | 908 | C; pad 4 |
| MAIN `0x80049CB0` | `iSniperClearMode` | 820 | C; pad 12 |
| MAIN `0x8006DB90` | `iMovementGobjTurn` | 804 | C; pad 12 |
| MAIN `0x80059AF0` | `iInterfaceThreatBlink` | 776 | C; pad 8 |
| MAIN `0x8007DC4C` | `sf_func_8007DC4C` | 692 | C; pad 12 |
| MAIN `0x80074C74` | `particleGlassTexture` | 680 | C; pad 8 |
| MAIN `0x80018728` | `sf_func_80018728` | 580 | C; pad 12 |
| MAIN `0x800489D8` | `ObjectSetSectorLighting` | 428 | C; pad 4 |
| MAIN `0x80012B88` | `EGSDisplayBuildPoly4FT` | 372 | C; pad 12 |
| MAIN `0x80024494` | `EGSMathINT_SolveLinear2VectorEquationForParameters` | 324 | C; pad 12 |
| TITLE `+0x2954` | `TitleFunction_02954` | 436 | C; pad 12 |
| TITLE `+0x2B08` | `iCardCheckError` | 656 | C |
| TITLE `+0x59D8` | `TitleFunction_059D8` | 396 | C; pad 4 |
| TITLE2 `+0x3AAC` | `iCardCheckError` | 656 | C |
| TITLE2 `+0x3D3C` | `Title2Function_03D3C` | 404 | C; pad 12 |
| TITLE2 `+0x4730` | `Title2Function_04730` | 512 | C |
| TITLE2 `+0x59F4` | `Title2Function_059F4` | 164 | C |
| TITLE2 `+0x5A98` | `Title2Function_05A98` | 492 | C |
| TITLE2 `+0x6704` | `Title2Function_06704` | 464 | C |
US ByteMatch is now 656,684 / 1,150,196 code bytes (57.09%).
Regional MAIN: `SCES_036.97` 1,711 functions / 398,352 bytes, the other versions 1,671-1,672; regional overlays `SCES_036.97` 421 / 82,384, others 417 / 80,392.


## Claude round 6 (match-main `183880b`, `a3bbc20`; match-ovl `cbf4033`, `e1e6ecd`, `00be5a6`, `3b1537c`)

22 new exact placements, 12,836 bytes: 6 MAIN C routines (4,420 bytes; all game C, no 989snd) and 16 INIT/MENU/MENU2/TITLE/TITLE2
overlay C placements (8,416 bytes). No hand-written asm, SDK or data in this round. Every body passed the PsyQ 4.4
containment check (none). Screened for forcing: no new `volatile`, no empty `__asm__` barriers, no compiler extra flags;
one documented register hint (`Title2Function_07A18`, kept from its SF2 twin). The duplicate INIT `ClearHeapBelow` row
in `e1e6ecd` was dropped (credited since round 4).

**Evidence checks (publisher, from the retail disassembly):**
* `sf_func_8004B438` (MAIN `0x8004B438`): retail has a 40-byte frame with `x` at `sp+16`, `y` at `sp+20` and
  s0/s1/s2/ra saved at `sp+24..36`. When the aim record's mode word is set it stores the 16-byte record at
  `sp+16..28` and `sp+20..32`, i.e. over `y` and the s0/s1/s2 save slots. The frame has only 8 bytes of locals, so
  the 16-byte copy into a 4-byte local is the original code's overrun; the row carries `original_stack_overrun_evidence`.
* INIT `SysInitSound` (`retained_unused_local_evidence`): SF3 retail `0x8016E60C` has a 64-byte frame, the hog
  handle at `sp+0x30` and `sp+0x10..0x2F` never accessed; the SF1 prototype `SysInitSound` (`SCUS_942.40`
  `0x8006A100`) does `strcpy`/`strlen` into a buffer at `sp+0x10` and stores `'H'` at `sp+0x0F+len` with the hog
  at `sp+0x30`. The unreferenced `vhName[32]` is the original buffer, so the row is credited.

**Renames (no bytes):** MENU `MenuTimedAmbientSound_3D00` and MENU2 `MenuFunction_03C40` -> `iMenuVolumeSfx`
(SF2 map: the 212-byte routine right after `iMenuSetOption`; the credited `iMenuOptionChange` already links MENU
`0x8014A650` as `iMenuVolumeSfx`).

**Tools:** `match_regional_overlays.py` now rebuilds overlay routines with switch jump tables the way
`match_regional.py` does for MAIN (`.rdata` address decoded from the local HI16/LO16 sites, linked table compared with
the regional bytes, `rdata_address` recorded in the ledger row and used by `--verify`).

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800564AC` | `iJoystickHandleLongJump` | 936 | C; pad 8 |
| MAIN `0x8004FE38` | `iTargetGobjGetRandomNearbyPoint` | 932 | C; pad 12 |
| MAIN `0x8006E6E4` | `MovementLongJumpCASAnimCB` | 884 | C; pad 12 |
| MAIN `0x8006D548` | `iMovementCharacterRelative` | 828 | C; pad 4 |
| MAIN `0x8004B438` | `sf_func_8004B438` | 532 | C; pad 12 |
| MAIN `0x80063224` | `sf_func_80063224` | 308 | C; pad 12 |
| INIT `+0xC9D0` | `ScriptInit` | 476 | C; pad 4 |
| INIT `+0xFC94` | `SysInitSound` | 816 | C |
| MENU `+0x3AE8` | `iMenuSetOption` | 536 | C |
| MENU `+0x66AC` | `MenuFunction_066AC` | 236 | C |
| MENU2 `+0x3A28` | `iMenuSetOption` | 536 | C |
| TITLE `+0x316C` | `TitleFunction_0316C` | 788 | C; pad 12 |
| TITLE `+0x3BBC` | `TitleFunction_03BBC` | 336 | C |
| TITLE `+0x4408` | `iChangeChooser` | 256 | C |
| TITLE `+0x45FC` | `iChangeNamer` | 540 | C |
| TITLE `+0x4880` | `iSetupChooser` | 608 | C |
| TITLE2 `+0x4124` | `Title2Function_04124` | 940 | C; pad 4 |
| TITLE2 `+0x4EDC` | `iChangeChooser` | 256 | C |
| TITLE2 `+0x50D0` | `iChangeNamer` | 540 | C |
| TITLE2 `+0x5354` | `iSetupChooser` | 608 | C |
| TITLE2 `+0x7A18` | `Title2Function_07A18` | 484 | C; pad 12 |
| TITLE2 `+0xAD40` | `iModifyMpPlayer` | 460 | C; pad 4 |
US totals after this round: 669,520 / 1,150,196 exact code bytes (58.21%), 2,727 placements; shared_functions 1,886 rows / 451,956 B; overlay C 572 / 150,188 B; SDK 262 / 66,824 B.
Regional MAIN: `SCES_036.97` 1,717 functions / 402,772 bytes, the other versions 1,676-1,677; regional overlays `SCES_036.97` 449 / 96,240, others 445 / 94,248.

## Claude round 7 (match-main `6fd21b5`, `d3e7db8`, `316c6a9`; match-ovl `ce56d39`, `743cce0`)

18 new exact placements, 14,528 bytes: 9 MAIN C routines (8,048 bytes) and 9 MENU/MENU2/TITLE/TITLE2 overlay C
placements (6,480 bytes), integrated by the main session from Claude's unpushed integrator commits (fetched read-only,
rebuilt exact, full gate passed). No hand-written asm, SDK or data. Screened for forcing: no `volatile`, no empty
`__asm__` barriers, no invented flags. Existing authenticated settings only: `--expand-div` on `iDrawTargetCursor`
(retail divide trap checks), `-G8 --dont-force-G0` on `CameraPrepareForDisplay` (plus `--absolute-externs`) and
`SysPlaySong`. One documented register hint (`GobjLOSLoop`, the sector node in `$18`); the `__asm__` names in
`iDrawGrenadeCursor` are symbol aliases only.

**Held:** `iMovementGobjLean` (claude/sf3-match-main `99fe6fc`, 780 bytes) is not integrated. Its exact rebuild
depends on `else r.lim = r.lim;`, a self-assignment whose only effect is to make gcc emit retail's second store; no
reading of the routine needs it, so it is treated as a compiler-steering construct, not a reconstruction.
**Update (Copilot round 12):** accepted by user decision. Retail really stores the unclamped value twice (in the
branch delay slot and again in the in-range else arm), so the integrated source repeats the real assignment
(`else lim.a = -vel.vy * 4;`) instead of the `r.lim = r.lim` self-assignment. The exception covers only stores
that retail actually duplicates; the general rule against steering self-assignments still applies.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8005BFD0` | `iDrawTargetCursor` | 1,336 | C; pad 8 |
| MAIN `0x800BAA48` | `iCollisionAddFaceToList` | 1,164 | C; pad 4 |
| MAIN `0x8005CDA0` | `iDrawGrenadeCursor` | 1,040 | C |
| MAIN `0x8009B074` | `InitBxv2` | 1,008 | C |
| MAIN `0x8009A0D0` | `CobjHandleHotBox` | 988 | C; pad 4 |
| MAIN `0x800BD298` | `iFriendlyGobjClassifyEdge` | 848 | C |
| MAIN `0x8009CB28` | `GobjLOSLoop` | 816 | C |
| MAIN `0x8008FA58` | `SysPlaySong` | 640 | C |
| MAIN `0x80031A48` | `CameraPrepareForDisplay` | 208 | C |
| TITLE `0x80156548` | `iTitleJoystick` | 1,112 | C; pad 8 |
| TITLE `0x80151D80` | `iTitleStart` | 812 | C |
| TITLE `0x80153DD0` | `iLoadTitleSprites` | 656 | C |
| TITLE `0x80155A10` | `iUpdateTitle` | 604 | C; pad 4 |
| TITLE2 `0x80152DA8` | `iTitleStart` | 776 | C; pad 8 |
| MENU `0x8014D3C0` | `iFlashMapMarkers` | 816 | C |
| MENU `0x80149E0C` | `iRemoveMaps` | 444 | C; pad 4 |
| MENU2 `0x8014CFB0` | `iFlashMapMarkers` | 816 | C |
| MENU2 `0x80149D74` | `iRemoveMaps` | 444 | C; pad 4 |
US totals after this round: 684,048 / 1,150,196 exact code bytes (59.47%), 2,745 placements; shared_functions 1,895 rows / 460,004 B.
Regional MAIN: `SCES_036.97` 1,726 functions / 410,820 bytes, the other versions 1,682-1,684 (`iDrawTargetCursor` and
`iDrawGrenadeCursor` differ in the PAL language builds); regional overlays `SCES_036.97` 453 / 99,544, others 449 / 97,552
(`iLoadTitleSprites` recorded as `link_failed` regionally).

## Copilot round 8

5 new exact MAIN C placements, 3,656 bytes, fresh C from the SF3 disassembly (SF1 shapes used as guides where
they exist). No hand-written asm, SDK or data. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no
invented flags. Existing authenticated settings only: `--expand-div` on `WeaponDetermineGrenadeInitialVelocity`
(retail divide trap checks). Two documented local register hints in `iJoystickUpdateRetreatState` (`$6`, `$4`).
`iMovementGobjUpdateCASBeforeDisplay` keeps a documented 72-byte local array that retail reserves in its frame but
never reads.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8006CC54` | `iMovementGobjUpdateCASBeforeDisplay` | 860 | C; pad 4 |
| MAIN `0x80041688` | `WeaponDetermineGrenadeInitialVelocity` | 840 | C; pad 8 |
| MAIN `0x800493B4` | `VIRTUALObjDispatch` | 792 | C; pad 8 |
| MAIN `0x80074F1C` | `ParticleBuildGlass` | 716 | C; pad 4 |
| MAIN `0x800559C4` | `iJoystickUpdateRetreatState` | 448 | C |
US totals after this round: 687,704 / 1,150,196 exact code bytes (59.79%), 2,750 placements; shared_functions 1,900 rows / 463,660 B.
Regional MAIN: `SCES_036.97` 1,731 functions / 414,476 bytes, the other versions 1,687-1,689; regional overlays unchanged.

## Copilot round 9

10 new exact MAIN C placements, 8,392 bytes, fresh C from the SF3 disassembly (SF2 prototype map names). No
hand-written asm, SDK or data. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no invented flags.
Existing authenticated settings only: `--expand-div` on `iDrawCrossbowCursor` (retail divide trap checks) and
`-G8 --dont-force-G0` with `_gp` `0x80121938` on the four routines that use gp-relative globals.
`ParticleFireShow` also gained its missing `_gp` symbol. In the PAL builds `iDrawCrossbowCursor` and
`iAnimateLetterbox` differ from US and are listed as `changed_in_region`.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8005CA30` | `iDrawCrossbowCursor` | 880 | C |
| MAIN `0x80034ABC` | `iGameCameraUpdateTargetBasePosition` | 916 | C; pad 12 |
| MAIN `0x80062740` | `iAnimateLetterbox` | 960 | C |
| MAIN `0x8006F2F4` | `ParticlePoolAllocate` | 968 | C; pad 8 |
| MAIN `0x800AAC9C` | `TextReplaceString` | 988 | C; pad 4 |
| MAIN `0x8009A904` | `iCobjForceExitFromHotboxesInActiveSectors` | 772 | C; pad 12 |
| MAIN `0x800799A8` | `ParticleFloorObjDispatch` | 324 | C; pad 12 |
| MAIN `0x800526F0` | `iJoystickModifyVirtualStickDestination` | 688 | C |
| MAIN `0x80047A14` | `ObjectBeamLightConsider` | 972 | C; pad 4 |
| MAIN `0x80072DF4` | `ParticleFireShow` | 924 | C; pad 4 |
US totals after this round: 696,096 / 1,150,196 exact code bytes (60.52%), 2,760 placements; shared_functions 1,910 rows / 472,052 B.
Regional MAIN: `SCES_036.97` 1,741 functions / 422,868 bytes, the other versions 1,695-1,697; regional overlays unchanged.

## Copilot round 10

4 new exact MAIN C placements, 4,140 bytes, fresh C from the SF3 disassembly. No hand-written asm, SDK or data.
Screened for forcing: no `volatile`, no empty `__asm__` barriers, no invented flags. `sf3_player_target_los_update`
and `SaveRestoreContinue` use the existing `-G8 --dont-force-G0` setting with `_gp` `0x80121938`.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x80037B98` | `sf3_rotation_ease_update` | 1020 | C; pad 4 |
| MAIN `0x80055240` | `iJoystickAdjustCameraLag` | 1044 | C; pad 12 |
| MAIN `0x8003F190` | `sf3_player_target_los_update` | 1068 | C; pad 4; -G8 --dont-force-G0 |
| MAIN `0x800B0550` | `SaveRestoreContinue` | 1008 | C; -G8 --dont-force-G0 |
US totals after this round: 700,236 / 1,150,196 exact code bytes (60.88%), 2,764 placements; shared_functions 1,914 rows / 476,192 B.
Regional MAIN: `SCES_036.97` 1,745 functions / 427,008 bytes, the other versions 1,699-1,701; regional overlays unchanged.

## Copilot round 11

4 new exact MAIN C placements, 4,296 bytes. Two are fresh C from the SF3 disassembly; two are ports of SF2 round 27
exact C (Syphon-Filter-2-Decomp-Project `6c20bdf8`), independently re-verified against the SF3 executable.
Screened for forcing: no `volatile`, no empty `__asm__` barriers, no register-asm hints, no invented flags.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x80051C4C` | `JoystickGobjAlterHipMotion` | 772 | C; pad 12 |
| MAIN `0x80040884` | `PlayerDetermineGrenadeInitialConditions` | 888 | C; pad 8 |
| MAIN `0x80094988` | `iCollisionGobjBasicUpdate_PathPhysics` | 1484 | C; pad 4; SF2 port (SF2 `0x80092144`) |
| MAIN `0x800A2684` | `sf_func_800A2684` | 1152 | C; SF2 port of `sf_func_8009FD28` with SF3 field/global relocations |

US totals after this round: 704,532 / 1,150,196 exact code bytes (61.25%), 2,768 placements; shared_functions 1,918 rows / 480,488 B.
Regional MAIN: `SCES_036.97` 1,749 functions / 431,304 bytes, the other versions 1,703-1,705; regional overlays unchanged.

`iMovementGobjLean` (`0x8006D884`) was independently re-derived and stays held: it is exact only with a redundant
else-arm store (`else r.lim = r.lim;` or an equivalent re-store of the same value), which the retail code does show.
(Superseded in round 12: accepted by user decision; see the update in the held note above.)

## Copilot round 12

7 new exact MAIN C placements, 6,488 bytes. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no
register-asm hints, no invented flags; assembler options are limited to the authenticated `--dont-force-G0` /
`--absolute-externs` alias settings already used elsewhere in MAIN.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800AB3CC` | `sf_func_800AB3CC` | 312 | C; pad 8 |
| MAIN `0x80014054` | `sf_func_80014054` | 516 | C; pad 12; `--dont-force-G0`, absolute `GsOUT_PACKET_P`/`D_80122374` |
| MAIN `0x800AD484` | `iUseSetUseString` | 532 | C; pad 12 |
| MAIN `0x8006D884` | `iMovementGobjLean` | 780 | C; pad 4; accepted by user decision (retail duplicate store) |
| MAIN `0x800B9C64` | `sf_func_800B9C64` | 1200 | C; `--dont-force-G0` |
| MAIN `0x8004D8A4` | `ValidateTarget` | 1232 | C; SF2 port (Syphon-Filter-2-Decomp-Project `0bc67b4f`) |
| MAIN `0x8004ED90` | `TargetAcquire` | 1384 | C; pad 8; SF2 port (`0bc67b4f`) |

US totals after this round: 710,488 / 1,150,196 code bytes (61.77%) across 2,775 exact placements.

SF1/SF2 cross-check: SF2 has no commits after `0bc67b4f`; the 27 functions SF1 added since the previous snapshot
have no SF3 twin within a 10% masked-instruction distance, so nothing further was ported.

Near miss: MAIN `0x8004E78C` (1144 B) is the SF3 twin of SF2 `TargetAimCAS` (`0x8004D274`, 0 masked diffs, SF2
MAP name). Fresh C reaches 2 diffs; the remaining difference is a `uint8_t` flag that retail keeps live in `$t0`
(`addu t0,zero,zero` early, `andi v1,t0,0xFF` at the test) while gcc folds the single-set constant.

## Copilot round 13

4 new exact MAIN C placements, 5,468 bytes. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no
register-asm hints, no invented flags. `sf_func_8002B138` uses the established `sf3/scratchpad.h`
`SF_SCRATCHPAD_*` macros (inline asm, allowed by user decision); it is not yet listed in the Claude-owned
`_claims/INLINE-ASM-FUNCTIONS.txt`, which this session does not edit.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8002B138` | `sf_func_8002B138` | 1232 | C; `--dont-force-G0`, absolute-extern aliases; scratchpad macros |
| MAIN `0x80054BC4` | `iJoystickUpdateTargetAngle` | 1348 | C; pad 12; SYPHON.MAP name (SF2 twin `0x80053664`) |
| MAIN `0x800AF538` | `PICKUPObjDispatch` | 1428 | C; pad 12; SYPHON.MAP name |
| MAIN `0x8008022C` | `sf_func_8008022C` | 1460 | C; pad 12; `-G8 --dont-force-G0`, absolute-extern aliases; jump table `0x8010D580` |

US totals after this round: 715,956 / 1,150,196 code bytes (62.25%) across 2,779 exact placements.

## Copilot round 14

4 new exact MAIN C placements, 4,664 bytes. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no
register-asm hints, no invented flags. `CobjLoop` uses a file-local scratchpad-call macro in the style of
`sf3/scratchpad.h`, and `ParticleUpdate` uses the established `SF_SCRATCHPAD_CALL` macro (inline asm, allowed by
user decision). `ParticleUpdate` writes two small helpers as GNU nested `auto inline` functions (SF1 technique) to
reproduce retail inlining.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x8009A4AC` | `CobjLoop` | 1112 | C; pad 8; SYPHON.MAP name |
| MAIN `0x80094670` | `sf_func_80094670` | 792 | C; pad 8; segment-plane update |
| MAIN `0x80078564` | `ParticleDisplayPolyWorld` | 1112 | C; pad 8; `-G8 --dont-force-G0`, absolute-extern aliases; inventory start `0x80078554` was mis-bounded (16-byte epilogue tail of `ParticleTransformWorldToScreen`) |
| MAIN `0x800791AC` | `ParticleUpdate` | 1648 | C; `-G8 --dont-force-G0`, absolute-extern aliases; nested inline helpers |

US totals after this round: 720,620 / 1,150,196 code bytes (62.65%) across 2,783 exact placements.

## Copilot round 15

5 new exact MAIN C placements, 7,436 bytes. Screened for forcing: no `volatile`, no empty `__asm__` barriers, no
invented flags. `ParticleGlassPaneWall` carries one documented SF1-style local register-variable hint (`g` in `$19`,
emits no instructions); every other function is plain C. All names come from the SF2 prototype SYPHON.MAP by
position/size; none has SF1/SF2 source, so all are fresh C from the SF3 disassembly.

| SF3 site | Name | Bytes | Kind / flags |
|---|---|---:|---|
| MAIN `0x8007A4FC` | `NPCPickNPCTarget` | 1664 | C; `-G8 --dont-force-G0`, absolute-extern aliases |
| MAIN `0x80082CF0` | `NPCGenerate` | 808 | C; `-G8 --dont-force-G0 --expand-div`, absolute-extern aliases; callee `NPCCreateGenerator` still unmatched |
| MAIN `0x80042EB4` | `iCASAnimCallbackFcn` | 1128 | C; default profile |
| MAIN `0x80076110` | `ParticleGlassPaneCeiling` | 1640 | C; `-G8 --dont-force-G0 --expand-div`, absolute-extern alias |
| MAIN `0x8007587C` | `ParticleGlassPaneWall` | 2196 | C; `-G8 --dont-force-G0 --expand-div`, absolute-extern aliases; register hint (see above) |

US totals after this round: 728,056 / 1,150,196 code bytes (63.30%) across 2,788 exact placements.
## Copilot round 16

9 new exact MAIN C placements, 12,196 bytes. All names come from the SF2 prototype SYPHON.MAP (same sizes); none has
SF1/SF2 source, so all are fresh C from the SF3 disassembly. Forcing screen: no `volatile` and no empty `__asm__`
barriers. Constructs to review:

- `PhysicsCalculateInitialVelocityForTrajectory` carries one documented local register-variable hint (`t` in `$3`,
  emits no instructions), the SF1 last-resort technique.
- `iCollisionGobjUpdateRotation` routes two clamps through a nested `iPositive(v, isNine)` helper
  (`v > lo ? v : 0`) whose second operand is the real flag, which reproduces the retail register choice. It is a
  reconstruction choice, flagged here for review.
- `JoystickGobjTurn` declares `int32_t unused[6]` for retail's empty sp+0x10..0x27 frame slots (established repo
  idiom, as in `collision_gobj_update_in_air.c`), and reuses the angle-wrap nested `auto inline` helper from
  `i_joystick_update_target_angle.c`.
- `iFaceCollisionFirstPass_Camera` / `_Human` write the tri/quad bounds tests as GNU nested `auto inline` helpers
  (SF1 technique). `_Human` keeps the shift vector and vertex array as sibling-block locals so they share retail's
  sp+0x50 slot. Its face index uses the repo's `(uint32_t)(x << 18) >> 22` idiom.

| SF3 site | Name | Bytes | Flags |
|---|---|---:|---|
| MAIN `0x800C5CD4` | `UpdateScenery` | 1172 | `-G8 --dont-force-G0 --expand-div`, absolute-extern aliases |
| MAIN `0x80041190` | `PhysicsCalculateInitialVelocityForTrajectory` | 1152 | `-G8 --expand-div`; register hint |
| MAIN `0x800B8958` | `iCollisionGetIntersectSphere2FacePlane` | 1164 | `-G8 --expand-div` |
| MAIN `0x80034FCC` | `iGameCameraCut` | 1324 | `-G8` |
| MAIN `0x80093E54` | `iCollisionGobjUpdateRotation` | 1308 | `-G8` |
| MAIN `0x800B78EC` | `iFaceCollisionFirstPass_Camera` | 1320 | `-G8` |
| MAIN `0x80056C88` | `JoystickGobjTurn` | 1316 | `-G8` |
| MAIN `0x80095D74` | `iCollisionGobjBasicUpdate_Floor` | 1456 | `-G8` |
| MAIN `0x800BA114` | `iFaceCollisionFirstPass_Human` | 1984 | `-G8` |

US totals after this round: 740,252 / 1,150,196 code bytes (64.36%), 2,797 placements. Regional verified MAIN totals: 036.97 1,778 / 467,024 B; 036.98 1,733 / 446,748; 036.99 1,732 / 446,152; 037.00 1,733 / 446,748; 037.01 1,734 / 446,952.

### Unpublished near misses at the stop (2026-12-07)

These are private, gitignored drafts in the Copilot worktree's `local/work`, not committed. Resume from the noted
blocker. None of them is published or credited.

| SF3 site | Name (SF2 MAP) | Bytes | Best diff | Blocker |
|---|---|---:|---:|---|
| MAIN `0x80023DA8` | `EGSMathINT_Solve3LinearEquationsIn3Unknowns` | 1772 | 796 (first draft) | Logic fully decoded (pivot search, three scaled elimination stages via `EGSMathINT_ValueGetScaleForMultiplication`, back-substitution); only one compile tried, `-G8 --expand-div` |
| MAIN `0x8007BD0C` | `NPCPutFireOnNPCMove` | 1020 | 9 | anim/bone-index register order in the NULL-npc loop |
| MAIN `0x8008DC04` | `DamageGOBJ` (SF2 port) | 1432 | 21 | global-alloc swap weapon/amount; one register hint reaches 2 diffs |
| MAIN `0x80048684` | ObjectSetLightState-like | 852 | 23 | player-list loop scheduling/regalloc |
| MAIN `0x80064858` | grid-lines helper | 276 | 24 | x0/top register swap |
| MAIN `0x80016F80` | EGSDisplayStopLevel-like | 156 | 18 | two masked stores scheduling |
| MAIN `0x80063358` | `iInterfaceDoScope` | 1156 | 28 blocks | sched1/regalloc around rsin/rcos |
| MAIN `0x8005C508` | `iDrawSniperCursor` | 1320 | 132 | w/h register allocation |
| MAIN `0x80066208` | `WeaponDrop` | 1328 | 217 | loop store order, drop-flag join copy, tail scheduling |
| MAIN `0x80075228` | `ParticleGlassPaneWallShatter` | 1620 | 156 | s5 constant held across compares; dx/dy priority |
| MAIN `0x80013154` | `iEGSDisplaySort` | 1652 | 334 | global-alloc of `&gOtbl` vs `saved` |

Untried named candidates (SF2 MAP name, same size): `0x80037F94` iGameCameraScrimUpdate (1912),
`0x80043E98` iCASProcessAnim (1912), `0x800C356C` iBonesModRotateLeg (1760). (`0x800C14BC` was matched in
round 17; `0x8006FB44` ParticleStart and `0x80030B64` iCameraSeekToTarget were ported in round 21.)

## Copilot round 17

7 new exact C placements, 5,808 bytes. Five are SF2 twins found by normalized-shape search and re-confirmed against
the SF3 retail bytes; two are fresh C. Forcing screen: no `volatile`, no empty `__asm__` barriers, no register hints.

- SF2 ports and field shifts: `ParticleDisplayPolyFlat4` uses the SF3 particle list link at +0x1C (SF2 +0xC, as in
  SF3 `ParticleUpdateShell`). `sf_func_80039534` (SF2 `sf_func_800386EC`) moves the scripted-camera keyframe block
  to object +0x1580 (SF2 +0x1534). `ModelStreamInit`, `SpriteRecenterMulti` and
  `iMovementGobjGetIntendedXZMoveDir` port unchanged apart from SF3 addresses.
- LensFlare pair (fresh C): the candidate scan builds the 2-D light index as `i << 2` and uses a nested `auto inline`
  12-bit dot-product helper (SF1 technique). It needs `--expand-div` for retail's div-trap checks. Both carry a 4-byte
  unowned alignment pad.

| SF3 site | Name | Bytes | Flags |
|---|---|---:|---|
| MAIN `0x80077ED0` | `ParticleDisplayPolyFlat4` | 1492 | SF2 port |
| MAIN `0x80039534` | `sf_func_80039534` | 1032 | SF2 port |
| INIT `+0xE858` (`0x8016D1D0`) | `ModelStreamInit` | 404 | SF2 port |
| MAIN `0x80057F84` | `SpriteRecenterMulti` | 212 | SF2 port |
| MAIN `0x8006821C` | `iMovementGobjGetIntendedXZMoveDir` | 212 | SF2 port |
| MAIN `0x800C14BC` | `iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses` | 1436 | `--expand-div`, pad 4 |
| MAIN `0x800C1A58` | `iEGSLensFlareCalculatePositionsAndRegisterInDisplay` | 1020 | pad 4 |

US totals after this round: 746,060 / 1,150,196 code bytes (64.86%), 2,804 placements.

## Copilot round 18

10 new exact overlay C placements, 5,288 bytes, all fresh C checked against the retail overlay bytes. Forcing screen:
no `volatile`, no empty `__asm__` barriers, no register hints. `movieGetFrameFromStream` needs `--expand-div` for
retail's div-trap checks. Rows with a compiled alignment pad past the retail lease record it as
`unowned_alignment_pad`.

| SF3 site | Name | Bytes | Flags |
|---|---|---:|---|
| MOVIE `+0x066C` (`0x80146FBC`) | `movieGetFrameFromStream` | 528 | `--expand-div` |
| MOVIE `+0x0D10` (`0x80147660`) | `MovieOpen` | 584 | pad 8 |
| MOVIE `+0x0994` (`0x801472E4`) | `movieDrawDecodedStripOfMovieFrame` | 284 | pad 4 |
| INIT `+0x8534` (`0x80166EAC`) | `InitFunction_08534` | 272 | |
| INIT `+0x5CAC` (`0x80164624`) | `InitFunction_05CAC` | 512 | |
| TITLE2 `+0x7BFC` (`0x8015854C`) | `Title2Function_07BFC` | 344 | pad 8 |
| TITLE2 `+0x7E3C` (`0x8015878C`) | `Title2Function_07E3C` | 228 | pad 12 |
| INIT `+0xF108` (`0x8016DA80`) | `InitFunction_0F108` | 808 | pad 8 |
| INIT `+0xB35C` (`0x80169CD4`) | `InitFunction_0B35C` | 816 | |
| INIT `+0xCBEC` (`0x8016B564`) | `InitFunction_0CBEC` | 912 | |

Parked this round (private drafts in `local/work`, not committed):
- INIT `+0x96BC`, `+0xDB5C` and `+0x54AC`: register allocation and scheduling.
- TITLE2 `+0x2D7C`: scheduling.
- `snd_MakeVolumes`: matches only with `-fno-thread-jumps`, which is not an authenticated setting for this build.
- INIT `+0xEA60` (`EGSLensFlareCreate`, 1088 B): the size matches but 143 instructions differ. gcc's loop pass
  eliminates the inner counter `k` into pointer compares; retail keeps `k` in `s1`.

MOVIE `+0x13EC` was skipped as probable libpress SDK code.

US totals after this round: 751,348 / 1,150,196 code bytes (65.32%), 2,814 placements.

## Copilot round 19

2 new exact INIT C placements, 2,340 bytes, both fresh C checked against the retail overlay bytes. Forcing screen:
no `volatile`, no empty `__asm__` barriers, no register hints.

| SF3 site | Name | Bytes | Flags |
|---|---|---:|---|
| INIT `+0x4198` (`0x80162B10`) | `InitFunction_04198` | 1212 | `--expand-div` |
| INIT `+0xC4B8` (`0x8016AE30`) | `InitFunction_0C4B8` | 1128 | |

- `InitFunction_04198` is the mission-briefing screen setup. Its opening follows SF1's authored `LevelShowBriefing`;
  the plasma, border and line setup is SF3-only. Retail register allocation needs one `int` counter shared by every
  count loop. The 21- and 42-entry poly loops bound it with `sizeof` (which gives `sltiu`), and the 44-entry loop uses
  a literal bound (`slti`). The constant blue term (`100 << 16`) is assigned after the line pointer, before the loop.
- `InitFunction_0C4B8` builds the thirteen scrim `DR_MOVE` primitives. Retail's separate pointer induction comes from
  taking `m = &mPMI[i]` after the `SetDrawMove` call. The `x = tex.vx - 7` local keeps retail's `(tex.vx - 7) + i`
  association.

US totals after this round: 753,688 / 1,150,196 code bytes (65.53%), 2,816 placements.

## Copilot round 20

3 new exact INIT C placements, 2,848 bytes, all fresh C checked against the retail overlay bytes. Forcing screen:
no `volatile`, no empty `__asm__` barriers, no register hints.

| SF3 site | Name | Bytes | Flags |
|---|---|---:|---|
| INIT `+0xF468` (`0x8016DDE0`) | `InitFunction_0F468` | 1272 | `--expand-div` |
| INIT `+0x9924` (`0x8016829C`) | `iFinishGobjInit` | 924 | |
| INIT `+0x54AC` (`0x80163E24`) | `InitFunction_054AC` | 652 | |

- `InitFunction_0F468` is the game camera setup (camera block clear, full setup through `InitFunction_0F108`,
  default mode/target/channel tables, then move channel 0 seeding).
- `iFinishGobjInit` is the per-type second-stage gobj init dispatcher (SF2 name). SF3 adds kind `0x84` and `0x60`
  cases.
- `InitFunction_054AC` counts already-completed interact objective targets. Retail's branch layout needs the
  combined kill test `(!destroyed && (flags & 0x20)) || (destroyed && health <= 0)`, the count check written as
  an early `<= 0` return before `n` is loaded, and the second loop reusing the same `obj` local.

US totals after this round: 756,536 / 1,150,196 code bytes (65.77%), 2,819 placements.

### Parked INIT near misses (not published)

| Site | Bytes | Best | Blocker |
|---|---:|---|---|
| INIT `+0xA0D0` (terrain-sector init) | 1668 | 136 diffs, size exact | `i` vs end/offsets register swap (s1/s2); retail's cache-init loop copies the entry pointer (`s1 = a1`) that no pointer form reproduces without growing 4–8 bytes. Needs `--expand-div`. |
| INIT `+0x96BC` | — | 26 diffs | Register allocation and scheduling not resolved. |
| INIT `+0xF9B4` | — | 10 diffs | abs/max register allocation. |
| INIT `+0x31F8`, `+0x9CC0` | — | near | Parked during rounds 19–20, no exact form found. |

Unclaimed single-function INIT gaps still open: `+0x26B0` (1932 B), `+0x479C` (2980 B), `+0xB6E4` (2004 B, player
init: InterfaceCreate, controller, camera, collision and movement setup; no SF1/SF2 twin) and `+0x100EC` (7364 B).

## Copilot round 21

2 new exact MAIN C placements, 3,636 bytes, both ports from the post-round-20 SF1/SF2 check (SF1 main `e499bac`,
SF2 main `0044031`), each re-confirmed against the SF3 retail bytes. Forcing screen: no `volatile`, no empty
`__asm__` barriers, no register hints.

| SF3 site | Name | Bytes | Source | Flags |
|---|---|---:|---|---|
| `0x8006FB44` | `ParticleStart` | 1836 | SF2 round 37 (`sf2_sweep_round37.c`) | `--dont-force-G0 -G8 --expand-div --absolute-externs=gMultiPlayerFlag,gHwayTexture_8011468C` |
| `0x80030B64` | `iCameraSeekToTarget` | 1800 | SF1 `sub_8001A0A4` (`demo_map_matches.c`) | `-G8 --dont-force-G0` |

- `ParticleStart`: the SF2 body is unchanged except for the SF3 particle layout, where the list link sits at `+0x1C`
  (SF2 `+0xC`). The unshifted SF2 struct compiles to 1 diff.
- `iCameraSeekToTarget`: the SF1 body only needed SF3 names for its callees (`seekToTarget`, `seekToXYZTarget`,
  `seekToXZTarget`) and the two spring scratch records (`0x8012B4F0`, `0x8012B520`).

US totals after this round: 760,172 / 1,150,196 code bytes (66.09%), 2,821 placements.

Parked after round 21 (private drafts in the Copilot worktree's `local/work`, not committed or credited):

| SF3 site | Name (SF2 MAP) | Bytes | Best diff | Blocker |
|---|---|---:|---:|---|
| MAIN `0x80037F94` | `iGameCameraScrimUpdate` | 1912 | 15 (`gcs/v36`, exact size) | (1) retail computes the `slt/negu/and` positive-part clamp of `0x1000 - fade` separately before each of the two `EGSMathFIXMul` calls, while every C spelling either folds to a `bgez` branch or is merged once by CSE; (2) retail keeps the scrim index `i` alive and tests it with `beqz`, while `i != 0` lets loop.c eliminate `i`. `i == 1` keeps `i` but tests with `bne` against 1 |
| MAIN `0x800C356C` | `iBonesModRotateLeg` | 1760 | 220 (`bml/v14`) | retail holds `&aa` in `s0` and `&quat` in `s3` before the division `bgez`, while combine folds them; one `mult` sits in a delay slot |
| MAIN `0x80043E98` | `iCASProcessAnim` | 1912 | 31 lines (`cas/t3`, 2 instructions short) | at both `st->req[slot]` sites retail reloads the spilled `slot` as `lhu t0,0x30(sp)` and then copies it (`addu v0,t0,zero`) before the `*20` multiply; every C form (casts, `int`/`uint16_t` temps, an inlined `SfCasReq` helper, other slot types) loads straight into the multiply register |
| INIT `+0xB6E4` (`0x8016A05C`) | `InitFunction_0B6E4` (player init, no SF1/SF2 ancestor) | 2004 | 6 lines (`ib6e4/e3`, exact size) | (1) retail recomputes `sll a1,s3,2` for the `EGSDeviceControllerVibrate` port while the later `gPlayers[second]` stride reuses `s1 = second*4`; the ternary form reuses `s1` at both sites, an if/else crossjump form reverses which site recomputes, and the `(info != &gPlayers[0]) * 4` idiom rebuilds the compare; (2) the tail order `sw f18; li 1; sb b26; sb D_8012241C` comes out with `b26` after the first clear, or with `b26` and the `gameObjectsInfo` load hoisted above the `*0x4C` chain. A sweep of all 24 clear orders × struct/raw `b26` stayed at 13 or more lines |

Keys for `InitFunction_0B6E4`:
- The locals are `mat`, `void *hmd[2]`, then `pos` (a 16-byte `SfPiVec`, copied field by field), which places hmd at `0x40/0x44`. Each arm of the multiplayer test makes its own `func_8001B94C` call.
- `f564` is set with one store of a nested ternary over `&gMpInfo[1/2/0]`. The camera global is `0x801173F0` and `b16` is signed.
- The tail `gobj->f18` store must be the raw-offset form `*(uint8_t **)((uint8_t *)gobj + 0x18)`, the repo's `obj[0x26]` convention, so that the scalar global clears stay after it. Placing `b26 = 1` after `D_8012241C = 0` keeps the `gameObjectsInfo` load late.

Keys for `iCASProcessAnim`:
- Declaring the locals `slot, alt8000, data, keep, started` in that order gives retail's spill slots `0x30, 0x38, 0x40, 0x48, 0x50`.
- The queue path uses a count temp, `n = st->count; st->queue[n].gobj = ...`, stored in the order gobj, b8, b9, c, seq.
- The req path stores in the order anim, gobj, b8, b9, c, seq.
- `started = 1;` comes after `EGSDisplayHAStart3(...)`, and the callback bits are `flags |= 0x04000000 | *gCASAnimCallbackList[data->seq];`.
- Bit 31 only matches as a block-local temp: `uint32_t b = 0; if (data->flags) b = ((data->flags & 4) != 0) << 31; flags |= b;`. Ternaries and `&&` forms branch differently.

Keys for `iGameCameraScrimUpdate`:
- The wave terms only match as a `static inline` helper `SfGsWave(period, amp, phase)` that returns
  `rsin((D_80122354[0] % period) * 4096 / period + phase) * amp / 4096`. Because the parameters were expanded before
  constant propagation, retail keeps real `div` and `mult` against register constants (`0xA14` and `0x140` held in
  `s0` and `s1`).
- The scrim slots use the sibling's `((uint8_t **)(camera + 4896))[i]` index form.
- `disp = *camera` is read inside the `x1328 != 0` test.
- The poly loops use their own counter.

## Copilot round 22

2 new exact INIT C placements, 4,912 bytes, checked against the retail overlay bytes. Forcing screen: no
`volatile`, no empty `__asm__` barriers, no register hints.

| SF3 site | Name | Bytes | Source | Flags |
|---|---|---:|---|---|
| INIT `+0x26B0` (`0x80161028`) | `iCmnFileWeaponTable` | 1932 | fresh C | `--expand-div` |
| INIT `+0x479C` (`0x80163114`) | `InitFunction_0479C` | 2980 | SF2 `InitFunction_04854` (`overlay_claude_co4.c`) | `--expand-div` |

- `iCmnFileWeaponTable` takes its name from the SF1 SYPHON.MAP `init.text` order (`iCmnFileStringTable`,
  `iCmnFileItemStringTable`, `iCmnFileWeaponTable`). SF3 places it directly after `iCmnFileItemStringTable`.
- `InitFunction_0479C` is the master level init. SF3 adds three things to the SF2 body:
  - the VRAM page-mask flag, read before `data` is set;
  - the single-player `\MINIGAME` hog path;
  - loading both `AMODEL.TIM` and `MODEL.HMD`.
- In `InitFunction_0479C`, retail reloads the `info->flags` low byte in each arm of the multiplayer test, before
  each `||` chain of type checks. A `switch` frees `$fp` and does not match.

US totals after this round: 765,084 / 1,150,196 code bytes (66.52%), 2,823 placements.


CI fix-forward: the 3706ee2 CI run (48536975856) failed ByteMatch readiness because
`config/overlay_code_scope.json` was edited after that round's report provenance was
generated. This round regenerates the report and provenance from the final config (gate OK,
`tools/bytematch.py --ci` passes locally). Always run the gate after the last config edit.

## Copilot round 23

4 new exact MENU/MENU2 C placements, 4,312 bytes, checked against the retail overlay bytes. Forcing screen: no
`volatile`, no empty `__asm__` barriers, no register hints, no flags.

| SF3 site | Name | Bytes | Source |
|---|---|---:|---|
| MENU `+0x19EC` (`0x8014833C`) | `MenuFunction_019EC` | 416 | fresh C, SF1 counterpart `MenuBuildSliderBox` |
| MENU2 `+0x198C` (nominal `0x801482DC`) | `MenuFunction_0198C` | 416 | same C as MENU `+0x19EC` |
| MENU `+0x2BD0` (`0x80149520`) | `iChangeMap` | 1740 | SF2 `iChangeMap` (`overlay_claude_co1.c`) |
| MENU2 `+0x2B38` (nominal `0x80149488`) | `iChangeMap` | 1740 | same C as MENU, MENU2 addresses |

- The slider-box builder keeps a placeholder name. SF1's `MenuBuildSliderBox` is the counterpart, but SF3 changes
  the bar y (`y`, SF1 `y-5`) and the z values (lines 2, quads `i`; SF1 5 and `i+3`).
- gcc 2.7.2 `loop.c` only hoists an invariant when its lifetime is long enough. A short-lived invariant (an `sll`
  feeding an `or` straight away) stays in the loop. Assigning invariants to locals at the start of the loop body
  hoists them, and the assignment order sets the hoist and register order.
- `iChangeMap` in SF3 widens the packed marker word (x at bits 8-17, y at 18-25, flags at 26-27; mask `0x3FFFF00`).
  It adds:
  - a marker availability check through the level map-list callback (`unk8`/`unkC`);
  - two caption prefixes;
  - a centred caption for the special marker;
  - clamping of the caption to +/-158.
- Keys to the exact `iChangeMap` build:
  - The map list must be `const`, as in SF2. CSE then reuses `count` and the loop bound becomes retail's `a3` copy.
  - Retail spills `y` and keeps `x` in `$s4`. Writing the clamped x positions back through `x` gives that priority.
  - Use a separate rect local for the centred-caption path, and a fresh temp for the `*entry` reload before the
    `+0x2C` store.
- The 8-byte `jr ra; nop` stubs after `iChangeMap` (MENU `+0x329C`, MENU2 `+0x3204`) are SF2's empty
  `iChangeVertCentering`. They compile exactly but are not credited: the empty body recurs at other offsets, as
  with `Title2Function_0B6DC`.

US totals after this round: 769,396 / 1,150,196 code bytes (66.89%), 2,827 placements.

## Copilot round 24

4 new exact MENU/TITLE2 C placements, 4,680 bytes, checked against the retail overlay bytes. Forcing screen: no
`volatile`, no empty `__asm__` barriers, no register hints, no flags.

| SF3 site | Name | Bytes | Source |
|---|---|---:|---|
| MENU `+0x4E18` (`0x8014B768`) | `MenuFunction_04E18` | 916 | fresh C (cheat/extras list builder) |
| TITLE2 `+0x9818` (`0x8015A168`) | `iMpSpriteLoader` | 1448 | fresh C, SF2 MAP name |
| TITLE2 `+0x9DC0` (`0x8015A710`) | `iTallySpriteLoader` | 1376 | fresh C, SF2 MAP name |
| TITLE2 `+0x1064` (`0x801519B4`) | `Title2Function_01064` | 940 | fresh C (title mode 13 window animator) |

- `Title2Function_09818` is renamed to its SF2 MAP name `iMpSpriteLoader`, including the call in
  `Title2Function_056D0`.
- The two sprite loaders inline SF2's bit-array test/set helpers. Writing them as GNU nested `auto inline` functions
  inside the body reproduces the retail inlining (the SF1 technique).
- `Title2Function_01064` starts at `+0x1064`, not at the stack adjust at `+0x106C`: the `gInterface` load is
  scheduled ahead of the prologue. SF2 TITLE has the same routine at `+0xE64`, with no MAP name.
- Keys to the exact `Title2Function_01064` build:
  - Advance the frame and line pointers by `0x210` between the two style calls. A pointer that is set only once is
    folded into a constant and loaded late; a reassigned one is set first, as in retail.
  - Use an `int16_t` x. That blocks strength reduction of `y << 16` in the line loops.
  - Reuse `line` for the style, grid and highlight pointers. Use a separate iterator for the highlight loops.
  - Compute `step*10/12` first in the tail. That gives retail's `sll`/`sra` order.
- Parked: `iPreinitializeMap` (MENU `+0x587C`) at 235 differing instructions. Blocker: the counterless poly loop
  and the register allocation of the angle maths.

US totals after this round: 774,076 / 1,150,196 code bytes (67.30%), 2,831 placements.

## Claude round 8 (2026-12-13)

4 new exact MAIN C placements, 9,140 bytes, from the Claude match-main seat (SF2 `c7c3889` ports). Each row was rebuilt exact; whole-allocation
checks, `verify_alignment_pad` and the PsyQ 4.4 library audit pass. Forcing screen: no `volatile`, no empty `__asm__`, no register
hints, no dummy locals or arguments. `HotboxCallback` uses one `__asm__` symbol alias only. Flags are existing settings only.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800BEA28` | `iEdgeFind` | 2,944 | C; `--expand-div` |
| MAIN `0x80050D48` | `JoystickProcess` | 2,272 | C; `--dont-force-G0 --absolute-externs` |
| MAIN `0x800A76AC` | `HotboxCallback` | 1,980 | C; pad 4; `--dont-force-G0` |
| MAIN `0x800A3D34` | `iAnimateGobjSimple` | 1,944 | C; pad 8 |

US totals after this round: 939,888 / 1,150,180 code bytes (81.72%).

## Claude round 9 (2026-12-13)

8 new exact placements, 19,332 bytes: 7 MAIN C (17,688) and 1 TITLE2 overlay C (1,644), from the Claude match-main and
match-ovl seats. No forced constructs. `iAnimateScope` keeps one documented register hint (poly priority in `$23`, from SF2).
`iJoystickUpdateMovementDirection` keeps a write-only local whose single store retail performs (`sw s0,112(sp)` at
`0x80056060`, never reloaded), the same evidence class as `retained_unused_local_evidence`.

| SF3 site | Name | Bytes | Kind / pad |
|---|---|---:|---|
| MAIN `0x800975C4` | `iCollisionGetNormalAndTangentForces` | 3,288 | C; pad 8 |
| MAIN `0x80060C70` | `iAnimateScope` | 2,832 | C; `--expand-div`; one register hint |
| MAIN `0x800357D4` | `GameCameraUpdateShakeBeforeDisplay` | 2,400 | C; `--expand-div` |
| MAIN `0x8006C324` | `iMovementGobjUpdateCASAfterDisplay` | 2,352 | C |
| MAIN `0x80055B84` | `iJoystickUpdateMovementDirection` | 2,344 | C; pad 8 |
| MAIN `0x80061D44` | `iAnimateMenu` | 2,332 | C; pad 4 |
| MAIN `0x8005F7A4` | `iAnimateIR` | 2,140 | C; pad 4 |
| TITLE2 `+0x68D4` | `Title2Function_068D4` | 1,644 | C; pad 4 |

US totals after this round: 959,220 / 1,150,180 code bytes (83.40%).

## Claude round 10 - forced matches (2026-12-13)

6 placements, 10,316 bytes, credited under the owner's 2026-12-13 last-resort rule (see BYTEMATCH.md, Forced matches): 5 MAIN C
(8,312) and 1 INIT overlay C (2,004). Each row carries `forced_match` and each source a `FORCED:` comment;
`tools/audit_forced.py` totals them. None emits instructions from inline asm.

| SF3 site | Name | Bytes | Constructs |
|---|---|---:|---|
| MAIN `0x80092B2C` | `iCollisionGobjUpdateModeGrab` | 2,052 | register bindings, empty asm, volatile accesses |
| INIT `+0xB6E4` | `InitFunction_0B6E4` | 2,004 | one empty asm scheduling barrier |
| MAIN `0x8009E95C` | `GobjCollideLoop` | 1,932 | register bindings, empty asm |
| MAIN `0x800BB2AC` | `iCollisionWall_SeparatedOutToFitOnStack` | 1,872 | register bindings, one empty asm |
| MAIN `0x80061780` | `iAnimateBinoculars` | 1,476 | constant-holding assignments |
| MAIN `0x8006089C` | `sf_func_8006089C` | 980 | one register binding, one empty asm keep-live |

US totals after this round: 969,536 / 1,150,180 code bytes (84.29%); of today's Claude credit, 28,472 bytes are clean C and 10,316 forced C.

## Edge-caller pointer width

The [existing caller](../src/recovered/i_friendly_gobj_handle_edges.c) now strips
bit-array pointer tags through `uintptr_t`, retaining high host address bits.
Its byte-pointer input is aligned before conversion to a word pointer.
The actual final 564-byte retail function and its complete 576-byte emitted
`.text` remain byte-identical under the unchanged target profile; no allocation
is shortened or newly credited.

Checks cover all four tags and both bit states at the caller's actual index 1,
including high-64-bit host storage and complete buffer guards. Retail and emitted
guest execution, and actual caller C under host UBSan, use explicit recording
provider boundaries. These checks do not certify the providers, unresolved
`iEdgeFind` stack-word roles, general host/guest layouts or unrelated edge modes.

## Camera-path constructor

The [new C source](../src/recovered/game_camera_scripted_cam_create_spline_from_path.c)
matches the complete retail function and its entire 528-byte linked `.text`,
without normalization, additional allocated sections or profile changes.
The name follows the existing caller's positional SF2-derived label, not a
recovered SF3 symbol table.
The actual final caller remains exact at 480 bytes; its union preserves the
original 136-byte, word-aligned temporary storage while exposing the observed
eight-byte path records consistently.

Qualification covers valid disjoint storage for 1 through 17 input records,
including halfword-aligned records that are not word-aligned, signed extremes,
negative odd midpoint sums, retained fourth-halfword values and complete
buffer guards. The maximum output is 123 records / 984 bytes. The entire
emitted guest executes the actual midpoint and subdivision providers.
High-64-bit host checks compile all three actual C sources: midpoint now has a
portable branch that stages the original sums and divides with truncation
toward zero. Its matching/MIPS branch is unchanged and remains byte-exact.
The earlier private midpoint model is not used as canonical-source host
evidence. These bounded contracts do not certify unrelated camera providers.

This adds one C function / 528 code bytes, not assembly or data credit.
Publication and original push-CI status must be checked separately below;
local exactness alone does not establish a successful upload.

## Start from the published checkpoint

Use [the SF3 repository](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project) on `origin/main`. This revision builds on the verified constructor publication `069e5ccbb2c449b07f2f1b72ab54495c4727e981`, following round 8 and the naming/provenance repair. Its [committed retail report](../config/progress/SCUS_946.40_MAIN/report.json) is authoritative for that revision. GitHub Actions and the public dashboard can lag the Git push.

```powershell
git fetch origin
git ls-remote origin refs/heads/main
git log -1 origin/main -- docs/COPILOT_HANDOFF.md
gh run list --repo zm2283145/Syphon-Filter-3-Decomp-Project --workflow bytematch.yml --branch main --limit 6
```

Continue in the assigned, separately owned working checkout; do not synchronize
source or Git into `D:\Claude\SF3` from it. That original checkout remains at
`45735b72bb77fe709413f62209cf4e8c1e7d3d5f` with separate user edits to
`config/shared_functions.json`, `include/sf3/recovered.h`, and
`src/recovered/sprite_recenter_multi.c`. Preserve those edits. The D-drive
integrator and `AI-Continuation` / `AI-Handoff` paths are historical seats,
not the current published working-head identity.

## Round 8 contents

| Scope | What landed |
| --- | --- |
| Main executable | 5 C functions, 1,816 bytes: `TextIsStringShowing`, `ServiceCallbacks`, `EGSGeometry_VectorAlignAlongPlane`, `iCollisionGobjGetFaceBelow`, `LevelTimerEndCallback` |
| Retail overlays | 33 C placements, 8,252 bytes across INIT, MENU, MENU2, MOVIE, TITLE and TITLE2. The two overlay branches contributed 7 placements / 1,652 bytes and 26 placements / 6,600 bytes. All are included in round 8. |
| Scope corrections | The 384-byte initialized `_nrm_dat` table is tracked as unmatched data. The 96-byte particle code reservation is filled at runtime. Both were removed from the static code denominator. Its following 16-byte epilogue remains code. |

The [previous publication](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/bf51e85ade5c87846e52f9096defb00b54d9c3d3) corrected 12 bytes previously credited as assembly. The generator now rejects function ranges overlapping excluded data. [ByteMatch setup](BYTEMATCH.md) covers the five distinct retail FOG modules, regional reports and artifact layout.

## Deferred worker status after resume

At the original handoff these three commits were on GitHub outside the round 8
source checkpoint. Review source and complete emitted allocations independently;
worker verification or ready markers do not establish integration acceptance.

| Worker branch | Commit | Contents |
| --- | --- | --- |
| `claude/sf3-main-a` | [41e880d](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/41e880d8b5cc2a660aabc85a1b0489ae7a6d91cb) | Deferred `StallFadeCallback`, `0x8002C1D4`: 88-byte symbol, but retained 96-byte `.text` overlaps accepted `SysStall` by 8 bytes. |
| `claude/sf3-main-b` | [61ac9b3](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/61ac9b36ea0a7dbebea496ff2077e2ab51d1a52f) | Deferred `ssVarSetInfo`, `0x800B26D4`: 268-byte symbol, but retained 272-byte `.text` overlaps accepted `ssLevelDisableNPCs` by 4 bytes. |
| `claude/sf3-main-b` | [fd601fe](https://github.com/zm2283145/Syphon-Filter-3-Decomp-Project/commit/fd601fe8dc14051e4c24cabb88bfca147d8db7b3) | Four 989snd global names integrated in this revision. Naming only, zero new bytes; affected regional provenance is regenerated. |

Those **356 bytes** were not credited at the original handoff. Rounds 41
and 42 subsequently verified and admitted the two bodies under the unowned
alignment rule. Their trailing compiler fill is still not credited, and the
sound naming integration was not an admission of either function.
ByteMatch runs on main pushes, pull requests and manual dispatch; inspect the
actual original push run rather than assuming a push implies successful CI.

After integration, check SF1 and SF2 again. Recent comparison points were SF1 `89d3395` / `9889c30` and SF2 `9104bea9` / `580d4b8a`. SF1's 696-byte animation matrix restore already has an exact SF3 counterpart at `0x800A3600`. Confirm new leads using whole-function builds, boundaries and symbol references. Keep descriptive names marked as inferred. Prototype maps are reference material; the overlay matching scope is retail.

## Local evidence and reproduction

| Path under `D:\Claude\SF3` | Contents |
| --- | --- |
| `agents\README-AGENTS.md`; `agents\ORCHESTRATOR-HANDOFF.md` | Seat rules, compiler profiles, branching and publication workflow |
| `agents\_wip\integrator\COPILOT-PICKUP.md` | Final publication receipt, CI status at shutdown and deferred commits |
| `agents\_wip\main-a\HANDOFF-round22.txt`; `agents\_wip\main-b\NOTES.md` | Lower/upper MAIN notes, near misses and local draft locations |
| `agents\_wip\ovl-a\HANDOFF-20261204.txt`; `agents\_wip\ovl-b\NOTES-WIP.md` | Overlay source, offsets and physical placements |
| `agents\_wip\orchestrator\retail-overlay-port-leads-20261204.json` | Sibling sources, hashes, offsets and differing instructions. Several initial leads landed in round 8; the follow-up lists eight additional near matches. |
| `agents\_wip\orchestrator\shared-gp-symbol-leads-20261204.json` | Map and matched-function evidence for 24 candidate globals. The heap group awaits review; the four sound aliases are integrated without new matching credit. |
| `agents\_ready\READY-LOG.txt`; `agents\_landed\PUSHED-LOG.txt` | Worker queue and confirmed publication history |

The US retail executable is `D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40`, SHA-256 `b4b32cc92e6b8634762893b637bc9a471442edbeb7569afcfb18eafbe82b9460`. Reference maps are `D:\Claude\SF2\analysis\disc4\extracted\SYPHON.MAP` and `D:\Claude\SF1\analysis\prototype-1998-11-11\extracted\SIPHON.MAP`. Keep retail binaries, SDK libraries, disc images and build products local.

In the prepared integrator checkout, `local\gate2.ps1` runs the local retail publication checks; `local\regional.ps1` handles the regional reports. A fresh checkout has the [workflow](../.github/workflows/bytematch.yml) and [reproduction instructions](BYTEMATCH.md). GitHub Copilot can inspect committed source, worker branches and CI remotely. Regenerating retail evidence requires the local inputs.
