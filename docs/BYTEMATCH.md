# ByteMatch tracker setup

The [SF3 project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project)
tracks the USA retail build as `SCUS_946.40_MAIN`. The [generated retail report](../config/progress/SCUS_946.40_MAIN/report.json)
contains current code and data totals for the executable and each overlay.

The default US view includes every eligible native unit. CI checks the full
report first, then separates the 19 interpreted scripts and six inherited
`OBJ_SCEN` units by name and extent, not by completion status. The
[full retail view](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project/SCUS_946.40_RETAIL) retains all 4,680 units.
Both views describe the same build. Never add their totals. The data
denominator for linking changes from 262,930 to 115,430 bytes. Each view
contains the same 115,430 linked data bytes and 4,655 linked units.
The 144 [accepted opaque bytes](DATA.md#opaque-us-read-only-span) also
link in a file-backed MAIN section. Only RETAIL counts the inherited
`OBJ_SCEN` module once for matching (3,032 code and 1,584 data bytes).
These six units are the only outstanding native links. Two direct calls
in the inherited code target `0x800DB0A0` and `0x800DB100`, both inside
the US animation HOG, not executable SF3 functions. Changing the module
base does not relocate those external calls. A working SF3 link would
require evidence of a different runtime image or an actual loader fixup.

`SCUS_946.40_MODULES` groups the default report by exact C or assembly
source path. Manifest and tool entries keep their original unit names.
The byte and function totals must agree with MAIN, including partially
linked files. Only the unit counts change. ByteMatch applies a filter to
a whole tile, so the module view omits filters that split shared files
across banks. Repeated function names in a shared file use the bank's
load address and the function's placement offset for navigation.

## Combined US links

After the source builds in the [workflow](../.github/workflows/bytematch.yml),
run `python tools/matching.py --verify`. With private inputs, generate the
report first using `python tools/matching.py --target-exe analysis/retail/extracted/SCUS_946.40`.
The commands build fresh MIPS ELF files under `local/build/combined/` for
MAIN, each standalone overlay and each of the five distinct level overlays.
These are partial links. Even a small overlay can have only data linked.

`tools/combined_link.py` takes the relocatable objects, not bytes from the
isolated links. An isolated symbol value constrains a reference but cannot
provide it. The linker removes objects with missing or misplaced providers
until all remaining dependencies resolve. Overlay imports normally come from verified MAIN
exports. The bank-specific exceptions below also require the final provider link. `_gp` is the US ABI anchor. Only assembler
zero tails beyond the owned extent can be trimmed. Each unit must match its
full fingerprint at its native location and, during generation, the actual
retail bytes. Hosted verification rebuilds the links and checks every flag,
category and total. Objdiff calculates `complete_code`, `complete_data` and
`complete_units` from these flags; `matched_*` remains independent.

MAIN also allocates uninitialized storage (`NOLOAD`) for the level object
count, execution tick, multiplayer flag, two script pointers and two
`0x594`-byte player records. The timer, CAS delay fields, particle group
pointer and count, and 64 text cache slots follow the accesses in
`CASRequestAction`, `ParticleFindGroup` and `TextInitialize`. These
allocations are inside the startup clear range and
earn no data credit. Alternate names bind to those allocations or to actual
linked `.sdata` definitions, never directly to a missing provider.

For [relocation-free PsyQ exports](../config/sdk_link_exports.json), private
generation parses the original LIB members, checks the export inventory,
rejects patches and undeclared tails, and links the original text as MIPS
relocatable objects. The combined output must still match retail. Hosted CI
has no libraries: it replays the verified SDK symbol interface and checks
the ledger against the report, **not** the private SDK bytes. Regenerating
the report requires those bytes. No dummy SDK code is emitted.

The private linker also converts the original `LIBGTE` patches for
`SquareRoot0`, `SquareRoot12`, `RotMatrix`, `RotMatrixYXZ`, `ratan2`,
`rcos`, `rsin` and `sin_1` into MIPS `R_MIPS_26`, `HI16` and `LO16`
relocations. The addends come from PsyQ expressions, not executable
operands. `rsin` jumps into the separately defined `sin_1`; both share
one original section. The four backing tables are linked from data C.
CI checks their presence and replays the same private interface.

`GsSetProjection`, `GsMulCoord2`, `GsMulCoord3` and `GsSetFogParam` call
verified SDK exports through `R_MIPS_26`. `SetDrawMode`, `GsGetTimInfo`,
`memcmp`, `memmove` and `_spu_Fw1ts` use jumps inside their own exports.
The converter subtracts the original symbol offset from section-relative
targets and rejects jumps outside the verified extent. The allocator's
`sf3_sdk_memset` name binds to the real `memset` export.

The linker places compiler switch tables separately from their functions.
Only consecutive `R_MIPS_32` entries into the same object's text count.
For example, three renderer switches cover `jtbl_8010DA98` (576 + 360 + 336
bytes). All fragments must link contiguously and match the full table hash
before the data unit counts. Two local zero vectors at `0x8010B634` and
`0x8010D7A0` and the glass direction vector at `0x8010D540` share existing
data. The linker redirects each local HI/LO pair to the verified owner and
checks the linked bytes against the compiler constant's fingerprint.
The same check covers the complete 48-byte `WeaponReplace` diagnostic
at `0x8010D45C`, including its terminator and without duplicate data credit.

`SysInit` and `SysPostMessage` establish the queue header and 100 28-byte
slots. Other new NOLOAD storage covers the system index and table pointer,
two players' controller records, the bank pointer used by `SysInitSound`
and `GlSectorInfo` in `gte_los_loop.c`. The US link now includes both dispatch tables and the
INIT callback that posts back to MAIN.

### Message dispatch and selected banks

The US build gains 242,944 code bytes and 6,988 initialized data bytes
compared with `93caac7c`. The 529 newly complete units include 200,520
bytes of MAIN code, 42,424 bytes of overlay code, 5,772 bytes of MAIN
data and 1,216 bytes of INIT data. No previously complete units dropped.
The collision link adds 1,664 MAIN code bytes. The animation and movement
link adds another 5,468 and `SortGs` adds 4,728. The combined links cover
1,147,004 of 1,150,036 code bytes, including 5,972 from the door link,
9,732 from FNPC and VEH, 7,720 from GEN, INTR and SNOW, 8,112 from PARA
followed by 3,260 from EFX, ROT and LDET and 1,800 from BEAM, SNKF and INIT.
The demo and level inputs add 5,328 code bytes in five units. The two
title banks add another 2,676 bytes in 20 units. NPC initialization,
visibility and scheduling, object setup, audio and `_Patch1` add 17,676
code bytes and a 152-byte switch table without displacing earlier units.
Display, level loading, the frame update and INIT add another 24,496 code
bytes and the 856-byte INIT data table. The frame update binds to the
case-sensitive `CameraUpdate` export, not its disambiguated report key
`CameraUpdate_800319F0`. Neither matched nor linked bytes establish
the original purpose of the 144 opaque bytes.

Both title banks call the memory-card services in the MOVIE cache loaded
for state 4. Their card and shutdown routines add 5,644 linked code bytes.
The six compiler switch tables retain their own relocations. They do not
by themselves complete either data unit. INIT adds 736 bytes for texture setup,
the loading callback and progress lines. The HUD and effects archive
boundaries identify loader addresses only; neither archive earns data credit.

MENU and MENU2 add 6,560 code bytes across 24 units. Each bank links its
own 19 map records, marker arrays and callbacks. The menu index uses the
same four bytes as the two halfwords saved during screen centering.

The rest of MENU and MENU2 adds 53,056 linked code bytes and 4,704 data
bytes. Both banks now link all 114 units apiece. Ten compiler switches
share read-only storage with the original map records and literals.
MENU2's five main entries reference handle slots 0, 2, 3, 4 and 5.
Its first three menu links begin four bytes into the seven-byte timer
object; the next link starts at the adjacent byte.

`SysInit`, `iSndRegisterXA` and the last two INIT routines add 4,308
code bytes. All 176 INIT units link. `SysInit` uses the start of the
XLOAD archive and calls the linked INIT entry. The XA filenames share
one 28-byte compiled pool with the existing string objects.

Private generation links six uncredited asset inputs from the authenticated
US executable: the animation HOG, 149 CAS actions, three XA directories
and 153 animation records with their sentinel. The HOG ends at
`0x800EF7D4`, before the actions. The final 28 alignment bytes are not
linked. Hosted builds replay only the symbol interface, not the assets.

The final MAIN link adds 3,092 code bytes and the 56-byte `MainLoop`
switch. Its 14 cases follow a separately owned 24-byte demo path.
`MainLoop` calls the actual entry in each selected menu or title bank.
The SDK startup objects use the linked small-data anchor, startup clear
range, saved return slot and empty constructor section. This checks
native placement and dependencies, not whether the game boots.

The two title banks add another 5,072 bytes across 21 save, load and
menu routines. The saved controller mappings occupy 50 bytes inside
the existing multiplayer record. Each title bank uses its own callbacks
and level selection, even when a function address overlaps another bank.

TITLE adds 2,648 bytes in nine routines, including card polling, intro
and demo playback. Only TITLE imports the MOVIE open byte, frame counter
and resync routine. The intro loop reads the next descriptor before
checking the index, so its link also requires the adjacent title descriptor.

TITLE initialization, level selection and window routines add 4,012 code
bytes. The link combines the compiled literals, sprite pointers and switch
tables into two read-only units of 1,322 and 36 bytes. Each unit must cover
its entire original range and match its own hash. Neither the six-byte gap
between them nor assembler fill counts.

The remaining TITLE routines add 5,164 code bytes. Their mode callbacks
link against the original 2,152-byte writable object, including all 15
directory pointers and eight filename slots. The cheat handler calls
`iTitlePushMode` at `0x80151AF4` despite the local `iTitleSetMode` name.
Only that caller's undefined symbol changes; other calls still resolve
to the actual setter at `0x80151A08`.

TITLE2 settings, level selection and sprite loading add 14,348 bytes in
20 code units. Its read-only object includes six compiler contributions
and eleven other pointers. The six-case multiplayer switch belongs to
`iModifyMpOptions`, not the first function in its shared object.

The remaining TITLE2 callbacks add 16,656 code bytes and complete both
data units (5,340 bytes). Each offset label must name a function entry
in TITLE2 itself. All 17 title modes and six multiplayer modes link
through the original writable object. Neither bank uses partial leave
fields as a substitute for that object. All 98 TITLE and 133 TITLE2
units now link.
Boot and gameplay remain unverified.

Both title banks populate 156 text pointers. Query setup takes the address
of slot 9, and the two prompt wrappers read slots 133 and 134. The query
type and callback are separate in each bank. Both setup and execution
must reference the same pair within the selected bank. Only the callback
slot is established here. Individual callback providers still require
their own links. The shared query source names the TITLE2 mask
`D_80150E38`. In TITLE that symbol instead belongs to a card filename
format. Only the undefined query reference is renamed, with instruction
and relocation checks. TITLE also flushes the operation queue on mode pop,
with the same exclusions for modes 1, 5 and 7 as TITLE2. Both selection
paths expand the rectangle returned by MAIN's `TextStringRect`. The
TITLE2 window selector uses `TextWindowRect` and the two-choice highlight
calls `TextSetStringIntensity` with complementary RGB values. Linking the
individual state words earns no credit for the surrounding data tables.

The demo path in `MainLoop` clears the pointer that `JoystickProcess` uses,
sets it to the playback buffer and passes its address to `SysLoadData`.
The private check verifies those instructions without linking the caller.
In INIT, `LevelLoadWorldBin` and `InitFunction_036F8` use a distinct model
count at `0x801222B0` and a placed object count four bytes later.
`iLevelLoadDatFileInit` publishes two 24-byte briefing records and clears
their counts at offset 12. The briefing reader fills each record with
three strings, the count and up to two additional pointers. The records
fit between the eight texture entries and the camera scalars.
These runtime allocations add no initialized data credit.

All 129 tracked code and data units in the 25 native object modules
link at both proof bases. That covers 69,976 code bytes and 448 data
bytes counted once across 229 disc placements. The inherited scenery
module remains outside native dispatch and inside the retail totals.

BEAM and SNKF require their own INIT providers. BEAM initializes a
halfword at offset 0x48 of a 76-byte object record. The INIT object
uses the same external name as the unrelated AFRICA1 string in MAIN.
The link qualifies only the reference at offsets 96 and 100 in
`BEAMObjInit`. The input instructions and relocation types stay intact.
SNKF reads the next halfword and checks it against the objective count
at offset 0x18. The initializer writes a signed index or -1. Both
consumers in the module load the signed byte at 0x801222F0.

EFX increments, decrements and resets the camera scroll effect count.
The module spelling `sf3_packet_area_word0` refers to 0x8012245C.
The actual MAIN packet counter is at 0x801219A4. ROT writes 128 to
the adjacent pitch word and decrements it on updates. The level index,
engine and fan sounds use their resident providers. LDET stores a word,
halfword and byte that its trigger reads with the same widths.
These five runtime slots do not contribute initialized data.

The parachute module clears two resident list heads. Reset adds a
chute to the available list at 0x80122394. Attachment removes it and
adds it to the active list at 0x801223CC. Stop reverses the transfer.
The old spelling `gCounterCallbackList` in the module refers to the
available list. MAIN's timer callback head remains at 0x8012226C.
Only the parachute module uses this interpretation.

The 16-byte up vector starts at module offset 0x2AB8. Its first two
words belong to the compiled data block. The retail module supplies
eight zero bytes at 0x2AC0, immediately before the steering word at
0x2AC8. The link reserves and checks those bytes separately. Neither
the zero tail nor the steering word adds initialized data credit.

The GEN, INTR and SNOW dispatchers use fields in the compiled module
data objects. GEN loads the last two words of its 44-byte block.
INTR passes the address of a 24-byte message. SNOW copies the vector
at module offset 0xE00 and writes the resident wind components.
Each field stays attached to its defining object through the final link.
GEN's counter and INTR's indexed lists and counter occupy zero-filled
storage outside those declarations. The second INTR list proves an
indexed halfword access without establishing a capacity. No new data
bytes are counted. The GEN call at offset 1672 resolves to the existing
MAIN function with the same 1,376-byte fingerprint as the module manifest.

The FNPC dispatcher selects one of six 512-byte slots. It keeps
two arrays of six 16-byte vectors, six heights and two alternating
44-byte lights in the module's zero-filled tail. These reservations
are local to the module and add no initialized data. The vehicle
dispatcher takes the addresses of three callbacks through the module
base. All three must come from the same linked vehicle module. The four
engine sound block references bind to the existing 64-byte MAIN data
object used for loop playback. The two dispatchers match at both
proof bases across four FNPC and eight vehicle placements.

The two elevator routines select the door and elevator halfwords at
player offset 0x560. With stride 0x594 the fallback is player base
minus 0x34. Adding two strides to that fallback selects the second
player's pair. The link checks both halfword stores and both reads
before using the existing signed player relocation. The fallback
overlaps the multiplayer options range. It gets no storage of its own.
Both door modules check the sender against the actor ID at offset 2
before calling `ElevatorDoorStopCheck`. In `OBJ_DORP` the second actor
load follows the multiplayer test. Both modules link at both proof
bases, adding 5,580 unique bytes alongside 392 bytes in MAIN.

The display sorter reads the run byte, light count and selected index
that `EGSDisplaySort` writes at GP offsets 0x8C4, 0x8F8 and 0x900.
The writer resets the count and sets the index to -1 before walking
the light list. At 0x80014458 it scales the count by 16 and stores
three position words and a packed angle. At 0x80011CF4 `SortGs` uses
the same stride and reads the angle and flag from offset 12.
Both objects must reference the same four locations. The records begin
at 0x80124050, immediately after the interrupt pool. The link reserves
only the first demonstrated 16-byte record. The next known vector is
at 0x80124090 and the list traversal has no explicit capacity check.
No initialized data or producer code gains credit from this allocation.

`iBonesModRotateLegsAndArms` compares its actor with the first word of
each player record, just as `BonesModScalesAndAngles` does. The records
are 0x594 bytes apart. For other actors it reads offset 36 in a 76-byte
object record indexed by the signed ID at actor offset 2. This uses
the same object table as `ObjectBeamGetLensFlareSourceObject`. The
existing absolute references bind to these three allocations. The
combined link also resolves the skeleton adjustment, the scale and
angle pass, three movement loops and the pre-display update.

`CobjLoop` reads the same 16-byte neighbor lists at offset 0x90 in
`gLevData` that INIT uses in `SetupTerrain`. It checks the sector index
against `gTerrSectorCount` before indexing the 64-byte records in
`gTerrSector`. The list array at offset 0x28 agrees with `CobjInit` and
the forced-exit path uses the same neighbor layout and stride. These
three references use existing four-byte BSS allocations. The bit masks
use unsigned shifts, including bit 31. The combined link also resolves
`iMovementUpdateLoop4`, `iCollisionGobj2HotBoxes` and
`FriendlyGobjUpdateAfterCollision`.

`tools/message_link.py` checks the original relocations. At
`0x8002B608`, `SysPostMessage` reads `sysTable` and `gDispatchFunctions`.
`GameSysTableHook` addresses the game rows 24 bytes into the system
table object. The pointer at object offset 40 relocates to INIT's
`InitFunction_0A790`. Its call at offset 204 returns to `SysPostMessage`.
Six additional calls must reach actual INIT functions, including both
paths used by resident `RELOC_OBJ_SCEN`. The inherited scenery module
still receives no native credit.

The first MAIN link admits candidate imports to close this cycle.
Each final bank must supply its own providers. INIT's 39 callback words
must select the linked entries in GENERIC, AFRICA1, AFRICA2, JUNGLE3
and ARENA1. A single wrong relocation invalidates the table, even when
two functions have the same address. ARENA1's result callback chain and
the multiplayer gates on MAIN calls are checked separately. The final
MAIN link must preserve every unit in the first link.

The assembly block containing `EGSDisplaySortHMD` exports its existing
72-byte `EGSDisplayFixupMPC` tail to INIT. This creates no new code unit.
The model script operation retains the compiled string and all seven
local switch relocations. Its shared path has a single data owner.

### Animation callbacks and edge handling

The 23 action callbacks start at `gCASFuncList + 12` and the last
three occupy the first 12 bytes of `gCASAnimCBList`. The 38 frame-list
pointers start 12 bytes into that second object and end in the first
16 bytes of `D_80115FC8`. The next word points to an animation filename.
All 167 frame callbacks require relocations to linked functions. The
jump-up preparation callback calls the foot callback, so the old shared
label needs separate resolutions in the list and the caller. Slot 30
selects the frame-1 entry at `0x80110F5C` in the US file. The packed
action and animation indices serve as evidence and add no data credit.

`EdgeGobjInit` copies the first 1,341 words of `mEdgeDetectionInfo`.
The last four vectors serve the edge validator and constraint solver.
The validator uses both constant vectors at `0x8010E20C` and
`0x8010E21C` from the existing read-only data owner. The floor face,
four vertices, flag, edge probes, matrix and temporary face occupy
runtime storage. Both callers of `JoystickGobjGetIntendedClimbDir`
supply a four-word direction output at offset 14,328 in the work area.

### Other MAIN bindings

MAIN can bind a `D_XXXXXXXX` import to a named data export or vice versa
only when the address in that label is both the beginning of the recovered
data unit and the actual symbol location. Automatic views require one consistent address
across all candidate uses and disappear if the defining object drops out.
Code imports named `func_XXXXXXXX` or `sf_func_XXXXXXXX` require an exact
match to a single exported non-SDK MAIN function entry, not an interior label.
SDK aliases remain explicit so private builds and hosted replay agree.
Legacy names whose digits differ from their SF3 address still need explicit
bindings. Neither mechanism supplies arbitrary offsets or missing objects.

For example, `gCASAnimSeqList` points to 14 named sequences through address
labels. Its first slot references `D_801110BC`, a separate 60-byte unit
between the last callback terminator and `seq_auto_target`. The sequence
now builds separately from the callback lists. Its original extent and
fingerprint are unchanged; unresolved callbacks receive no credit.

`SysChangeLevel` loads `INIT.OVL` before calling `SysInitSound` at
`+0x154` and `ClearHeapBelow` at `+0x170`. Both calls require the final
INIT exports. The level block table has a null slot followed by 22
reader relocations. INIT's `gStallLoaded` label on the common string
count reset refers to a word at `0x801223C4`, not MAIN's byte at
`0x8012229C`. Only that object's verified store pair changes symbol.
The 4 KiB level read ends at `0x8012F3A8`; the CAS hip table uses a base
four bytes earlier and initializes rows 1 through 14.

The combined link reserves `_patch1Array` between the two assembly units
as 12 zero words of `NOLOAD` storage. The original exclusion and its hash
stay in force. Other runtime reservations include the 17 words written by
`ObjectSpecialLightDataInit`, the three-ID targetable list and its count,
and the generator's input and projected three-component vectors. The two
adjacent NPC cursor bytes have separate users: the five-slot scheduler
and the multiplayer visibility check.

The XA tick uses the existing callback, frame and context words. The AME
initializer clears 16 groups of 52 bytes. The following 16 byte registers
and macro pointer area end at the first channel record. These reservations
earn no data credit; both compiler switch fragments must link before the
152-byte table at `0x8010EA98` counts.

Runtime storage follows the pointer and record accesses in the sources:
`NPCInit` clears 11 list entries, `NPCFindGeneratorPath` scans five slots,
`CobjInit` indexes 115 collision records and initializes the two dummy
sectors and face buffers. The common table loader caps the item table at
40 records of 36 bytes, and `snd_InitVoiceAllocator` clears 24 channels
at a 72-byte stride. These are link-time storage views, not recovered
initialized data or claims about the original declaration names.

The first 244 bytes of `.sdata` define `_gp` at `0x80121938`. Their pointer
to `0x80123364` resolves to the second 44-byte `gPointSourceArray` record.
`InitPointSources` bounds the count and the final entry holds the sentinel.
Five 480-byte camera slots fit up to the 12-entry interrupt pool. The text
initializer accesses 175 sprites, 64 strings and eight windows.
The first camera's scene-list field is the contact list used by the renderer.
`SortHMDs` collects up to six visible models, with four ordering-table
slots per model. The same indices bound its draw-move packets, rectangle
scratch records, and per-model lists. These are uninitialized allocations
and earn no data credit.
The contact-force solver passes four 16-byte vectors and receives three
numerator/divisor pairs. The particle tracer uses separate 16-byte axis
and tip records and reads the existing first-camera flags field. These
scratch records also earn no data credit.
`LOSOverride` writes three coordinates and an activation word used by
NPC aiming. The shot and kill routines share the field at offset `0x10`
within each 36-byte weapon record; that view doesn't allocate a second table.
The LOS collectors use 20 hit records, 20 sorted hit pointers and 20
window records. The verifier writes at most seven hit/object pairs and
references the existing material tables and ray endpoint. The hit and
window scratch pools are `NOLOAD`, not recovered retail data.
`GobjLOSLoop` traverses the list heads in the existing dummy object
sector. `GTELOSLoop` sets the mode in the existing LOS face record
and clears `losSectorScratch`, a three-word object exported from the
existing assembly unit immediately before `EGSDisplayLOSSectorPolys`.
The alternate viewpoint uses a 36-byte view, an 80-byte SDK coordinate,
and two copied world matrices.
The collision frame includes the node pointer read by the frame setters.
`_LOSPoint2Point` copies its 20-byte dummy window result record.
The teleport producer caps the request queue at four 60-byte records. The
enemy iterator resets and advances one shared byte. Terrain activation uses
the pointer initialized by the world loader, and `generatedID` holds the
pending NPC's 16-bit ID. The damage path writes a temporary 16-byte vector
and reads a field within weapon record 31, not a second weapon table.
The target initializer clears the callback slot read by `FindTarget`.
Targeting, weapon drops and NPC generator reloads reuse the existing
object-info pointers; weapon drops also use the first player's camera field.
The level NPC string table holds six typed string entries loaded by INIT.
`PickupObjectSet` uses a separate ten-entry shared pickup list; its player
lists are fields in the existing player records, not in the camera array.
`DamageExplosion` and `DamageGasCloud` reference the existing velocity
and camera-shake constants rather than emitting duplicate local constants.
The gas cloud timer uses the same 36-byte state record as its initializer.
The MAIN stall filename buffer reserves the ten bytes needed for the
longest retail caller name plus `.OVL` and its terminator. The menu and
movie callers use the existing initialized name strings.
`NPCKillParachuter` reads the Y component of the existing `pcPos` vector.
`iSniperClearMode` calls the already recovered `PlayerSniperShoot` entry.
The level alert byte and sneak-fail object halfword written by INIT are
MAIN storage. Damage handling uses the existing initialized callback word.
`NPCListAdd` selects one of five slots. `NPCInitSlot` uses that index
for the target, movement, and movement-CAS arrays; INIT initializes the
same five movement records. Activation request IDs and timing fields
reserve only the widths used by their writers and readers.

The event and script stacks share a depth counter. Their halfword and
pointer strides fit ten slots each before `gModelHeaders` and `D_80140958`;
the preceding script pointer array fits 64 entries. These are bounded
NOLOAD views, not claims about the game's maximum safe recursion depth.
Unused declarations from inline headers (for example, `ssLevelScript` in
`PushScriptState`) are not dependencies unless a REL or RELA entry uses
their symbol index. Every actual import must still resolve.

The 48 script condition slots link as one 384-byte `ssCondArray` at
`0x80117DD0`. The five numbered callback labels `ssCond25` through
`ssCond29` resolve to the corresponding verified C entries. This closes
`ssEvaluateIf`, not the separate 128-entry command table.

Private builds also verify the original `LIBGS` member `GS_123` declares
four 32-byte BSS matrices (`GsIDMATRIX`, `GsIDMATRIX2`, `GsWSMATRIX`
and `GsWSMATRIX_ORG`).
`GsInitCoordinate2` uses the first via its original HI/LO pair, while
`EGSCameraCreateRetail` copies the second as `cameraDefaultParameters`.
`GsSetView2` uses the last two. Its `GsGetLw` dependency references
the 128-byte `DSTACK` in `MATRIX`, including a `DSTACK - 4` relocation,
not a second allocation. `GS_001` supplies `PSDCNT`, `POSITION` and
both origin offsets; `GLOBAL` supplies the packet pointer.
`Gssub_make_matrix` references the member's own `GsIDMATRIX` BSS
definition and the 35-entry switch at `0x8010E3A8`. Four local labels
resolve the switch without adding functions or counting its alignment.

`PushMatrix` and `PopMatrix` share the unique 784-byte `MTX_006` data
section. The second diagnostic starts 49 bytes into the same string block.
`InitGeom` references `MSC00` data at `0x80120FF8` inside the existing
`gPanTable` report extent. Its zeros are not unique; both original
relocation pairs must resolve there. `PATCHGTE` contributes a separate
16-byte BSS section, not initialized data.

MOVIE links seven whole, relocation-free `LIBCARD` members from their
pinned original objects. Hosted replay exposes those exports only inside
MOVIE. `StartCARD` calls the local `StartCARD2` and three resident MAIN
providers. This does not make `MemCardInit` available to MAIN.
MAIN controller polling uses eight 60-byte device records followed by
two 34-byte input buffers (a header and four eight-byte packets per port).
Both allocations are runtime storage only.

`VSync` uses the existing C objects at `GsADIVH+18`, `GsADIVH+22`,
`D_8011AA5C` and `D_8011AA60`, plus `Vcount` and `D_8010E788`.
The original LIBETC member's 24-byte `.data` suffix and 16-byte diagnostic
each occur exactly once in MAIN. The unused eight-byte prefix differs at
byte six, so the link keeps the recovered C data and rejects references
into that prefix.

`ReadInitPadFlag` uses `padIntFunc+32`. Those last 16 bytes match the
original LIBAPI PAD `.data` section uniquely at `0x80121038`. The five
preceding callback pointers link against the five starts identified by
the original PADIF data relocations. All 1,572 bytes of callback text
link together; the 12 trailing alignment bytes remain excluded.

LIBPAD exports are not contiguous in retail. For example, PADCMD's
reference to `.text+2932` links as `_padCmdParaMode+32`, not as an
offset from the caller's retail address. Each target must be inside
the named original export. PADMAIN uses only its matching data suffix
from +8. PADPORTD has a separate 16-byte data object at `0x8011FB6C`;
the next word is not part of that SDK section.

MOVIE keeps the complete LIBCARD PATCH text together, including its
152-byte private prefix. Its 24 relocations use local text, a 16-byte
MOVIE-only BSS allocation, `EnterCriticalSection` and `FlushCache`.
The first 48 bytes of LIBMCRD INIT link as `MemCardInit` against both
local card wrappers and MAIN `_bu_init`. The following `MemCardEnd`
is not present in that placement. Replay checks both wrappers in the
final MOVIE link; no card exports are shared with MENU or TITLE.
After the standalone links, MAIN links again with just the verified
`MemCardInit` export for `EGSDeviceControllerInit`. All providers from
the first resident link must keep their addresses. Other overlays never
use this second link as their import source.

INIT's fire table has seven keys and seven list heads: the insertion
and cleanup loops cap the index at six. The infrared filename pointer
starts at +0x3C, not after an eighth head. The 32-by-16 halfword shadow
texture ends at the initial sound table. The eight ambient object records
leave four bytes at the end of INIT unclaimed. `SYSCameraInit` clears two
adjacent resident buffers and the two-pointer `gCameraList`.

Both SF3 menu text loaders write 120 pointers, ending exactly at their
respective file boundaries. The links check these runtime ranges against
the initialized sections and the authenticated zero tails. They do not
count the runtime bytes or intervening gaps as linked data.

The damage-effect link uses LIBGS `GS_107`'s two 32-byte allocations,
`_LC` and `GsLIGHTWSMATRIX`, and the direction vector at
`particleEffectTexture+216`. That closes `iDamageShowParticle` and
its 96-byte switch table. Pickup initialization clears four locked
and 25 ordinary string entries. Save restoration uses 30 frames of
36 bytes each. None of those runtime arrays add data credit.

The CD link combines the pinned PsyQ 4.5 BIOS prefix with PsyQ 4.4
exports. The prefix is eight bytes longer than the 4.4 version, so
section-relative calls to the prefix, `CD_sync` and `CD_flush` resolve
through their individual providers. The five-case table at `0x8010ED80`
uses the 4.5 labels. `CheckCallback` reads the verified INTR data prefix;
the three `CdControl` variants use the 128-byte SYS table inside
`CD_read_dma_mode`. XA playback wraps eight 32-byte cues immediately
before its 16-word sector header.

The INTR table supplies four labels inside `SetIntrMask`. Its callback
wrappers, VSync and DMA initialization link together, with both 48-byte
data sections checked against the game. `CdDataCallback` calls the
resulting `DMACallback`. The CDREAD link retains four private callbacks,
`CdRead` and `CdReadSync` in one object. It translates all 135 retained
relocations across the omitted 416-byte `CdReadBreak` range and rejects
references into discarded code.

The graphics link places 17 LIBGPU SYS exports from seven retained text
ranges. It rebases 601 relocations and verifies the 15 callback pointers
inside `SetDrawEnv`. The original version header differs from retail, so
the link uses the recovered data owners, not a copy of the SDK section.
The 336-byte scratch area and 6,144-byte `_que` are separate runtime
allocations. The display uses ten ordering tables, two packet pointers
and five 68-byte infrared records. None of these allocations count as
initialized data.

`GsInitGraph` enters `GsInitGraph2` at byte 104 of that export, not
at its first instruction. Both initializers share the GS_001 draw and
display environments. Their sizes (92 and 20 bytes) and the GS_104
clip and lighting words come from the original library declarations.

The loader uses absolute linker symbols, not the data that happens to
occupy a load address. MAIN's startup clear ends at the texture cache.
The 40 KiB cache ends at the common TITLE base. TITLE and TITLE2 have
different file ends; only TITLE2 ends at the INIT base. INIT in turn
ends at the HUD archive. Both MAIN links assert these boundaries, and
INIT's `ClearHeapBelow` uses the resulting file size, 73,136 bytes.
These markers carry no code or data credit.

`CdSearchFile` uses the original ISO9660 member's 9,216-byte directory
workspace. Its end pointer is a comparison bound, not a reference to the
following XA cue. The system stack and cached overlay name, the callback
tables, and the level-name pointers now compile as three groups. This
keeps an unresolved callback from blocking unrelated data. All five
original units retain their addresses, sizes and fingerprints.

Four writable intervals inside MAIN text are checked against the existing
non-code exclusions and the original zero bytes: the sort pointer, two
display words, the LOS face selector and two LOS pointers. The linker
reserves them as `NOLOAD` storage, without counting them as code or
recovered data. The two 27-entry movie sector tables and 30-entry move
queues likewise supply runtime addresses only.

The CD stream ring uses the original CDROM and C_005 storage declarations,
including a two-byte sector offset and the interrupt flag shared with MOVIE.
The BIOS mode word and the two 16-byte callback workspaces are separate.
`VectorNormal` calls `VectorNormalSS+48`; `CD_init` installs the handler
at `CD_set_test_parmnum+12`. Both offsets follow original member exports,
not the distance between functions after linking. The five `PadInfoAct`
branches also require the original PADENTRY table relocations. MENU and
MENU2 call the resident `InterfacePlaceQuad`; the MOVIE setters and frame
wait use only their own linked data exports.

The MOVIE link verifies all five LIBPRESS export spans against their
original object extents, 90 relocations and retail hashes. The linked MOVIE
read-only object supplies the decoder constants and all 97 memory-card
switch entries once. The 1,012-byte DecDCToutCallback span and 24-byte
UserFuncComplete span each include eight original SDK alignment bytes.
Those bytes are already within the two pinned SDK units. No additional
padding range or compiler overrun earns credit. Writable storage follows
the reconstructed US objects, including the two words that differ from
the library's decoder data.
The two menu banks use separate cursor records and setters. Only TITLE2
owns the pointer slot at `0x8015E5F0` within its file.
TITLE initializes the corresponding pointer and cursor beyond its own
file, inside the shared allocation bounded by TITLE's end and INIT's
origin. Neither allocation extends the authenticated file. The menu and
title banks can use relocation-free literals and fields extracted from
their compiled objects; partial objects earn no data credit.

The SPU link checks the original SPU register and diagnostic sections,
the allocation exports in S_M and the referenced S_INI data after its
version header. DMA and transfer calls into other exports follow the
original target and offset even where intervening functions were omitted.
`FindFreeCallback` scans five records and the periodic counter writes four
words in each. The resulting 80-byte runtime pool supplies the resident
stream callback used by MOVIE. INIT's path wrappers share `iPathSetupEX`,
which calls MAIN's `LevelGetPathInfo` and `MovementGobjBasicInit`.

INIT's `.HAN` and other file-name literals come from relocation-free
declarations in the compiled read-only object. They can supply callers
such as `LevelCreateGOBJ` independently of the callback table. The full
table now links through the five verified bank entries. The subobjective reader's two 256-byte buffers
end at `0x8012B1E0`, bounding the `0x378`-byte objective record. The INIT
interaction counter addresses this record at `+0x24`, matching the count,
type and message offsets used by MAIN. The multiplayer flags likewise
belong to the 196-byte record cleared at startup, not a separate allocation.

Native BNRs link separately at both proof bases. The private build compares
the sections to the authenticated module files; source-only replay checks
the same unit hashes at both bases. Run `match_bnr_modules.py` with
`--image` and `--target-exe` to check packed-disc placements independently.

For LIBCD, LIBPAD and LIBSPU, high and low relocations must agree on
both symbol and addend. A section-relative pointer into a PAD routine
stays inside that routine. In the SPU data section, offsets 16 and 20
are inside the 24-byte `_spu_RXX` object; later fields bind to their
own exports. The SDK calls and their data providers must all survive
the combined link. Script command names that refer to those dependencies
do not earn partial credit for the command table.

`SpuSetKey` and `_SpuSetAnyVoice` share `_spu_RQ`, a 20-byte BSS
declaration from LIBSPU's `SPU` member. The latter's biased address uses
the original negative addend, not a second allocation. The sound tick
uses 24 auto-free bytes and 24 envelope halfwords. `snd_InitEventEngine`
clears 32 events of 36 bytes and `snd_SRAMInitMalloc` clears 17 nodes
of 24 bytes. The controller switch uses six 16-byte vibration records.

`sprintf` and `jtbl_8010E460` form a cycle. The original LIBC member's
45 switch relocations target 13 distinct offsets inside `sprintf`. Those
offsets become zero-size text labels, not extra functions. The source C
table resolves back to them; the code resolves its two strings, table and
16-byte data block against linked C objects. This also resolves
`__relocDispatch` and the first MAIN trampoline, `__reloc` at `0x80010000`.
The memory descriptor in `data_8011FC70.c` now uses that real symbol,
`hmdMin` and the damage direction vector. This is not a bootable image.

The `_spu_isCalled` report unit combines the last 16 bytes of LIBSPU
`S_INI` with all 288 bytes of `S_N2P` pitch data. The original member has
no data relocations: `0x800E8000` packs two pitch values, not a function
address. `_spu_note2pitch` uses offsets 16 and 40 in that unit.
`SpuSetCommonAttr` and `SpuSetVoiceAttr` share `jtbl_8010EE30`; the latter
also uses `jtbl_8010EE90`. The 30 original switch entries resolve to
internal text labels. Neither alignment gap contributes linked bytes.

`SysPlaySong` now links through `iSndCalcVolPan` and `snd_PlaySoundVolPan`.
The sound storage covers the six bank slots through the menu bank, three
16-byte XA records, eight 28-byte loop slots and five 12-byte excite records.
The quip and queue fields are views into the XA records, not extra allocations.
These runtime definitions contribute no initialized data credit.

`SaveClearData` clears 6,864, 176 and 8,624 bytes. `SaveMemoryCardLoaded`
independently copies 39 start-of-level slots of 44 words, one player slot
of 44 words and 2,156 level words into those same three buffers. These
definitions support the save and restore paths, including
`SaveRestoreContinue`. MAIN's `gameSysTable` record 1 points to INIT at file offset
`0xA918` (`InitFunction_0A790`), which calls MAIN's `SysPostMessage`.
The linker removes unavailable INIT providers and their MAIN dependents
until both sides agree, then checks imports against the separate linked
images. This resolves the particle floor dispatch call to `VIRTUALObjInit`
and the stream callback comparison against `AckVram`. INIT exports are not passed on as resident
MAIN symbols to other overlays. INIT's `InitMasters` and `FindMasterAnim`
use two MAIN pointer slots and the actual halfword count. Resolving the
allocator, registration, box and cache calls also links `EGSAnimSimpleCreate`
back to MAIN's `GameCameraCreateScrimAnim`. The `NPCDispatchInit` edge
also resolves through the complete `LevelCreateGOBJ` link.

The LIBCD BIOS check relocates the original `.data` and compares the 792
bytes from `CD_cbsync` through the end of `CD_intstr` with retail. The
preceding eight-byte SDK tag differs between 4.4 and 4.5 and is not part
of this comparison. The BIOS pointer at section offset 748 targets the
48-byte section reservation, not the separate `StMode` symbol. The CD
volume and sector routines use fields within `CD_intstr`; `CdMix` now
resolves through `CD_vol`, allowing the memory-card stereo setting to link.

The FOG links resolve each mission's state against that image's own
exports. For instance, `0x801511AC` is an AFRICA2 state word but also a
TITLE2 string. Only AFRICA2's definition can satisfy its clear routine.
The AFRICA1 callback uses MAIN's continue flag, first player and
`CASRequestAction`. None of these local definitions are shared between
missions. Only the selected entry points supply INIT's loading table.

MAIN class 112 is the single `R_MIPS_32` at `gDispatchFunctions + 448`.
Only AFRICA2's boulder handler can supply it. The linker closes that cycle
with MAIN and INIT, then checks the final bank export. AFRICA2 can import
only `LevelCreateGOBJ` and `PathSetupEX` from INIT. Missing targets remove
the cycle rather than letting a different bank at the same address stand in.

`DamageExplosion` has a different reverse edge: the multiplayer flag
load at `+0x154/+0x158` and branch at `+0x160` gate the call at `+0x194`.
That call must resolve to ARENA1's `MultiPlayerDamageRadius`, with its
own MAIN dependencies satisfied. ARENA1 receives no AFRICA2 or INIT
imports. All 20 multiplayer placements select ARENA1.

### Stream completion, sound and playback

`SysStreamTextureCacheOverlay` copies the filename suffix and clears the
first byte of the 16-byte `tcOverlay` array. `DataStreamCallback` restores
that byte from the tagged context. `SysSetSongVolPan` calls the six-argument
pan sweep at `0x800FD278`, then `snd_SetSoundVolPan`. These functions and
`SysSoundUpdate` now link in MAIN.

`SysPlayMovie` requests the MOVIE bank through the stall path using the
`MOVIE` token and `%s.OVL` format. The startup path loads the same bank.
MAIN's playback imports are limited to five direct calls. The offsets
below are relative to the start of each caller.

| Caller | Call offset | MOVIE provider | Address |
|---|---:|---|---:|
| iSysStartMovie | 0x28 | MovieSetStreamBufferNumSectors | 0x80147650 |
| iSysStartMovie | 0x30 | MovieSetDoubleDecodeBuffers | 0x8014762C |
| iSysStartMovie | 0xEC | MovieOpen | 0x80147660 |
| SysStopMovie | 0x98 | MovieClose | 0x80147CE0 |
| EGSDisplayDraw | 0xF0 | MoviePlayNextFrame | 0x80147960 |

After `MovieOpen` succeeds, `SysPlayMovieCB` calls `EGSDisplayAddMovie`
to set bit 1 of the first camera's flags. `EGSDisplayDraw` tests that bit
before calling MOVIE. `SysStopMovie` removes the flag. Each of five cameras
uses two screen slots for draw packets and centers. The frame history
wraps at 100 ticks; its clock reads use the word `ServiceCallbacks` updates.

The linker checks each call relocation, requires a matching MOVIE text
owner and checks the final MOVIE exports. The seventh argument to
`MovieOpen` supplies ring-buffer space at the heap origin, immediately
after TITLE2. MENU and MENU2 occupy the same cache but cannot supply
the playback calls. Both playback paths and `MoviePlayNextFrame` now
link with their resident dependencies.

The state-4 sprite sorter uses a separate title-bank pointer. TITLE
allocates `0x1D524` bytes. TITLE2 skips the first `0x29810` bytes of a
`0x46D34` allocation, leaving the same amount. Both initializers store
the pointer at `0x8015E5F0`. The final MAIN link requires both providers
before using the two 512-byte screen buffers starting at `+0x1D124`.

### INIT object setup

The door, path, effects, generator, elevator and vehicle initializers
use INIT's `LevelCreateGOBJ` at `0x80161B70`. Some labels still use an
earlier build's address. The recovered callee, the isolated relocation
target and the combined retail call must agree. The object-info table
indexes 76-byte records through the pointer at `0x80121BFC`. Its neighbor
at `0x80121C00` points to the object-pointer array. INIT's loading-screen
buffers occupy uncredited runtime storage. `AnimateLoadingScreen` shares
a compilation unit with `LevelSpecificInit`. Both now link.

The two menu banks each call their own `iMenuDeleteSlider` through
`MenuCallee_30C8`. MENU calls `0x80148604` and MENU2 calls `0x801485A4`.

### Clock, queue and interface links

`EGSDeviceCounterInitSystemClock` registers `ServiceCallbacks` with
`VSyncCallback`. Both access the same four-byte counter at `0x80122268`.
Timer initialization and polling share the list and pool used by
`SysExeTickQueueTimer`. `SysCopyMsgQueue` reads the end-of-level flag
at `0x801222FC` to suppress types 9 and 15. This flag is one byte.

INIT clears the interface buffer and writes the two words at offsets
12 and 16 of the existing interface state. MENU and MENU2 use separate
sprite slots when leaving the selection screen. TITLE2 uses two arrays
of 27 border packets, each 48 bytes long. The linker checks that field
references stay inside their respective arrays. The level animation
takes both the start flag and the step. Small data declarations used
by these links retain their original bank and leave their parent units
incomplete until every dependency of the full unit resolves.

### MAIN working storage and MOVIE callback tables

The list initializer chains 910 three-word nodes. File loading copies
144 words into the FOG header. Animation startup and allocation traverse
the same 14 records at a stride of 172 bytes. The two camera save and
restore paths agree on two 32-byte matrices and two projections. The
shadow and target loops bound their pools at six 60-byte and eight
8-byte records respectively. These allocations and the scalar slots
used by the other MAIN callers are BSS. They add no tracked data.
The MAIN changes link 21 more functions (4,176 bytes).

MOVIE uses a single compiled 824-byte read-only object. Its 51 accept,
23 read and 23 write callback pointers must agree with the corresponding
compiled C or original SDK switch destinations. The memory card paths add
21 linked functions (7,968 bytes). The five retained decoder exports add
1,232 bytes. The resident `SysStopMovie` dependency now resolves.

### MOVIE memory card events

The MOVIE link adds 24 SDK functions (2,556 code bytes) for card startup,
shutdown, VSync, event handling and synchronization. The private build
checks the original LIBMCRD members, converts the retained PsyQ relocations
and requires the resulting MOVIE exports. Its three SDK BSS allocations
add no data credit. The public replay checks the same function inventory
against the SDK manifest and uses the existing verified spans.

### Title save and animation dispatch

State 4 loads the selected title bank and retains or loads MOVIE in
the texture cache. `SysSaveScreen` calls TITLE at `0x80156D78` or
TITLE2 at `0x80159FD0`. Both title startup routines call MOVIE's
`MemCardStart`. No other cache overlay can provide that import.
TITLE2's save function now compiles separately. The eight alignment
bytes at each split boundary stay uncredited.

The two mode tables have different shapes. The linker retains all
leave fields, including their original callback relocations. On
TITLE's initial mode 16 the load reaches the first cleared packet word.
TITLE2 has a seventeenth row. The cold save paths demonstrate three
and four stack entries respectively. These are minimum observed
extents. TITLE2's 27 multiplayer and 12 single-player name pointers
must reference the original strings in order. These field and string
views carry no separate unit credit.

The US loader and iAnimateTitle use the same selection byte. The link checks
the two overlay names, the loader branches and the dispatch instructions.
Each call must have a single R_MIPS_26 relocation at its expected offset
and a matching function in the final link of the selected TITLE or TITLE2
file. Only iAnimateTitle imports these two handlers. The TITLE wrapper
forwards both the start value and the step to the level or memory card
animation. This adds six linked functions (1,504 code bytes). The two
overlays retain separate address spaces.

### Menu animation and radar

The pointer at `0x8010D1A8` relocates to the linked `iAnimateFade`.
The following style data feeds `iAnimateMenu`. Its two 25-entry
switch tables begin at `0x8010D370` and `0x8010D3D8`. Both require
all 25 local text relocations and their own exact data hashes. The
four-byte gap remains excluded. The last four bytes of assembler
padding are outside the pair.

`InterfaceSetRadarWorldRadius` writes two halfwords at `gInterface`
offsets 8 and 10. `iInterfaceUpdateRadar` reads the same pair and
loads the blink period at GP offset `0x508`, the two-byte storage
already exported as `ssScriptSelectedItem`.

### Fog sort table

The US `EGSDisplaySortSector` producer checks the count against 95,
multiplies the index by 32 and writes through offset 28. The link
checks those instructions in the authenticated executable before using
the runtime array at `0x801240A0` and count at `0x80122224`.
The draw pass brackets traversal with `PushMatrix` and `PopMatrix`.
Both fog-sort calls pass a mode (0 or 1) and the camera address in
the first two registers and discard the packet count. Debug output
uses the existing eight-byte `lastMessage` buffer.

### Sector holds and level data

`SHReq` appends four-byte sector-hold records consumed by
`TerrainUpdateActivation`. The linker reserves the interval between the
camera cache end and `gVRAMMap` as uncredited runtime space. This bounds
the reservation, not the original declaration or a limit checked by the game.

`LevelLoadHMD` indexes 165 common and 20 additional block pointers. The
two name-list terminators bound one shared runtime range ending at
`gMpGameInfo`. Pickup and use-list address calculations derive
from the player base with signed offsets. The nonplayer path selects
one stride before the first player field. The second player path adds
two strides to that biased address. These accesses overlap the HMD
range without establishing additional objects there. INIT's two
attachment arrays likewise retain the original one-based indexing
through a negative four-byte relocation addend.

AFRICA2 smoke calls MAIN's `ParticleSmoke`. Its texture lookup uses the
sprite pointer at `gMultiTextures + 20`, which is available only when
the entire three-record descriptor object links. `SetupMultiTextures`
indexes 6, 4 and 4 sprites of 44 bytes. `ParticleInit` and the allocator
share a pool of 120 records of 116 bytes; initialization starts 32 bytes
inside each record. These runtime arrays and field names add no data credit.

`AnimateInit` clears seven active flags at a 100-byte stride, matching
the slot search in `iAnimateGobjAddToAimList`. The display's 60 damage
decals (56 bytes each) are separate from the 16 queued damage packets
(32 bytes each). `ObjectInitData` and `ObjectGetSong` share an eight-entry
sound table ending at `0x8012FAEC`. All four arrays are runtime storage.

The inventory UI uses 83 map records, 42 temporary sprites with a parallel
length array, two 40-byte navigation lists and 30 animation slots with
matching owner words. INIT clears 42 rows of four message pointers and
two adjacent string arrays backwards from their last words (36 and 39
entries). The linker exposes those last words as fields, not extra arrays.

Other multi-section objects, unconverted SDK members, relocatable BNRs (including
on-disc-only `OBJ_SCEN`), level scripts and the opaque span receive no
combined credit from isolated checks.

## Retail scope

The retail level overlay manifest pins 19 single-player `FOG/` placements
(GENERIC, AFRICA1, AFRICA2 and JUNGLE3) and 20 multiplayer `FOG2/` arena placements
(ARENA1). The `level_overlay_code` and `level_overlay_data` categories count
each unique module once. The per-module categories are `overlay_generic`,
`overlay_africa1`, `overlay_africa2`, `overlay_jungle3` and `overlay_arena1`.
See the [level scopes](../config/level_overlay_scope.json) for offsets and hashes,
and the [standalone overlay scopes](OVERLAYS.md) for the six `BIN/*.OVL` files.

The PS-X payload begins at `0x80010000`. The SF2 prototype linker map ends
its core `.text` with a 16-byte `FlushCache` function immediately before
`.rdata`. That function's bytes occur once in the SF3 retail executable, at
`0x8010B500`. The following bytes are padding and read-only data, so the
exclusive SF3 core code end is `0x8010B510`. The SHA-256 of this exact range
is in `config/bytematch.json` and is rechecked against the local retail EXE
when generating a report.

Unrecovered code is represented as target-only objdiff units. Their provisional
function boundaries come from direct `JAL` targets within the range, plus
unit boundaries around verified functions. This gives a full byte denominator;
the current function count is an estimate, not a confirmed symbol inventory.

## Standalone overlay data

`config/overlay_data_objects.json` (same format as SF2) records, per standalone
`BIN/*.OVL`, its runtime load address and data sections, and one data object per
section rebuilt from `src/data/overlay/*.c` by `tools/match_overlay_data.py`
(pinned gcc 2.7.2, `-G0`, linked at load address + file offset; CI runs
`--verify` against the tracked fingerprints, locally `--target-exe` also compares
the retail overlay bytes). `tools/overlay_progress.py` partitions each overlay's
reviewed non-code ranges (`config/overlay_data_scope.json`) into these objects
and gaps; a recovered data unit earns `matched_data` only with its exact
compiled bytes.

* Load addresses: INIT `0x8015E978`; MENU, MENU2, MOVIE `0x80146950`; TITLE,
  TITLE2 `0x80150950` (every in-overlay `jal` target lands on a function
  prologue at that base).
* The id word occupies `[0,4)`. Read-only data starts at byte 8, or at
  byte 0 for INIT, which has no id word. Initialized writable data follows
  code. The manifest records section boundaries and excludes known alignment
  and unclassified trailing zeros.
* Objects are split at code references, pointer targets and string literals.
  Names come from the SF2 overlay data (SF2 SYPHON.MAP / SF2 `overlay_data_objects.json`)
  where the SF2 object aligns uniquely with SF3 bytes (pointers compared through
  their targets): `mMapPlayerPointerOffsets`, `mMainLinks`, `controllerAssignments`,
  `mPresetControllerConfiguration`, `mFileHeader`, `LoadLevFileBlock`,
  `mBorderPaletteColors`, `gParticleTextureFnames`, `gBulletTextureFnames`; the
  TITLE switch table has the authored name `titleModeTargets`. Other
  unidentified objects use `D_<address>` placeholders.

| Overlay | id word | .rdata | .data | Total |
| --- | ---: | ---: | ---: | ---: |
| INIT | - | 1,216 | 856 | 2,072 |
| MENU | 4 | 1,136 | 1,278 | 2,418 |
| MENU2 | 4 | 1,064 | 1,226 | 2,294 |
| MOVIE | 4 | 824 | 4,160 | 4,988 |
| TITLE | 4 | 1,358 | 2,152 | 3,514 |
| TITLE2 | 4 | 2,416 | 2,924 | 5,344 |

All 20,630 standalone overlay data bytes match. The five id words each
have four bytes of excluded alignment. Two more boundaries follow the
retail references and the compiler output.

* MENU and MENU2 each end their initialized data with a 16-bit repeat
  step. The two loads and two stores in each joystick handler use that
  width. The following two zero bytes per overlay are excluded.
* TITLE uses the format at `+0x52C` through its terminator at `+0x531`.
  The next reference is the nine-entry jump table at `+0x538` in
  `TitleFunction_056AC`. Its 36 bytes have the same SHA-256 as the table
  linked with the function. The six bytes before the table and four
  bytes after it are excluded.

The same manifest covers the FOG level modules and the DLF.RFF object modules:

* FOG modules (GENERIC, AFRICA1, AFRICA2, JUNGLE3, ARENA1; runtime base
  `0x80150950` from `config/level_overlay_functions.json`): id word `[0,4)`,
  `.rdata` `[8, code_start)` and `.data` `[code_end, meaningful_end)` (before the
  0xCD sector padding); 688 bytes in 14 objects (`level_overlay_data`; the 5 x 4
  id-word padding bytes leave the denominator as for the BIN overlays).
* OBJ_*.BNR modules with a nonzero tail after their code (GEN 44, INTR 60,
  PARA 72, SCEN 1,584, SNKF 80, SNOW 64, VEH 128 = 2,032 bytes; nominal load
  address 0, as in SF2): data from the code end up to the last nonzero word, in the
  module's own `overlay_obj_*` category (`overlay_data` aggregate). The trailing
  zero suffix stays excluded.

The 39 overlay objects reproduce all 23,350 scoped data bytes.

## CI behavior

On pushes and pull requests, `.github/workflows/bytematch.yml` rebuilds the
main, standalone and module-separated FOG overlay C routines, checks report provenance, and runs
`python tools/matching.py --verify` against the rebuilt exact matches.
Only then does CI upload `SCUS_946.40_MAIN_report`, `SCUS_946.40_MODULES_report`
and `SCUS_946.40_RETAIL_report`. The workflow includes no game data or upload
token. ByteMatch accepts history from successful default-branch push runs.

The artifact format and push-run behavior follow the
[official ByteMatch guide](https://bytematch.dev/docs/getting-started).
The README badge uses `matched_code_percent`.

## Updating the report

1. Build authored SF3 C and verify its bytes against the local retail
   executable and overlays:

   ```sh
   python tools/match_shared.py --verify --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/match_overlays.py --verify --analysis-root analysis
   python tools/match_init_overlays.py --analysis-root analysis
   python tools/verify_overlay_scope.py --extracted analysis/retail/extracted
   ```

   Local rebuilds can opt in to speed: `SF_MATCH_JOBS=N` builds N source files of
   `match_shared.py` at a time (keep it small on a shared machine), and
   `SF_MATCH_CACHE=1` reuses compiled objects from `local/build/compile_cache`
   keyed by the preprocessed source, every compiler/assembler/linker input and the
   matcher tool bytes. Every function is still linked and compared with its
   committed fingerprint. Both switches are forwarded into WSL; CI does not set them.

   Routines that were hand-written assembly in the original (GTE code, non-ABI
   register interfaces, trapping add/sub, no compiler frame) may be matched as
   assembly sources under `src/asm/` (one routine per file). Their ledger rows carry
   `hand_written_assembly: true` and the per-routine `hand_written_evidence`, take no
   compiler settings, and are assembled with GNU as (`-march=r3000 -mabi=32 -EL
   -no-pad-sections`) and linked/verified like C. They count in `main_code` and are
   also shown on their own in the `main_asm` category, so the C-matched share is
   `main_code` minus `main_asm`.

   For recovered FOG C, verify all 19 original containers and the actual
   main/INIT loading chain, then compile each unique module separately:

   ```powershell
   python tools\match_level_overlays.py --image "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --target-exe "D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40"
   ```

   Both input arguments are required together; omitting both is the
   source-only CI fingerprint rebuild, not fresh original-image proof.

2. Generate target-only ELF units for uncovered code/data and matched
   base/target ELF units for recovered C. The tool runs objdiff and stages
   the report:

   ```sh
   python tools/matching.py --target-exe analysis/retail/extracted/SCUS_946.40
   python tools/bytematch.py --ci
   ```

3. Commit the metadata report, build summary, and provenance under
   `config/progress/SCUS_946.40_MAIN/` with the source changes. Confirm the
   ByteMatch site displays the new commit and byte total after the successful
   default-branch run.

The staging validator checks target and overlay file hashes, scoped-range
hashes, category totals, unit source paths, and source/provenance digests. It
rejects binary payloads in the report. CI reproduces both matching builds
before publishing the metadata artifact.
The raw scope and progress JSON files use enforced LF checkout bytes through
`.gitattributes`; source digests normalize CRLF, but their raw provenance
hashes do not. Do not edit stored hashes to conceal an EOL mismatch.

## Main-code exclusions

`config/main_code_exclusions.json` lists ranges inside the core code range that
are excluded from code. Only named data ranges have separate data units.
`bytematch.py` verifies each range's SHA-256 against the retail EXE and
subtracts it from the `main_code` total (the provenance pins the file's hash).

| Range | Bytes | Content | Evidence |
| --- | ---: | --- | --- |
| `0x800C6168`-`0x800F2980` | 182,296 | player-animation HOG (166 blocks) followed by [CAS and XA tables](DATA.md#main-layout), terminator and alignment | The terminal HOG offset puts the archive end at `0x800EF7D4`. The last game function returns at `0x800C6160` (`jr ra` + delay slot); the SDK starts at `0x800F2980`; no J/JAL target or recovered function inside. |

The LOS routines also use three writable words inside the text range. LOSRotBoxV
sets the face selector at `0x8009BDEC` for each triangle and stores its two
pointer arguments at `0x8009BF68` and `0x8009BF6C`. EGSDisplayMalloc writes the
allocation pointer `gSortInfo[0]` at `0x8001CD9C`. These 16 bytes contain zeros
on disc and receive their values at runtime. The exclusion manifest records
their load/store evidence and retail hashes. Like the `_patch1Array` work
buffer, these slots receive neither code nor initialized-data credit.

Four display words at `0x8001D7A0` through `0x8001D7AF` are excluded
from code. The first two hold the flash intensity and ambient light
defaults, adding eight initialized bytes to `main_text_data`. The other
two are cleared at runtime and remain uncredited. The [display
references](DATA.md#display-defaults-embedded-in-text) establish the
boundary independently of the SF2 comparison.

The normalized-vector lookup table `_nrm_dat` occupies 384 retail bytes at
`0x800C1184`. Its halfwords are initialized on disc, and `main_text_data`
tracks the complete C reconstruction in `src/data/nrm_dat.c` as matched data.
Each of its 192 entries is `floor(32768 / sqrt(n))`, for `n=64..255`.
Its existing data extent and code exclusion are unchanged. The 96-byte ParticleTransformWorldToScreen
slot at `0x800784F4` starts empty and receives code at runtime from
EGSDisplayTransformWorldToScreen. Its exclusion ends at `0x80078554`, where
the static return epilogue begins. The linked 192-byte `ParticleUpdateGlass`
allocation includes a 96-byte ELF object at that location between its 80-byte
head and 16-byte return. The renderer imports this slot as an object, not
a second function. Only the two executable spans count as `main_asm`.
The verifier pins this allocation, jump and exclusion; other overlaps fail.
The three [PsyQ signatures](SDK.md#psyq-45-signatures) now link with
their original library members. They add 24 initialized bytes to both
views. The function extents and export addresses stay unchanged.
The [nine SDK alignment gaps](SDK.md#us-main-sdk-alignment) total 80 bytes
and count as neither code nor data.

Effect on the percentages (user decision 2026-12-03): the `main_code`
denominator falls from 1,029,392 to 847,096 bytes and the overall code
denominator by the same 182,296 bytes; matched byte counts are unchanged, so
the main-code percentage rises from 31,456 / 1,029,392 = 3.06% to
31,456 / 847,096 = 3.71% at that historical checkpoint. These bytes were never
matchable as code. The [exclusion manifest](../config/main_code_exclusions.json) records the current ranges.

## Data, SDK and level-script categories

Besides code, the report tracks (see [DATA](DATA.md), [SDK](SDK.md) and
[LEVEL_SCRIPTS](LEVEL_SCRIPTS.md)):

| Category | Content |
| --- | --- |
| `main_data` | 93,664 bytes: 93,384 physical `.rdata`, `.data`, `.sdata` bytes less [136 unowned alignment bytes](DATA.md#us-initialized-section-alignment), plus 392 initialized bytes embedded in text (`main_text_data`) and 24 SDK signature bytes (`main_data_sdk`) |
| `level_overlay_data` | scoped data in the five unique retail FOG level modules |
| `sdk_library` | MAIN library region, 101,160 executable bytes after signatures and alignment, plus 12,664 MOVIE SDK bytes |
| `level_script` | the 19 FOG `<LEVEL>.SS` script bytecode files, 145,916 bytes |

Data credit comes only from `config/data_objects.json` objects rebuilt by
`tools/match_data.py`; code totals and the `matched_code_percent` badge are
unchanged by the data units.

## Unowned alignment pad (user rule, 2026-12-06)

The assembler pads every compiled `.text` section with zero bytes to a 16-byte multiple
(`-no-pad-sections` is used only for hand-written `.s` sources). SF3's retail routines are
packed at 4-byte alignment, so when a source's functions do not end on a 16-byte boundary
the linked `.text` runs `(-size) % 16` bytes into the start of the next retail routine.
Such a routine is accepted when:

1. its own bytes are exact against retail at its address;
2. the overrun is zero alignment fill only (`tools/match_shared.py` rejects any non-zero byte);
3. credit covers only the routine's own `size`; the pad bytes stay owned by whatever follows;
4. the last row of the source carries `"unowned_alignment_pad": {"bytes": N}`, where `N` is the
   exact overrun (`grep -r unowned_alignment_pad config` lists the set);
5. when the neighbours match later and a whole-allocation-exact grouping exists, the grouping
   replaces the standalone source and the flag is dropped.

`tools/match_shared.py` (used by every C rebuild tool) checks that a declared pad equals the
linked overrun. `tools/verify_alignment_pad.py`, also run by `tools/verify_overlay_scope.py`,
checks every credited US placement (MAIN `config/shared_functions.json` and the overlay
`credited_exact_c` rows) against the retail images: a pad that lands on non-zero retail bytes
must be declared, and a declared pad must really leave the retail lease. A pad that lands on
retail zero fill is inside the retail allocation and needs no flag (6 sources). When the rule
was introduced, 1,540 credited sources (1,253 MAIN, 287 overlay) carried such a pad; all are
flagged. The rule does not relax unique identity, the library-code rule, the no-forcing rule,
closures, or the 8-byte stub rule.

### US contextual stubs

The owner-approved exception to `fd1f9e08` is limited to the
[nine listed US MAIN entries](COPILOT_HANDOFF.md#us-contextual-stubs-and-opaque-link-after-77bb062b).
Each eight-byte C symbol must match in full. Private generation additionally
requires exactly one occurrence of its 40-byte window in the authenticated
EXE and verifies each incoming table word or JAL in MAIN or INIT. Hosted
verification reconstructs the same pinned window from neighboring linked
function symbols and checks the incoming words in rebuilt tables and callers.
Only the body counts. This does not establish standalone uniqueness or
authorize other recurring stubs, regional copies or grouped context credit.

### Forced matches (owner decision, 2026-12-13)

The no-forcing rule above is unchanged for ordinary credit. As a last resort, the owner allows a routine to be credited
when it reproduces retail only with a compiler-steering construct: an extra register binding, an empty `__asm__`
barrier or keep-live, a shaping or dummy local, `volatile`, a duplicate extern or alias, hand-computed offset arithmetic,
or a dummy call argument. Such a row carries `"forced_match": [...]`, with one description per construct, and its source
carries a `FORCED:` comment. Inline asm that emits real instructions, `.word` blobs, and anything that breaks
whole-allocation exactness, library containment or the padding rule stay rejected. `tools/audit_forced.py` (also run by
`tests/test_audit_forced.py`) checks both markers and prints the forced MAIN and overlay totals. Forced bytes still count
in the report, and progress notes give them separately from clean C. Rows without the field are not relabelled.

### C with original inline asm (orchestrator ruling under the owner's rule, 2026-12-13)

Inline asm is allowed only where the original used it. C cannot move `$sp`, so the switch to the scratchpad stack
(`lui $at,0x1F80; sw $sp,n($at); lui $sp,0x1F80; ori $sp,$sp,n ... lw $sp,n($sp)`) must have been asm in the original
too. A row whose asm is exactly those switch instructions carries `"original_inline_asm": "scratchpad_stack_switch"`
and `"original_inline_asm_ranges"` (half-open retail ranges in the row's address space); the rest of the routine is
plain C and the row is totalled as its own category, separate from clean C, forced C and hand-written asm. Putting the
argument moves, the `jal` and the restore inside the asm as well (`"original_inline_asm": "scratch_call"`) is not
evidenced as original: such a row is forced C, must name the construct `scratch_call_asm` in `forced_match`, and is
totalled as forced. `tools/audit_forced.py` checks the fields and, when the extracted retail image is present locally,
decodes every word in the ranges against the declared form. A lone `break` (`"original_inline_asm": "debug_break"`, one
word per range) is treated like the stack switch on the same ground: gcc 2.7.2 C cannot emit it, and the SF2 prototype
build calls `EGSDebugAssert` where SF3 retail has `break 255` in AllocateFromTerrainCache.
Owner ruling 2026-12-13: instruction-emitting asm of this debug-assert/break kind counts as C with original inline
asm and is credited; `debug_break` is final (no longer provisional). AllocateFromTerrainCache carries it for
retail 0x800A4900 (`break 0,255`, word 0x00003FCD); its two other `break` words (0x800A4838, 0x800A4850) are the
`--expand-div` divide traps emitted by the compiler path, not asm.

### Inherited BNR code

`bnr_inherited_code` is a subset of `bnr_module_code`, not additional
coverage. Only [SENATE2 OBJ_SCEN](formats/BNR.md#sf3-senate2-inherited-sf2-code)
qualifies: five SF2 source matches, 3,032 bytes on disc, SF3 runtime unconfirmed.
The separate 1,584 initialized data bytes remain counted once as data.

### BNR module-base references (indexed form)

The BNR loader keeps the module base in `$s7`. `tools/match_bnr_modules.py` passes declared module data to the
opt-in `maspsx_adapter.py` flags. A row's `"module_indexed_references": {"NAME": offset}` selects
`--module-indexed-references`, which assembles `op r,NAME(idx)` as the native `addu $at,$s7,idx; op r,off($at); nop`
(port of SF2's indexed module-base form). Each offset must be the base of one of the module's `indexed_s7` groups,
whose sites are checked against the retail module. Width rule for `"module_word_references"`: `"size"` is the object
extent in bytes, a multiple of 4. Size 4 allows only `load`/`store` sites; larger objects allow only `address` sites
(`la`, the base of an array or struct, such as OBJ_FNPC's 3,072-byte slot array at `+0x1B80`). The code bytes do not
prove the extent. It must stay inside the module data below `0x8000` and must not overlap any other module datum the
row declares or any `indexed_s7` group (entries with the same name excepted). Without the field, output is unchanged.

Further BNR MAIN reference evidence (all checked against the module bytes, no data credit):
`"main_bss_indexed_accesses": {"SYM": [[kind, upper, add, access, N], ...]}` proves `lui b,%hi(SYM+N); addu b,b,idx;
op r,%lo(SYM+N)(b)`, a field at byte `N` of an indexed BSS array (OBJ_FNPC reads five `gWeaponInfo` fields this way);
a `"main_bss_word_addresses"` site may carry a third element `N` for an element address `SYM+N` (`&npcList[5]`);
`0 <= N < 0x8000`, and the access width, alignment and BSS bounds are checked as for direct accesses. An `"init_call"`
may list `"additional_sites"`: further calls of the same INIT routine inside the guarded message-2 body (between the
guard and its branch target). `tools/audit_forced.py` also totals `forced_match` rows of `config/bnr_module_scope.json`.

Initialized MAIN record fields: `"main_initialized_field_accesses": {"SYM": {"size": S, "accesses": [[kind, upper,
access, N], ...]}}` proves `lui r,%hi(SYM+N); op x,%lo(SYM+N)(r)` for a field at byte `N` of an initialized MAIN record
of `S` bytes (OBJ_INTR reads and updates the count, cursor and word fields of `gPlayerActionRecordA`/`B`, two 12-byte
sdata records at `0x80121D5C`/`0x80121D68`). `kind` is one of the direct access kinds (`load_halfword`,
`load_uhalfword`, `store_halfword`, `load_word`, `store_word`, ...); `0 <= N < S`, and width, alignment and the record
bounds are checked against the module bytes as for direct accesses. The record must lie inside one initialized MAIN
section (not `rdata` when any access is a store). As with `"module_word_references"`, the code bytes do not prove the
extent; the packed-image check (`--image`) requires `[SYM, SYM+S)` to be covered exactly by contiguous `data`/`sdata`
owners of `config/data_objects.json` whose retail bytes match. `main_initialized_accesses` stays for whole one- or
two-byte owners. No data credit; without the field, output is unchanged.

Indirect calls through a loaded MAIN word: a "main_word_loads" entry may carry "indirect_calls": [[load, call], ...]
(OBJ_INTR calls the level hook `gObjectInteractionCallback` this way). Each `load` must be the `lw r,%lo(SYM)(r)` site of
one of the entry's own site pairs, `call` must be `jalr r` within 64 bytes after it, no instruction in between may write `r`,
jump or call, and no branch from outside the sequence may enter it. Any other `jalr`/`jr` in a BNR body stays rejected.
