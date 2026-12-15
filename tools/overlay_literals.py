"""Bank-local data leaves that can link before their parent tables."""

import struct

from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_data_elf


LEAVES = {
    "INIT": (("D_8016EB60", 4, True), ("D_8016EC20", 16, True),
             ("D_8015EB0C", 16, False), ("D_8015EB1C", 16, False),
             ("D_8015EB2C", 16, False), ("D_8015EB3C", 8, False), ("D_8015EB44", 24, False),
             ("D_8015EB5C", 8, False), ("D_8015EB64", 8, False), ("D_8015EB6C", 8, False),
             ("D_8015EB74", 8, False), ("D_8015EC18", 12, False), ("D_8015EC40", 20, False),
             ("D_8015ECA0", 12, False), ("D_8015ECAC", 12, False),
             ("D_8015ECB8", 12, False), ("D_8015ECC4", 8, False),
             ("D_8015EC60", 16, False), ("D_8015EDC0", 8, False), ("D_8015EDB0", 16, False),
             ("D_8015EDC8", 16, False), ("D_8015EDD8", 16, False),
             ("D_8015EE0C", 20, False), ("D_8015EE20", 20, False)),
    "MENU": (("D_80146D98", 8, False), ("controllerAssignments", 12, True),
             ("mPresetControllerConfiguration", 20, True), ("D_8014F9E4", 4, True), ("D_8014F6C4", 4, True)),
    "MENU2": (("D_80146D50", 8, False), ("controllerAssignments", 12, True),
              ("mPresetControllerConfiguration", 20, True), ("D_8014F4E0", 4, True), ("D_8014F1EC", 4, True)),
    "TITLE": (("D_80150B50", 4, False), ("D_80150B5C", 4, False),
              ("D_80150BBC", 24, False), ("D_80150BD4", 16, False), ("D_80150DD0", 4, False),
              ("D_80150D54", 24, False), ("mFileHeader", 512, True),
              ("D_80157138", 464, True), ("D_80157308", 8, True), ("D_80157310", 40, True),
              ("D_80157358", 4, True), ("D_80157368", 4, True), ("D_8015736C", 8, True),
              ("D_80157374", 4, True), ("D_80157378", 4, True),
              ("D_80150E74", 8, False), ("D_80157424", 8, True), ("D_80150E70", 4, False),
              ("D_8015742C", 4, True), ("D_80157430", 4, True), ("D_8015741C", 4, True), ("D_80157418", 4, True),
              ("D_80150A58", 112, False), ("D_80150AC8", 120, False),
              ("D_80157420", 4, True), ("D_80150A48", 16, False), ("D_80150B40", 16, False),
              ("D_80150BA0", 16, False), ("D_80150BB0", 12, False),
              # All six 24-byte records selected by iTitleStart.
              ("D_80156E5C", 24, True), ("D_80156E74", 24, True),
              ("D_80156E8C", 48, True), ("D_80156EBC", 48, True)),
    "TITLE2": (
               ("D_80150ED4", 24, False), ("D_80150EEC", 16, False), ("D_801510E8", 4, False),
               ("D_8015106C", 24, False), ("mFileHeader", 512, True), ("D_8015C794", 4, True),
               ("D_8015C9E8", 464, True), ("D_8015CBB8", 8, True), ("D_8015CBC0", 40, True),
               ("D_80150E38", 4, False), ("D_80150E44", 4, False),
               ("D_8015CC08", 4, True), ("D_8015CC18", 4, True), ("D_8015CC1C", 8, True),
               ("D_8015CC24", 4, True), ("D_8015CC28", 4, True),
               ("D_80150978", 8, False), ("D_80150980", 8, False), ("D_80150988", 8, False),
               ("D_80150990", 8, False), ("D_80150998", 8, False), ("D_801509A0", 8, False),
               ("D_801509A8", 8, False), ("D_801509B0", 8, False), ("D_801509B8", 4, False),
               ("D_801509BC", 8, False), ("D_801509C4", 4, False), ("D_801509C8", 4, False),
               ("D_801509CC", 8, False), ("D_801509D4", 8, False), ("D_801509DC", 8, False),
               ("D_801509E4", 8, False), ("D_801509EC", 4, False), ("D_801509F0", 8, False),
               ("D_801509F8", 8, False), ("D_80150A00", 8, False), ("D_80150A08", 8, False),
               ("D_80150A10", 8, False), ("D_80150A18", 8, False), ("D_80150A20", 8, False),
               ("D_80150A28", 8, False), ("D_80150A30", 8, False), ("D_80150A38", 8, False),
               ("D_80150A40", 8, False), ("D_80150A48", 12, False), ("D_80150A54", 8, False),
               ("D_80150A5C", 12, False), ("D_80150A68", 8, False), ("D_80150A70", 8, False),
               ("D_80150A78", 8, False), ("D_80150A80", 8, False), ("D_80150A88", 8, False),
               ("D_80150A90", 8, False), ("D_80150A98", 8, False), ("D_80150AA0", 8, False),
               ("D_8015C7A4", 2, True), ("D_8015C7A6", 2, True), ("D_8015C7A8", 2, True),
               ("D_8015C7AA", 2, True), ("D_8015CCC8", 4, True), ("D_8015CCD8", 4, True),
               ("D_8015D110", 4, True), ("D_8015D114", 4, True), ("D_8015D118", 20, True),
               ("D_8015D12C", 4, True), ("D_8015D130", 4, True),
               ("D_8015C790", 4, True), ("D_8015C798", 4, True),
               ("D_8015124C", 8, False), ("D_8015CCD4", 4, True), ("D_8015117C", 4, False),
              ("D_8015CC58", 4, True), ("D_8015CCDC", 4, True), ("D_8015CCE0", 4, True),
               ("D_8015CCCC", 4, True), ("D_80150AE8", 112, False), ("D_80150B58", 56, False),
               ("D_80150B90", 120, False), ("D_80150C08", 16, False), ("D_80150C18", 104, False),
               ("D_80150C80", 128, False), ("D_80150D00", 96, False), ("D_80150D60", 80, False),
               ("D_80150DB0", 120, False), ("D_8015CCD0", 4, True), ("D_8015D1F4", 4, True),
               ("D_80150EB8", 16, False), ("D_80150EC8", 12, False), ("D_80150E28", 16, False)),
    "MOVIE": (("D_80146978", 8, False), ("D_80146C60", 28, False)),
}


