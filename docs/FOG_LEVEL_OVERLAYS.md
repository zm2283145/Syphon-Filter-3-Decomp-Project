# SF3 retail FOG level overlays

The investigation below records the original single-player `FOG/` scope. The retail
tracker also covers `ARENA1.OVL`, shared by all 20 multiplayer `FOG2/` arenas.
See the [generated retail report](../config/progress/SCUS_946.40_MAIN/report.json) for current code and data totals
across all five level modules.

The NTSC-U retail disc has 19 `FOG/*.FOG` level containers. Each begins with a
16-byte header (`0x80000001`, declared logical sector count, two zero words)
and 18 records of 28 bytes at offset `0x10`. A record contains a 20-byte name,
followed by little-endian start sector and sector count. Sector size is 2048
user bytes. The file trailer after the declared logical sectors is `0xCD` fill.

Record 10 in every container is a level overlay. Sixteen records point to
identical `GENERIC.OVL` sector payloads; the other three point to distinct
`AFRICA1.OVL`, `AFRICA2.OVL`, and `JUNGLE3.OVL` payloads. The pinned per-FOG
ISO LBAs, record sectors, sizes, full hashes, and module hashes are in
[`config/level_overlay_scope.json`](../config/level_overlay_scope.json).
Physical raw LBA is FOG ISO LBA plus record start sector. The full sector
payloads include `0xCD` padding; their `meaningful_end` field excludes it.

| Unique module | Retail FOG | Code interval | Code bytes | Post-code before `0xCD` |
| --- | --- | ---: | ---: | --- |
| `GENERIC.OVL` | 16 containers | `[0x28, 0x30)` | 8 | none |
| `AFRICA1.OVL` | `AFRICA1.FOG` | `[0x28, 0x64)` | 60 | 4 zero bytes |
| `AFRICA2.OVL` | `AFRICA2.FOG` | `[0x28, 0x7E8)` | 1,984 | 128 mixed/zero bytes |
| `JUNGLE3.OVL` | `JUNGLE3.FOG` | `[0x40, 0xDD4)` | 3,476 | 108 mixed/zero bytes |

These four unique intervals total **5,528 retail code bytes**. The interval
starts are the first identified MIPS instructions; each interval ends after
its final `jr ra` and delay-slot `nop`. `JUNGLE3.OVL` has 24 bytes between its
40-byte header and first identified instruction. This is a conservative
disassembly-based scope. A section map or stronger native usage and ownership
evidence is still needed to settle whether the short pre-code and post-code ranges are data,
alignment, or initialized BSS. They have hashes in the manifest but are **not
credited as data**. The nine whole functions below match C; the remaining
4,548 code bytes and all uncertain non-code ranges remain uncredited.

## First matched C and actual runtime binding

| Authored function | Unique module | Whole file interval | Derived runtime entry | Exact bytes |
| --- | --- | --- | --- | ---: |
| `SF3FOG_GenericNoOp` | `GENERIC.OVL` | `[0x28, 0x30)` | `0x80150978` | 8 |
| `SF3FOG_Africa1GatedCall` | `AFRICA1.OVL` | `[0x28, 0x64)` | `0x80150978` | 60 |
| `SF3FOG_Africa2ClearState` | `AFRICA2.OVL` | `[0x28, 0x48)` | `0x80150978` | 32 |
| `SF3FOG_Africa2Smoke` | `AFRICA2.OVL` | `[0x774, 0x7E8)` | `0x801510C4` | 116 |
| `SF3FOG_Jungle3SetFlagIfZero` | `JUNGLE3.OVL` | `[0x3B8, 0x3E0)` | `0x80150D08` | 40 |
| `SF3FOG_Jungle3Destroyed` | `JUNGLE3.OVL` | `[0xB04, 0xC1C)` | `0x80151454` | 280 |
| `SF3FOG_Jungle3GatedVectorCall` | `JUNGLE3.OVL` | `[0xC1C, 0xCB0)` | `0x8015156C` | 148 |
| `SF3FOG_Jungle3ObjectEvent` | `JUNGLE3.OVL` | `[0xCB0, 0xD9C)` | `0x80151600` | 236 |
| `SF3FOG_Jungle3Install` | `JUNGLE3.OVL` | `[0xD9C, 0xDD4)` | `0x801516EC` | 56 |

The identical virtual entry belongs to three mutually exclusive module images;
the matcher compiles them separately. These are authored labels, not recovered
original names, formal prototypes, returns or ABI promises. `GENERIC` is the
entire eight-byte code scope of its independently identified module, not a
claim that a generic `jr ra` / `nop` pair uniquely identifies a cross-game routine.

