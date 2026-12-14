# BNR - relocatable object-class code modules (SF2, also SF3)

> **SF3 note:** written for SF2; SF3 uses the same format (verified on the SF3 retail disc). SF3-specific files are listed in README.md.

**Confidence: high** for container/loading (prototype `__relocDispatch` 0x80029AB4,
`SYSRelocInit` 0x80029A70, map groups `_obj_<name>_*`); the payload is MIPS code.

## Where
A HOG inside `DLF.RFF` (header +0x6C offset, +0x70 size, see [RFF.md](RFF.md)) holding
`OBJ_<NAME>.BNR` blocks, e.g. AIRBASE: `OBJ_DOOR, OBJ_DORP, OBJ_GEN, OBJ_GLSS, OBJ_INTR,
OBJ_LIT, OBJ_SNKF, OBJ_SWIT, OBJ_TGT`. Only the classes a level uses are included.

## Content
Each block is the `.text` (followed by `.rdata`) of one object class, linked separately at
**origin 0** - the prototype map has a group per class (`_obj_door_org = 0`,
`_obj_door_text_size`, `_obj_door_rdata_obj`, ...; classes: beam cat door dorp efx efx2
efx3 efx4 elef elev fire fnpc gen glss heli imag intr ldet lir lit lrot lspt nvis nvns
para part path prop rain rot scam snd snkf snow swit tgt veh). There is no header and no
data/bss section: the block is executed in place.

- Internal calls use PC-relative `bal`; calls into the engine use absolute `jal` into the
  main executable (all `jal` targets in the AIRBASE modules lie in 0x80000000-0x801FFFFF);
  globals are addressed absolutely (`lui 0x8011..0x8013`). Hence a module is
  position independent and needs no relocation table.
- Entry point = offset 0. `__relocDispatch(obj, entry, a2, a3)` looks up the class in
  `gDispatchFunctions` (0x83 entries; +0 function pointer, +4 flags bit 0 = resolved,
  +8 class name), on first use resolves `"%s.BNR"` with `EGSHogGetBlockByName` in the
  level's BNR HOG, caches the pointer, then calls it as `fn(obj, 0, a2, a3)`.
  `SYSRelocInit` clears the resolved flags on level load.

`OBJ_TGT.BNR` is reported as 157920 bytes only because it is the last HOG block and runs
to the end of the enclosing data; its real length is bounded by DLF header +0x70.

## Matching note
The USA ByteMatch overlay denominator includes these modules once each. Recovered code is
reported by module-relative file offset, not a retail virtual address. The BNR matcher
rebuilds each recovered function at two synthetic addresses in the same MIPS jump region
and verifies that both yield the original bytes. To check the native packed placement,
dispatcher and call bindings as well, run `python tools/match_bnr_modules.py --image IMAGE --target-exe EXE`.
Declared MAIN BSS word stores must also match their native LUI/SW pair and fall within
the retail BSS range; the store targets do not receive data credit.
Declared indexed word loads verify the scaling and address instructions against the
initialized MAIN range. A native first-word fingerprint binds the table base without
claiming its extent or giving it data credit.
Extract with `docs/formats/tools/rff.py DLF.RFF -x OUT` or use
`docs/formats/tools/hog.py` on the region at header +0x6C.

## Remnant modules (OBJ_SCEN.BNR)

`OBJ_SCEN.BNR` is a byte-identical remnant of the SF2 module of the same name: the 5,160-byte file and its
SHA-256 (`b203adc9...`) are equal in both games, and `SCUS_946.40` has no `OBJ_SCEN` class name, descriptor
or dispatcher kind, so SF3 never instantiates it. Its absolute references are SF2 addresses: the 20 `jal`
sites (14 targets, `scenCallee_*`/`sf_func_*` names), the address of one MAIN routine formed with
`lui`/`addiu` (`scenCallee_8002D9A4`) and seven MAIN data words (`D_801xxxxx`) point mid-function or at
unrelated data in SF3 and carry no SF3 meaning. They are never bound to SF3 symbols.

`config/bnr_module_scope.json` marks the module with `remnant_of: "SF2 OBJ_SCEN.BNR"` and
`remnant_payload_sha256` (must equal the module file SHA-256). Only such a module may use remnant mode
(`tools/match_bnr_modules.py`): its five rows (the SF2 C, SF2's authored `OBJ_SCEN_<offset>` names) are built
with the SF2 adapter's generic `--module-base-symbols` mode (`module_base_symbols`: symbol -> module offset)
at both link bases; every foreign reference is declared per site in `foreign_references` (a `jal` site, or a
`[lui, lower]` pair) and checked word for word; any undeclared `jal` or MAIN-range `lui` fails; and the rows
must tile the code interval and rebuild its SHA-256 byte for byte. With a disc image the packed FOG placement
is still verified; the class-name, descriptor and dispatch-entry checks are skipped for a remnant, because
there is no SF3 class to check. Category: overlay code (OBJ_SCEN_05C0 FORCED, 2 constructs; the three
`break 0` traps at +0x104, +0x160 and +0x77C are original inline asm, `debug_break`).