def independent_leaves(target, objects, linked):
    """Relink compiled data leaves without claiming their full data unit."""
    from combined_link import BUILD, Object

    removed, leaves = set(), []
    for symbol, extent, writable in LEAVES.get(target, ()):
        owner, = [obj for obj in objects if symbol in obj.exports]
        if owner in linked:
            continue
        address = owner.exports[symbol]
        offset = address - owner.start
        elf = read_elf(owner.path)
        section, = [s for s in elf["sections"] if s["name"] == owner.section]
        if (section["type"] != 1 or section["flags"] != (3 if writable else 2)
                or not 0 <= offset <= owner.size - extent
                or any(address < other < address + extent for other in owner.exports.values())):
            raise ValueError(f"{target}: invalid data leaf extent for {symbol}")
        for reloc in elf["sections"]:
            if reloc["name"] not in (".rel" + owner.section, ".rela" + owner.section):
                continue
            layout = "<IIi" if reloc["type"] == 4 else "<II"
            if any(offset - 3 <= entry[0] < offset + extent
                   for entry in struct.iter_unpack(layout, reloc["data"])):
                raise ValueError(f"{target}: relocation overlaps data leaf {symbol}")
        folder = BUILD / "sdk"
        folder.mkdir(parents=True, exist_ok=True)
        output = folder / f"{target.lower()}_{symbol}.o"
        write_data_elf(output, section["data"][offset:offset + extent], symbol)
        if not writable:
            linux_run(["mipsel-linux-gnu-objcopy", "--rename-section",
                       ".data=.rodata,alloc,load,readonly,data,contents",
                       output.relative_to(ROOT).as_posix()])
        leaves.append(Object(output, ".data" if writable else ".rodata", address, extent, [],
                             {symbol: address}, {}))
        removed.add(owner.start)
    return [obj for obj in objects if obj.start not in removed] + leaves if leaves else objects