Actual retail `SysChangeLevel` binds the exact `INIT.OVL` at `0x8015E978`.
Two genuine calls in that file, at offsets `0x30CC` and `0x49D0`, supply
`A1=0x80150950`, `A2=1` to the native overlay loader. INIT's `%s.OVL` format
and level-name table at `0x100F0` bind all 19 retail level names to the
original container's record-10 module. Native cached-HOG and CD-sector/raw
word-copy paths place the full module at that base, without a PS-X-header
subtraction. This is native loading evidence, not emulated runtime success or
a guarantee that an initializer ran.

The actual FOG reader copies 576 header bytes and its lookup scans 20 records;
the structural format still defines 18. The extra two slots are `0xCD` fill
in all 19 actual headers, and slot 10 is found before them. No extra record
or data scope is inferred. The native raw file-read function is 404 bytes;
the earlier 536-byte research window also included the next 132-byte
seek/reset function. Similarly, a 424-byte FogOpen window is not a whole
424-byte FogOpen function. These native references receive no new C credit.

Africa2's whole 32-byte function ends with `jr ra` / `nop` at offsets
`0x40` / `0x44`; the next distinct prologue begins at `0x48`.
Its only effects are zero writes to minimum 4/4/1-byte views at
`0x801511AC`, `0x801511B0`, `0x801511B4`, in the existing unclassified
post-code tail. The extern declarations allocate no source data and imply no
original object sizes, types, ownership, prior contents or complete layout.

The separate 116-byte smoke function has direct native callers at `+0x1F0`
and `+0x244` and ends at the module's code boundary. It clears the same tail
word at `0x801511B0`, passes a local position and the existing MAIN direction
object to `ParticleSmoke`, and stops the shake instance at `0x80151168`.
The verifier checks both consecutive data-address loads separately from the
store and the two MAIN calls. The existing CDK profile matches the whole
body; no data, callee, or twelve-byte compiler padding credit is added.

Full image/module identities, native boundaries and bindings were qualified
before C. The first ordinary private and unchanged public forms both matched
the complete 8/32-byte bodies using the existing CDK/default-G0/noGP profile,
without source variants, qualifiers, barriers or new compiler flags.
[`config/level_overlay_functions.json`](../config/level_overlay_functions.json)
records exact hashes, source paths, minimum writes and native evidence.

Africa1's whole 60-byte code scope reads a word gate at `0x8012236C`.
Only when it is zero does it load the pointer slot at `0x8012D79C`, read a
signed halfword at pointed offset2, and call native `0x80043DC4` with its
sign-extended value in A0 and literal114 in A1. The gate and pointer are
minimum4-byte read views; the pointed view is minimum4 bytes, not an
original layout or allocation size. No null, index-capacity, owner, original
type, ABI or initializer-dispatch guarantee is inferred. The root writes no
data. The callee's entire212-byte unique native body ends before the next
prologue at `0x80043E98` and receives reference-only credit, not new callee C.
Whole module identity, canonical slot co-bindings, native control/call bounds
and an own metadata no-prior-C audit preceded its first private attempt.
First ordinary private and unchanged public60 C were exact with the same
existing profile. The general native binder now checks actual reads and
genuine JALs separately from stores; it changes no compiler flags or alignment
rules and retains the two previous source bodies and whole ELFs.

Jungle3's whole40 reads the guest-address word at input+28, then the unsigned
byte at referenced+18. Only when that byte is zero does it write1 to tail byte
`0x80151768`. The input and referenced minimum accessed views are32/natural4
and19/natural1, not original types, layouts, capacities, owners or null-safety
guarantees. The extern byte allocates no data. Before C, the complete40,
preceding888 and following1828-byte caller had unique whole hashes and closed
native control flow. The caller materializes entry `0x80150D08` as A2 at file
`0x55C/0x560` before JAL `0x570` to `0x80079AEC`; it also zero-stores the same
tail byte at `0x578/0x57C`. This is a genuine pointer reference, not a proven
runtime registration interface or callback ABI. The first private and unchanged
public whole40 forms match the existing profile. Other caller/callback bytes,
the external callee and the tail receive no additional C or data credit.

Jungle3's separate whole148 reads the address at input+24, requiring the
signed halfword at referenced+14 to equal18. It then admits only word-gate
values16/17 at `0x8012D880`, using unsigned modulo32 subtraction and comparison.
Only after both conditions pass does it read canonical actor slot `0x8012D79C`,
follow its address at offset12 and copy four words to a local16-byte
`SfOffset4`. It calls same-module native `0x80150D30` once with original A0,
the local copy and A2=1. The input/state/actor/copied minimum views are
28/natural4,16/natural2,16/natural4 and16/natural4; no original types, full
layouts, capacities, owners, null-safety, return or ABI guarantees are inferred.

