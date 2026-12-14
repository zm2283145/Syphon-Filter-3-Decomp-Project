# BNR - relocatable object-class code modules (SF2, also SF3)

> **SF3 note:** written for SF2; SF3 uses the same format (verified on the SF3 retail disc). SF3-specific files are listed in README.md.

**Confidence: high** for container/loading (prototype `__relocDispatch` 0x80029AB4,
`SYSRelocInit` 0x80029A70, map groups `_obj_<name>_*`); the payload is MIPS code.

## Where
A HOG inside `DLF.RFF` (header +0x6C offset, +0x70 size, see [RFF.md](RFF.md)) holding
`OBJ_<NAME>.BNR` blocks, e.g. AIRBASE: `OBJ_DOOR, OBJ_DORP, OBJ_GEN, OBJ_GLSS, OBJ_INTR,
OBJ_LIT, OBJ_SNKF, OBJ_SWIT, OBJ_TGT`. Presence does not establish runtime use.

### SF3 SENATE2: inherited SF2 code

`FOG/SENATE2.FOG` (LBA 26041), record sector 411, has its BNR HOG at
DLF +114756. The unique `OBJ_SCEN.BNR` at DLF +132044 has the same 5,160-byte
SHA-256 (`b203adc95b1566edba91e723c1e25aaec35f97fcfdeb5579918454ba7b56d53d`)
as the [SF2 TRAIN module](https://github.com/zm2283145/Syphon-Filter-2-Decomp-Project/blob/2f5565d0c314a98c7503528783854f870504c482/config/bnr_module_scope.json).
`config/inherited_scen.json` pins the scope and `mission_overlay_functions.json`
Git blobs and the three MIT SF2 team source blobs. The implementation is split
by function for independent links, using the local SF2 include and the two SF2
scenery types from `include/sf/recovered.h`. Names are authored offsets.

Run `python tools/match_bnr_modules.py --image IMAGE --target-exe EXE` with the
pinned US inputs and extracted BNR copies. Without private inputs the worker
still rebuilds the five functions at the SF2 nominal anchor 0x80180000 and
proof bases 0x80150000 and 0x80170000. Only module symbols and `_gp` move.
Each link checks 128 text relocations (20 calls, 17 HI/LO pairs, 71 S7-relative
references and three local branches), individual symbols and the contiguous
code hash over `[0,0xBD8)`. The final eight assembler fill bytes are not code.
The original `break 0` assertions are at +104, +160 and +77C hex; +5C0 also
uses an s0 constraint and empty barrier and is disclosed as forced.

The SF3 kind-113 dispatch table selects MAIN `RELOC_OBJ_SCEN` at 0x800C583C.
Nine of 14 distinct absolute call targets in this file land inside other SF3
routines. These are **SF2 bindings only**. No SF3 link, load or execution of
this copy has been confirmed. Other BNRs retain native proof requirements.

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
`tools/link_bnr.py` also checks combined allocations against the packed retail
modules at both proof bases. It accepts verified MAIN and INIT export maps,
keeps same-module calls local, and excludes inherited `OBJ_SCEN` and copies of
the same module from the linked units. OBJ_SNOW uses a separate `_gp` at
each proof base for its S7-relative module accesses. The dispatch store at
`+0x1AC` and update load at `+0x308` establish a one-byte runtime flag at
module offset `0xE28`. Its zero value does not establish initialized data
ownership, so it receives no data credit. Other modules' unresolved GP
relocations stay out of the combined link.
Declared MAIN BSS word stores must also match their native LUI/SW pair and fall within
the retail BSS range; the store targets do not receive data credit.
Declared indexed word loads verify the scaling and address instructions against the
initialized MAIN range. A native first-word fingerprint binds the table base without
claiming its extent or giving it data credit.
Extract with `docs/formats/tools/rff.py DLF.RFF -x OUT` or use
`docs/formats/tools/hog.py` on the region at header +0x6C.
