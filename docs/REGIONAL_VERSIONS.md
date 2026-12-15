# Regional retail builds

> **CI status (2026-12-13, owner decision):** the regional jobs in `.github/workflows/bytematch.yml` run only on
> manual `workflow_dispatch`. Push and pull-request runs skip them so work can focus on the US version. To re-enable, remove the `if:` line on the `regional` job.

The PAL RETAIL reports include MAIN code and data, overlay code and
data, and all 19 scripts in each language. Each release has its own category
totals. See [Current status](#current-status) for the measured byte counts.

The USA retail `SCUS_946.40_MAIN` stays the primary ByteMatch version (see
[BYTEMATCH.md](BYTEMATCH.md)). Each other retail build with distinct code is a
separate version under the same
[ByteMatch project](https://bytematch.dev/zm2283145/Syphon-Filter-3-Decomp-Project),
following the SF1 tracker's per-region layout. Releases that are byte-identical
to a tracked build are recorded as aliases, not as extra versions.

| Version | Release | Main executable | Raw span before exclusions |
| --- | --- | --- | ---: |
| `SCUS_946.40_MAIN` | USA retail (primary, unchanged) | `SCUS_946.40` | 1,029,392 |
| `SCES_036.97_MAIN` | PAL English `SCES-03697` | `SCES_036.97` | 1,029,680 |
| `SCES_036.98_MAIN` | PAL French `SCES-03698` | `SCES_036.98` | 1,029,116 |
| `SCES_036.99_MAIN` | PAL German `SCES-03699` | `SCES_036.99` | 1,028,704 |
| `SCES_037.00_MAIN` | PAL Italian `SCES-03700` | `SCES_037.00` | 1,029,116 |
| `SCES_037.01_MAIN` | PAL Spanish *Sentencia Final* `SCES-03701` | `SCES_037.01` | 1,029,116 |

A version has a ByteMatch artifact once its ledger and report are committed under
`regional/functions/` and `regional/progress/` and it is listed in the CI matrix.

Hashes, load addresses, startup GP values and code-range hashes are pinned in
`regional/versions.json`. Each code scope runs from `0x80010000` through the
core `.text` routine `FlushCache`. Its 16 US bytes occur exactly once in
every regional executable. This is the same convention as the US main-code
scope. The table gives the raw spans. The code denominator excludes the
embedded archive, runtime storage, embedded data and SDK signatures after
checking their bounds and fingerprints for each build.

MAIN data covers initialized, read-only, small and embedded objects plus
three PsyQ signatures. The 144 bytes after the camera table remain target-only
in the PAL reports; the US acceptance of them as
[opaque storage](DATA.md#opaque-us-read-only-span) does not carry over. The 39 overlay objects are attributed to their own files
and to the overlay data category. Level scripts are read from entry 14 of each
level's FOG container. Generation verifies the image hash, record count, script
extent and sector fill. CI assembles each script against its own fingerprint.
Six English scripts use the US source unchanged. The rest use regional sources.

Overlay code is tracked too, in categories `overlay_code`, `level_overlay_code` and one
`overlay_<name>` category per file, using file offsets as in the US report. Each US overlay code range
(six standalone `BIN/*.OVL` files and the five unique FOG level overlays) is mapped into the
regional file by `regional/tools/overlay_scopes.py`. The first and last US code words must fall
inside relocation-masked aligned runs. The mapped ranges and their hashes are in
`regional/overlay_scopes.json`. `regional/tools/match_regional_overlays.py` rebuilds the published
US overlay C from the standard manifests, INIT, retail rounds 2-22, the shared INIT placement,
MOVIE SDK source rows, and `config/level_overlay_functions.json`.
Local J/JAL sites must agree on the overlay link base. A call to another function in the
same object uses both the instruction addend and the ELF symbol value. In INIT, omitting
the latter incorrectly shifted the `LevelLoadCallback` call to `iProgressSetValue` by `0x278`.
External symbols come from relocation sites. Results are in
`regional/overlays/<VERSION>.json`. The FOG level overlays are read from each build's FOG
entry 10 into the ignored `analysis/<build>/extracted/LEVEL/`. The BNR matcher
separately rebuilds the exact `OBJ_*.BNR` routines used by the PAL reports.
The US BNR manifest is `config/bnr_module_scope.json`.

The per-language settings in `regional/overlay_sources.json` select the C
under `regional/src/menu/` and `regional/src/retail/`. Each selection is
compiled and linked against its own release. All five builds verify 672
routines (223,424 bytes) plus 56 MOVIE SDK routines (7,216 bytes).
The 9,748 bytes of FOG level code are included in the first figure.

The MENU audio path saves and restores three volume settings. Both
`iMenuJoystickHandle` (2,980 bytes) and `MenuExecute` (416 bytes) reference
the same third setting within each release. The latter routine fills the
space up to the first MENU data object, so the US end gap does not apply.
The MENU and MENU2 copies of `iDrawInstructions` use the original US
register hint. The switch table comparison uses the size established by
the US table hash and verifies the relocated PAL entries independently.

MENU and MENU2 have the same initial field shift of 0x28C. Text sprite
counts determine subsequent layout differences. These shifts are relative
to the US layout. Each HUD glyph occupies 16 bytes.

| Build | Label sprites | Entry sprites | Instruction sprites | Late field shift | HUD glyphs |
| --- | ---: | ---: | ---: | ---: | ---: |
| English | 46 | 410 | 25 | 0x28C | 19 |
| French | 49 | 410 | 29 | 0x2FC | 17 |
| German | 41 | 440 | 29 | 0x45C | 20 |
| Italian | 46 | 410 | 32 | 0x2FC | 32 |
| Spanish | 53 | 420 | 34 | 0x42C | 32 |

The briefing entry helpers at MENU +0x63C0 and MENU2 +0x6010 use
`PAL_ENTRY_SHIFT` for the menu flag at US offset 0x3E80.
The German MENU2 main window starts at x = 61 and spans 114 pixels.
Both allocation and selection use these dimensions. The other builds
use x = 65 and a width of 90. The INIT and title routines use the HUD
glyph count to locate the fields following the text sprites.

The two separately compiled callbacks in each overlay have independent
matches. `iSetupWeapon` references `iWeaponLoader` at MENU +0x5264 and
MENU2 +0x4EC8. `iMenuAllocate` references `iMenuTextFinallyHere` at
MENU +0x7CD0 and MENU2 +0x77F8.

Five verified alignment gaps account for 36 bytes outside the code total.
`regional/tools/pal_alignment.py` checks both adjacent owners in INIT,
MOVIE and TITLE against the US boundaries. During generation it also
checks the return, delay slot, alignment, zero fill and absence of direct
branches, jumps or pointers into each gap within that overlay. Matching
never awards function bytes for this padding.

## Identical releases (aliases)

| Release | Alias of | Evidence |
| --- | --- | --- |
| Greatest Hits (NTSC-U) `SCUS-94640` | `SCUS_946.40_MAIN` | Whole disc image SHA256 identical to USA retail |
| Platinum (PAL-E) `SCES-03697` | `SCES_036.97_MAIN` | Whole disc image identical to PAL-E retail |
| PAL-E Promo `SCES-03697` | `SCES_036.97_MAIN` | Whole disc image identical to PAL-E retail |
| Review Prototype Disc (October 2001, PAL-E) | `SCES_036.97_MAIN` | Main executable, all six `BIN/*.OVL` files and all 39 FOG containers are identical; only `DUMMY.DAT` differs |

Older research data labelled `october` (for example `sf3_october_address` in
`config/shared_functions.json`) therefore describes PAL-E retail code. The
August 2001 prototype and the two playable demos stay research inputs only
(see [DEMOS.md](DEMOS.md)).

`regional/disc_inventory.json` records, per release, the SHA256 of the disc
image, main executable, `SYSTEM.CNF`, the six `BIN/*.OVL` files, the FOG entry-10
level overlays (`GENERIC`, `AFRICA1`, `AFRICA2`, `JUNGLE3`, `ARENA1`) and
the `OBJ_*.BNR` modules packed in the `DLF.RFF` archives under `FOG/` and `FOG2/`.
`GENERIC.OVL` is identical in every retail build. All six standalone OVLs and
the other four FOG level overlays differ from US in each PAL build.

## Regional BNR differences

[`regional/bnr_inventory.json`](../regional/bnr_inventory.json) records BNR payload
hashes, packed placement counts, and separate hashes for the code scope and
the trailing bytes. It deduplicates whole payloads across the six retail builds:
1,380 packed placements resolve to 101 distinct payloads across 26 module names.
`OBJ_SCEN.BNR` is identical in all six builds. Each of the other 25 modules has
four variants: US, PAL English, PAL German, and one shared by PAL French,
Italian, and Spanish. The PAL changes fall within the
code scope; the suffix (including any data or padding) is unchanged from US.

The inventory uses the US convention of offset zero through the last `JR RA`
and its delay slot. A PAL scope is recorded only when the return and delay slot
end at the established US boundary; otherwise it is `unknown`. These are raw
byte differences, which may include address relocations, not a count of changed
instructions or proof of different behavior. The PAL RETAIL reports
include 73,008 BNR code bytes per build under `bnr_code` and in
`overlay_code`. The suffix and unknown scopes are excluded from the denominator;
unknown scopes are listed in each regional `build.json` (none in these builds).
Each PAL build has 128 exact routines covering 73,008 bytes in 26 modules.
`regional/bnr_functions.json` binds every function to its specific payload hash.
The 73 earlier routines retain their original evidence. For the remaining
routines, the regional plan maps US references to exact MAIN and INIT entries,
the initialized object layout and the native startup BSS range. For the two
localized interface targets, all independently matched callers must agree.
The module build checks calls, field accesses and branches at both link bases.
The five inherited SCEN functions are verified against the identical packed
file and their original SF2 bindings. This establishes their on-disc contents
without assuming that SF3 executes them.
[`regional/bnr_matches.json`](../regional/bnr_matches.json) binds the eight
address-independent routines to specific payloads. For 65 more routines it
records a linked body hash per payload. Direct calls use the named regional
MAIN function with the same US entry address, except for the independently
verified providers below. A module-local call
requires a separately matched callee in that payload. The native relative
entry chains, incoming hashes and call sites are checked against packed data.
The C must produce the same exact body at both link bases in the version's
own build directory. The beam flare, glass model and linked light sources
match without fixed registers or empty assembly constraints. The linked light
and parachute anchor checks also match with default compiler flags.

The four vehicle parts callbacks use the original S7 registration checks,
regional setup hashes and verified `ObjectHierarchialPartsProcessing` consumer
instead of relative entry chains. The door, target and parachute routines
use `SysPostMessage`, `ObjectExplosion` and `ObjectInitData` to establish four relocated MAIN
words, checking all other named references for agreement and the native first
word against its US fingerprint. `EGSMathFIX_VectorScaleToLength` independently
binds `EGSMathFIXMul` and `EGSMathFIXDiv`; both complete helper bodies match
their US fingerprints at the same addresses. These proofs add no MAIN credit.

For `DamageGOBJ` and `ObjectSetLightState`, verify both adjacent matched
functions, an exact regional caller's JAL at the declared site, and the
entire intervening body against its payload-specific fingerprint. Only the
BNR callers `SF3ObjGlssImpact` and `SF3ObjLirSwitch` are credited.

The executable entry's word-clear loop establishes the `startup_bss` bounds
in `regional/versions.json`. Snow and falling-target code must access the
named globals inside those bounds, using the same bindings as independently
matched MAIN functions. `ParticleUpdate` and `PlayerLandCASAnimCB` identify
the snow group and active flag by their original US addresses. The regional
`rand` call also requires the complete 16-byte US SDK function fingerprint.
BSS storage receives no credit. SDK code is checked separately.

`SF3ObjVehHideCallback` and `SF3ObjVehStopLoop` use the native timer route:
verify the registrar's complete fingerprint, incoming relative branches,
MAIN calls, S7-relative callback setup and timer arguments in the same payload.
The registrars are matched separately from these callbacks. `SysStopSound` independently binds the
indexed `mSndBankList` load in the latter callback.

`SF3ObjSnkfFailMission` uses the three-tick, null-data timer path. Both
its signed byte load and the registrar's load must agree with
the store at `SNEAKFAILObjInit + 100` in the matching INIT. The callback
also rebuilds without reserving register 23 in the US build.

`SF3ObjGlssShatter` and `SF3ObjTgtShatter` share the native particle helper
bounded by `particleMakeMask` and `ParticleGlassPaneWall`, with a call at
`ParticleGlassPaneWall + 268`. `NPCDeactivate + 500` selects the first of two
adjacent collision wrappers between `CobjRemoveCollisionBoxGobj` and `CobjInit`.
Both wrappers must relink exactly against the owned `iCobjRemove` and sector
bindings: the bullet list uses `+0x2C`, the window list `+0x30`. These MAIN
references do not earn credit.

BEAM, LIR, PART and SND enter through the regional `SysPostMessage` table.
Check all 256 slots and the original class descriptor, relocation trampoline,
S7 entry, and GP-relative filename argument. The regional `SysInit` and
relocation dispatcher are fingerprinted between matched neighbours and
receive no credit. The same load, object-create and synchronous message
checks apply as in the US build. Each guarded INIT call must select an exact
in-scope owner with the original name and US offset, including LIR's alternate.

LDET and PARA also require two separately verified functions per payload to
agree on each `peer_bss` address. The LDET class entry writes the word,
halfword and byte read by its trigger. Two distinct PARA entry chains reach
the clear routine and the list operations. Both must use the same two
distinct words. These are storage references only: PARA's US `0x80122394`
is not the MAIN counter list at `0x8012226C`, despite a shared source label.
In VEH the contact handler's byte store and `SF3ObjVehPostNearby`'s load
must agree, with `ObjectInitData` separately binding the moving-object flag.

ELEV and TGT independently call the same native `PathHandleEx`, bounded by
`PathObjectIsAtClosestPoint` and `PlayerCASInit`. Require its entire regional
fingerprint and all 14 direct calls to nine independently bound targets.
The `pathContext` address is the `gObjPathScaleVector` object in the three
contiguous 16-byte objects immediately before `gExploDir`. All three must
match their full US hashes. Only the four unforced overlay callers and
local helpers earn credit, not the native provider or data.

The first of those three objects is `mChuteStateFrames`, declared as a
mutable array in the data source. The ordinary indexed read in
`SF3ObjParaUpdateMode` matches without register or scheduling constraints.
Both reset routines call this helper. The opening routine also calls it
and uses the `gParachuteSystemGobjID` binding from `NPCDeactivate`.

`SF3ObjVehDisableFire` and `SF3ObjVehStopFireSound` use the incoming object
directly. Both match without register hints. Native layout checks also cover
the six module-relative US rows in GEN, PARA, SNOW and VEH, and the indexed
FNPC/INTR accesses. Separate function matches establish coverage of the enclosing dispatchers
and local callees. Module data is accounted for independently.

`SF3ObjVehHideParticleFire` now uses the mutable object type declared by
its callers. With a read-only object GCC's second scheduling pass moved
the ID load ahead of the prologue. Ordinary mutable model reads also
match `SF3ObjVehSpawnLinkedFire`; `iPlayerRequestAction90` independently
binds its level index. These two helpers and their callers
`SF3ObjVehStopLinkedFire` and `SF3ObjVehUpdateHealthTier` add 712 bytes
per PAL build without changing US credit.
The same mutable input convention also matches `SF3ObjGlssDestroyLinked`
and `SF3ObjLitUpdateFlare` without register constraints. Their calls to
`DamageGOBJDestroy` and `MultiPlayerLensFlare` add another 244 matched
overlay bytes per PAL build. The enclosing dispatchers have separate matches.

The physical replay also checks every declared MAIN call in the
PARA physics routine. Independent matched MAIN callers identify `ratan2`,
`memset`, `RotMatrixYXZ`, `ApplyMatrixLV`, `SquareRoot12`, `OuterProduct12`
and `GTEMath_VectorNormal`. Three SDK bodies match US unchanged. The four
relocated bodies have regional fingerprints checked against the US owners
with local jump offsets preserved and only lookup addresses relocated.
Replay verifies the complete referenced `ratan_tbl`, `rcossin_tbl`, `SQRT`
and `_nrm_dat` objects, not just their leading words. The table used by
vector normalization is selected by its actual reference, not by searching
for a unique copy. These proofs confer no MAIN, data or caller credit.

Replay locally against the pinned raw disc images (`retail/` and the five
`pal-*/` build directories):

```powershell
python regional\tools\bnr_inventory.py D:\Claude\SF3\local
```

## What differs from US (main executable)

These counts come from a relocation-masked comparison against the 2,087
provisional US spans. The mask covers J/JAL targets, LUI hi16 of
`0x80xx` addresses, the lo16 of instructions that use those registers, and
gp-relative immediates. This comparison is research only and earns no credit.

* **PAL-E**: about 2,060 spans are byte-identical or differ only by relocation.
  Changes total about 400 bytes. They include a PAL display-height store added to
  `EGSDisplayAddMovie` (240) and `EGSDisplayDeleteMovie` (254). They also include
  single-constant timing/height edits, the boot path string, and a new 104-byte
  wait loop at `0x8002300C` that polls `GetRCnt(RCntCNT1)` for 250·N
  horizontal blanks. The C reconstruction calls this loop `palWaitForScanlines`. It pulls
  the SDK `GetRCnt` into the link, so the root-counter module moves.
* **PAL-F/G/I/S**: the PAL-E changes, plus localisation changes in the HUD and
  interface text layout (`0x80059000`-`0x80064FFF`) and in the text system
  (`0x800A8000`-`0x800B6FFF`). The text-system changes include `TextSetWindowMini` and
  `iTextGetWindowOffsets`. In total, about 70 spans and 3.0-3.5 KB changed.
  French, Italian and Spanish share one code layout; German differs slightly.

## Verification and credit

`regional/tools/match_regional.py` takes every published US MAIN match in
`config/shared_functions.json`, compiles the same tracked C with the same
compiler, flags and assembler settings, and locates it in each regional
executable. A location must be a unique relocation-masked occurrence, or the
occurrence chosen by the anchored function alignment. When no local hints
are supplied, the matcher can use placements from the previous ledger for
ambiguous bodies. Both the executable hash and the previous body hash
must agree with the input. Each selected candidate still goes through the
relocation, link, boundary and exact comparison checks. The tool decodes the
regional value of every external symbol from the regional relocation sites;
all sites must agree. It then relinks the object at the regional address. A
routine earns credit only if the linked bytes equal the regional executable
and the routine boundaries agree with the US neighbours, or the routine
structurally ends at `JR RA` after a preceding `JR RA`. Results per version
are in `regional/functions/<VERSION>.json` (`functions` = verified,
`not_verified` = reason). Matches shared by several versions are counted in
each version. Do not add them up as unique reconstruction work.

Region-specific C (routines whose regional code differs from US) lives under
`regional/src/` and is listed in `regional/sources.json`. It follows the same
rule. Nothing under `regional/` is part of the US report's source digest, so
regional updates do not invalidate the US ByteMatch provenance.

For assembly the matcher replaces paired absolute RAM operands with
linker symbols and preserves byte offsets. The reference object must still
link to the original US bytes. The sound switch tables end at the length
established by the US fingerprint. GNU assembler fill may extend beyond
that length and must be zero.

The MAIN and MOVIE library checks use the original PsyQ archives locally.
Generation requires the authenticated discs, extracted executables and
overlays, plus the US build's PsyQ 4.4 libraries and the pinned 4.5 LIBCD,
LIBC, LIBAPI and LIBGTE archives. Set `SF_PSYQ_LIB` and `SF_PSYQ45_LIB` to
the local library directories when using nondefault paths. No libraries
or retail inputs are stored in the report. The MOVIE LIBPRESS span is split
around the independently compiled 24-byte getter at file offset 0x1824.

## Regenerate locally

```powershell
python regional\tools\match_regional.py --discover --analysis-root D:\Claude\SF3\analysis
python regional\tools\match_regional.py --verify
python regional\tools\match_regional_overlays.py --verify
python regional\tools\report_regional.py --build-bnr
python regional\tools\report_regional.py --generate --analysis-root D:\Claude\SF3\analysis --disc-root D:\Claude\SF3\local
python regional\tools\report_regional.py --verify
```

Keep the regional sources, ledgers, manifests and report files together.
The regional job rebuilds C, assembly and scripts without discs and checks
the recorded fingerprints for private archive objects. It
checks the report totals and provenance, then stages MAIN, MODULES and RETAIL
artifacts for each release. The job is `continue-on-error` so it
never blocks the US report.

## PAL executable differences

The English build needs PAL-specific display and timing code even where it
shares US assets. The display path uses 255 lines, selects the PAL video
mode and adjusts the display rectangle. The frame loop records `VSync(1)`.
The display sorter uses the separate scanline wait routine, whose native call
targets the 56-byte `GetRCnt` export in the regional LIBAPI counter module.
Both the call and the linked library object were verified in every build.

The 192-byte `ParticleUpdateGlass` layout includes an 80-byte entry, a 96-byte
runtime slot and a 16-byte return. The regional linker verifies the entire
layout. Only the entry and return count as code.

### Localized MAIN routines

The final French, German and Italian passes added 65 routines each. Spanish
added 64. These routines live in `regional/src/pal_lang/`. The source
manifest selects one set of compiler definitions per file and build.
The ledger records the values used to compile each localized layout.
Each switch table must match the retail data through its verified extent.

* 57 routines read a HUD field or menu field whose offset depends on the
  language. The HUD displacement is 16 bytes per glyph relative to the 19
  glyphs initialized by English INIT. The first two bar labels occupy 6 and
  5 glyphs in French, 10 and 4 in German, and 9 and 10 in Italian and Spanish.
  The third label starts immediately after them. The MAIN menu animation
  also uses the late field shift from the MENU overlay.
* The six text routines use eight-pixel line spacing. The character switch
  includes 0xA1, 0xBF, 0xC0 through 0xDD and 0xDF through 0xFC. Both ranges
  use the same three-byte glyph table, with 0xC0 starting at its second
  cell. The sprite routine still uses the narrow-mode argument for spacing.
* The radio dispatcher reads the timestamp at GP + 0x704 in all four
  localized builds. The French and Italian movie callbacks pass 100 as the
  first sound argument. The other three builds pass 80.
* German `NPCDoAction` is 384 bytes. It omits the shadow colour transition
  present in the 728-byte version. In the German binary `ShadowRequestDraw`
  immediately follows `ShadowCalculateProjectionMatrixTranslation`.
  There is no 72-byte `sf_shadow_set_color` helper between them. Together
  the two differences explain the 416-byte reduction in German MAIN code.

## Native joint links

Run these commands from the repository root in Linux or WSL after bootstrapping
the matching tools. Set `SF_PSYQ_LIB`
and `SF_PSYQ45_LIB` to the private PsyQ 4.4 and 4.5 library directories.
`DIR` contains `pal-e/extracted`, `pal-f/extracted`, `pal-g/extracted`,
`pal-i/extracted` and `pal-s/extracted`. Pass `--version SCES_036.97_MAIN`
to limit the run to one version. `DISCS` points to the existing directory of
per-build disc folders. The linker reads them in place. Regional CI remains manual.

```sh
python3 regional/tools/report_regional.py --build-bnr
python3 regional/tools/pal_link.py --analysis-root DIR --disc-root DISCS
```

For MAIN and unpacked overlays only, skip the first command and omit `--disc-root`.
Packed links require authenticated disc hashes and module placements. Both
proof bases (`0x80150000` and `0x80170000`) must yield the same linked units.
Each module counts once, regardless of repeated placements.

The linker checks each file's hash, derives startup storage from that executable
and resolves MAIN and INIT callbacks together before linking their separate
images. Every reverse import must survive the final INIT link. An isolated symbol address
constrains an import; it cannot supply a missing definition. The PAL counter
section sits at `CD_read_dma_mode + 0x8C`, shifting the later video and CDREAD
fields by 32 bytes but leaving direct DMA mode references unchanged. GPU and CD
code comes from original SDK members with relocations applied at PAL addresses.
The SNMAIN constructor flag follows the same insertion. `__main` links against
the empty constructor section. `__SN_ENTRY_POINT` links against the regional
clear range, GP, heap setup and `main`. `MainLoop` uses the final exports
of both menu banks, both title banks, MOVIE and INIT.
MOVIE links the retained decoder around its independently compiled 24-byte
getter. Only the six pinned SDK pieces and the getter count in that range.
The five PADIF callbacks supply the controller table used by `ReadInitPadFlag`
and MOVIE's `InitCARD`. MOVIE now links all 38 memory-card event spans and
the complete 824-byte read-only declaration, including three callback tables.
Both title banks use only the card services exported by the final MOVIE link.
MAIN playback calls require the selected MOVIE bank's final text exports.
The PAL file callbacks use GP-relative words whose source labels still follow
US ordering. The linker checks each reference against its compiled owner.
`MoviePlayNextFrame` links through `SysStopMovie` and the resident message path.
Both title banks must export their own save and animation entries and share
the packet slot read by MAIN. Localized animation tails retain only the
original compiler members after the replaced code. Each relocation uses
the constraints of its own caller, not those of an omitted sibling.
US address labels can name a PAL owner only at its exact exported start.
SDK jump tables retain the source label names, but their targets move with
the linked PAL routine. Localized text uses the accent and atlas tables
instead of the English button table.
The startup clear loop sets the cache boundary. TITLE2 starts 0xA000 bytes
later, and its file extent determines the INIT base.
The private link checks the embedded animation archive against each release's
hash and identifies the XA directories by tag and filename. German has 38
offsets in `SCENES1` rather than 37. The HUD, effects and XLOAD boundaries
come from the regional archive headers. None of these retail inputs earns
code or initialized data credit.
Standalone runtime storage follows each bank's load address and code length.
MENU grows by 72 bytes and TITLE2 shrinks by 32 relative to US. Each allocation
must be zero-filled and outside initialized data; none earns data credit.
TITLE also uses the tail of TITLE2's allocation below INIT. The two menu
and two title banks split their read-only declarations around 19 compiler
tables. Each case must agree with its bank's relocation even when the
source label still names a US offset. MENU2's joystick handler comes from
the first member of a larger compiler object. Reassembly must preserve
that member's bytes, both switches and their relocations. The two menus
also retain `iMenuStart` after a replaced member. MENU's `MenuExecute`
moves by 60 bytes within the file, not the 72 bytes used for its data.
Its third volume setting and stereo flag occupy separate halfwords.
The `ParticleUpdateGlass` assembly links as one 192-byte allocation. Only its
80-byte head and 16-byte return count. The 96-byte runtime slot between them
is neither code nor initialized data.
LEVEL banks share TITLE's regional load address. All 39 INIT callback slots
must match both the retail pointers and the compiler's relocations to the
named bank entries. This replaces the nominal GENERIC and AFRICA1 addresses
without changing their file offsets. Equal addresses cannot substitute for
an export from another bank. All five entries and the complete INIT table
must survive the final links. MAIN's `sysTable` calls INIT's `InitFunction_0A790`,
which calls `SysPostMessage` back in MAIN. The linker checks both directions
and the final AFRICA2 boulder and ARENA1 damage callbacks.
Each credited section must match the retail image and each unit's own hash.
Switch entries must point into the same compiler object's code. A shared
table earns data credit only when all its fragments link. A pooled constant
must have linked backing and earns no duplicate credit. The XA filename
pool spans two adjacent declarations of 16 and 12 bytes. `iEdgeValidate`
uses two adjacent 16-byte vectors. The CAS link checks all 38 animation
lists and their 167 callback slots against each release's compiled functions.
`iAnimateMenu` supplies two 100-byte switch tables. Neither the four-byte
gap between them nor the compiler's trailing padding counts. Localized
`TextInitialize` reads the last 16 bytes of `palAtlasParams` rather than
using the separate English camera declaration.
`local/build/regional/<VERSION>/joint.json` lists the linked units, addresses,
sizes and hashes. After building BNR, run `python regional/tools/native_reports.py
--version SCES_036.97_MAIN --analysis-root DIR --disc-root DISCS` for each
version to rebuild the private link and record `joint-proof.json`. The command
compares every eligible name, bank, address or relative offset, size, kind and
hash. Without the two private roots, CI checks the recorded digest against the
source, linker, report and reconstructed inventory. It does not relink private SDK
members. The original isolated reports remain the matching baseline.

MAIN and MODULES count the same eligible placements. RETAIL preserves the 19
interpreted scripts, inherited scenery and unmatched 144-byte camera range
without link credit. The US opaque exception does not apply to these bytes.

| Build | Linked code / scope (bytes) | Linked functions / scope | Linked initialized data / scope (bytes) |
| --- | ---: | ---: | ---: |
| English | 1,147,336 / 1,150,368 | 3,227 / 3,232 | 115,294 / 117,022 |
| French | 1,146,772 / 1,149,804 | 3,227 / 3,232 | 115,186 / 116,914 |
| German | 1,146,356 / 1,149,388 | 3,226 / 3,231 | 115,182 / 116,910 |
| Italian | 1,146,772 / 1,149,804 | 3,227 / 3,232 | 115,186 / 116,914 |
| Spanish | 1,146,772 / 1,149,804 | 3,227 / 3,232 | 115,186 / 116,914 |

The code scope retains the published denominator, including five inherited
`OBJ_SCEN.BNR` functions (3,032 bytes) that have no confirmed SF3 runtime.
The linked totals include 123 packed functions (69,976 bytes) and 448 bytes
of initialized module data per build. The data scope excludes
scripts and BSS but includes the 144 unrecovered camera bytes. Isolated
matches, unlinked dependencies and alignment do not earn joint credit.

All five builds link every eligible native unit: 4,661 in English, 4,649
in German and 4,650 each in French, Italian and Spanish. The only gaps in
the table are inherited SCEN (five functions and 1,584 initialized data
bytes) and the 144-byte camera interval. The 19 level scripts are separate.
This proves the named native units, not a rebuilt disc or a playable image.

## Current status

These counts measure exact byte matches. They do not measure a full executable link.
Each row includes 128 packed routines (all 73,008 bytes) and all 9,748
bytes of level overlay code. Script bytes are already included in data.

| Version | MAIN code | Overlay code | Combined code | Data | Script bytes |
| --- | ---: | ---: | ---: | ---: | ---: |
| `SCES_036.97_MAIN` | 846,720 / 846,720 | 303,648 / 303,648 | 100.00% | 262,794 / 262,938 | 145,916 |
| `SCES_036.98_MAIN` | 846,156 / 846,156 | 303,648 / 303,648 | 100.00% | 261,830 / 261,974 | 145,060 |
| `SCES_036.99_MAIN` | 845,740 / 845,740 | 303,648 / 303,648 | 100.00% | 262,130 / 262,274 | 145,364 |
| `SCES_037.00_MAIN` | 846,156 / 846,156 | 303,648 / 303,648 | 100.00% | 261,802 / 261,946 | 145,032 |
| `SCES_037.01_MAIN` | 846,156 / 846,156 | 303,648 / 303,648 | 100.00% | 261,770 / 261,914 | 145,000 |


The functions listed under `not_verified` include US originals for which a
regional variant may already have matched. Use the matched intervals to
measure outstanding bytes. A name in that list alone does not establish a gap.

The regional source manifest lists the PAL variants and their candidate
builds. The corresponding function ledger records which variants rebuilt
exactly in each language. The PAL-only wait routine has no US counterpart.

Mapping `ARENA1.OVL` entry 10 adds `0x30..0x10AC` (4,220 bytes) to each denominator.
The TITLE `iLoadTitleSprites` table binds six string pointers verified against their US
literal offsets and contents. Switch tables use the full extent identified by the US
linked table fingerprint, not the next unit's bytes at the GNU alignment boundary.
Neither table data nor compiler padding earns code credit.

MENU 0x478 appears in two US manifests: as `MenuFunction_00458` (`overlay_menu_pending`, credited)
and as `MenuResumeAudio_0478` (`overlay_ovlb`). The regional ledger counts it once and records the
second copy as `duplicate_us_range`.