Before C, root148, callee1828 and the separate236-byte pointer-reference routine
were whole unique closed native CFGs; the pointer references at `0x568/0x56C`
and `0xD04/0xD08` are genuine A3 materializations, not runtime invocation proof.
The first ordinary private and unchanged public148 forms match the existing
compiler profile. The general binder now validates local callee module identity,
file/code bounds, derived runtime address, whole native hash and genuine JAL;
main-executable references remain separate. The 1,828-byte callee remains
native-only; the separate 236-byte object-event callback now matches C.

The 56-byte installer follows the object-event callback's complete return and
ends at the module's code boundary. INIT's `LevelSpecificInit` loads a level
index, scales it by four, and dispatches through the table at INIT `+0x48`
(`jalr` at `+0x5A0C`). Native slot 2 (`+0x50`) holds `0x801516EC`; the
installer ignores the supplied mode. It stores `0x80151600` in the
startup-cleared MAIN BSS slot `0x801222A8` and passes `0x80151454` to
`DamageSetDestroyedCallback`. The existing PSX profile matches the whole
installer. Its eight compiler pad bytes and the BSS slot receive no credit.
Native verification checks all 39 INIT slots against the level-name tables
and authenticated FOG/FOG2 placements. Besides JUNGLE3 at slot 2, slots 3
and 4 select AFRICA1 and AFRICA2, slots 19–38 select ARENA1, and the rest
select GENERIC. GENERIC, AFRICA1, and AFRICA2 share the pointer value
`0x80150978` but provide different functions. AFRICA2's MAIN class 112
entry is separate from its INIT callback.

The separately registered destroyed callback now matches all 280 bytes with
the existing CDK profile. As in retail, it checks kind 95, compares the
tracked and destroyed objects' positions with vertical components negated,
and calls the local vector routine in mode zero when the fuzzy distance is
less than 1,280. The MAIN distance helper reads three words per point; the
local routine reads only the first and third words of its point argument.
Neither callee nor the eight compiler pad bytes receive new credit here.

Each FOG also carries copied standalone `BIN/MOVIE.OVL`, `MENU.OVL`,
`TITLE.OVL`, `INIT.OVL`, and `TITLE2.OVL` payloads. Their prefixes match the
retail standalone OVL files exactly; the remaining sector bytes are `0xCD`.
Counting these 95 physical copies as new code would duplicate the existing
overlay scope. Record 9 carries a level-specific `.BIN` resource, which has
not been established as executable code and receives no code credit.

SF2 uses the same 28-byte FOG record arrangement and contains named level
overlays (for example `AIRBASE.OVL`). This is a structural comparison, not a
claim that SF2's level-overlay code or runtime addresses match SF3.

## Shared ARENA1 callback

The existing PSX profile reproduces `SF3FOG_Arena1Done` at `[0x434, 0x518)`
in full (228 bytes). Native code at `+0xA5C/+0xA60` passes its entry to
`InterfaceSetDoneCallback`, and the callback can register itself. It switches
each of the two MAIN interface slots to mode 12 if needed. If neither needs
a change, it clears a byte in each player's pointed state and calls
`GameSysEOL` with the observed zero in A0. The independent MAIN call at
`0x8002A368` also supplies zero; no use of that argument by the callee is
claimed. The 20 arena placements still share one code allocation, and the
referenced data, callees, and 12 compiler pad bytes receive no credit here.

## Reproduce and extract locally

```powershell
python tools/verify_level_overlays.py "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin"
python tools/verify_level_overlays.py "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --out local/level_overlays
python tools\match_level_overlays.py --image "D:\Claude\SF3\local\retail\Syphon Filter 3 (USA).bin" --target-exe "D:\Claude\SF3\analysis\retail\extracted\SCUS_946.40"
```

The verifier checks the retail image SHA256, ISO extents, every FOG hash and
record-10 placement, logical sector declarations, `0xCD` trailers, payload
hashes, selected code intervals, and terminal return instructions. Extraction
writes one canonical full-sector payload per unique module to `local/`; no
retail game bytes belong in Git. Existing output files are checked by hash.

The original single-player report partitioned the four unique code intervals into recovered and
target-only units in `level_overlay_code` and per-module categories. It counts
five recovered functions / 288 bytes, never their data views. All 19 FOG placements remain
provenance, with `GENERIC.OVL` counted once in the denominator. The source-only
tracker needs canonical local extracts: run the verifier above with `--out`
before generating a fresh report. The committed report and CI do not contain
game bytes. `match_level_overlays.py` with no input arguments is the ordinary
source-only CI rebuild against these committed fingerprints; it is not fresh
disc verification. Both `--image` and `--target-exe` must be supplied together
for original input and native load/binding checks. A level-overlay data scope
still needs stronger ownership or section-map evidence for the uncertain ranges.
