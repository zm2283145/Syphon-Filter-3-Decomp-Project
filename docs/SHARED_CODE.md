# First shared-engine C reconstructions

The SF3 retail build now has **16 exact shared functions, 956 code bytes**:
nine source adaptations from SF1, five from SF2, and two new C reconstructions
guided by the SF2 prototype map. All were rebuilt with
the pinned PlayStation toolchain at their SF3 addresses.

Nine authored C routines from the [SF1 decomp](https://github.com/zm2283145/Syphon-Filter-Decompilation)
at commit `179a45a02017f904ae8ce159f1c681fe4226aa0a` were adapted into
`src/recovered/`. SF1's PS1 build ledger marks those routines as exact
against SF1 retail. Their SF1 retail instruction bytes are also identical
to the corresponding SF3 USA retail bytes. The SF2 prototype `SYPHON.MAP`
also identifies eight of these as exact full intervals at separate addresses.
`EGSFrameLinkParent` was located by a unique full-function byte search from
SF1 retail; SF2 map evidence is not claimed for that routine.
The SF2 research snapshot is commit `ea14079520194a7a380f1515d25896d90118b8d1`;
the local prototype map and executable fingerprints are recorded in the
shared-function manifest.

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
| **SF1-sourced subtotal** | | | | **652** |

The later [SF2 decomp](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project)
at commit `3a1a1aaa85346e02a300d47837e66ca66f355d3b` has seven exact
SF2 retail routines. Five have unique exact full-function matches in SF3
retail and in the SF2 prototype map; their C now compiles exactly for SF3.
`SniperModeHasCursor` and `SniperModeHasScope` have no full exact match in
SF3 retail and were not transferred.

| Name | SF2 retail | SF2 mapped prototype | SF3 retail | Exact bytes |
| --- | --- | --- | --- | ---: |
| `ObjectHelicopterPartsCheck` | `0x80047CE0` | `0x800469CC` | `0x80048D14` | 36 |
| `NPCUninitSlot` | `0x80086C2C` | `0x80082D18` | `0x80089314` | 36 |
| `CollisionGobjSetMode` | `0x8008F878` | `0x8008AF80` | `0x800920BC` | 32 |
| `ObjectSoundBlockInit` | `0x80044FDC` | `0x80044A70` | `0x800460AC` | 40 |
| `Textstrlen` | `0x800A6238` | `0x800A451C` | `0x800A8E00` | 88 |
| **SF2-sourced subtotal** | | | | **232** |
| **Subtotal from sibling C** | | | | **884** |

The SF2 prototype map also names two short routines whose complete instruction
sequences match uniquely in all five supplied SF3 builds. Their C was
reconstructed in this project and compiled byte for byte against SF3 retail.

| Name | SF2 mapped prototype | SF3 retail | Exact bytes |
| --- | --- | --- | ---: |
| `EndFlash` | `0x80016B30` | `0x8001701C` | 32 |
| `EGSCameraSetReferenceAnim` | `0x80015C28` | `0x800160E8` | 40 |
| **Grand total** | | | **956** |

`config/shared_functions.json` records the full SF3 retail fingerprints and
corresponding addresses in the August prototype, October review prototype,
and both demos. All sixteen code spans have identical bytes in those five SF3
executables. The addresses differ by build and should never be mixed.

The tracked C compiles with pinned `gcc-2.7.2-cdk`, maspsx, and GNU MIPS
binutils to the sixteen exact SF3 retail function bodies. `SpriteSetMultiXY`
requires the pinned `gcc-2.7.2-psx` variant and `--expand-div`; these settings
are recorded per function. Reproduce locally with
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

The linker map supplies function names and addresses. It does not supply
local variable names, complete types, or original source bodies. The current
structure views are bounded by observed field accesses, and filenames under
`src/recovered/` indicate current organization rather than proven original
module ownership. Of the 956 exact bytes, 904 lie in the main code scope
tracked by ByteMatch; 52 are in an overlay. The provisional function inventory
is described in [the ByteMatch notes](BYTEMATCH.md).

Two tempting names, `EGSListFind` and `EGSMiscMemset`, match SF2 prototype
intervals in SF3 but differ from SF1 retail bytes. Their SF1 C should be
reviewed against SF3 control flow and calling conventions before adaptation.
