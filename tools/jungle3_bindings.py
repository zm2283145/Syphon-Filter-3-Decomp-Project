"""JUNGLE3 callback roles tied to actual ET_REL consumers and source providers."""
import struct

from elf32 import read_elf


# Every site is a HI16 immediately followed by its LO16, except the direct
# calls. Offsets are relative to the single FOG/JUNGLE3.OVL image. Symbols
# beginning with D_ are real globals in that module's .rodata and .data.
LOCAL = {
    "jungleInitialRecord": ("D_80150978", (0x050,)),
    "jungleInitialBytes": ("D_80150988", (0x07C,)),
    "jungleTemporaryPath": ("D_80151728", (0x284, 0x47C, 0x4C8, 0x4D0, 0x82C, 0x83C, 0x844, 0x84C)),
    "jungleFirstObject": ("D_80151740", (0x990,)),
    "sf3_fog_jungle3_first_object": ("D_80151740", (0xB20, 0xD0C)),
    "jungleSavedMode": ("D_80151748", (0x2C8, 0x354, 0x514)),
    "jungleSavedPoint": ("D_80151750", (0x2AC, 0x34C, 0x4E8)),
    "jungleSavedPath": ("D_80151758", (0x338, 0x4C0)),
    "jungleSavedFlag": ("D_80151760", (0x2D8, 0x50C)),
    "jungleRestorePath": ("D_80151768", (0x294, 0x578)),
    "sf3_fog_jungle3_flag": ("D_80151768", (0x3D0,)),
    "jungleThreat": ("D_80151770", (0x634, 0x77C)),
    "sf3_fog_jungle3_second_object": ("D_80151770", (0xD80,)),
    "junglePhaseTimer": ("D_80151778", (0x0B0, 0x0C8, 0x134, 0x144, 0x20C, 0x220, 0x41C, 0x438)),
    "sf3_fog_jungle3_event_flag": ("D_80151778", (0xD28,)),
    "jungleSavedMovement": ("D_80151780", (0x308, 0x51C)),
    "jungleHookOne": ("SF3FOG_Jungle3FirstHook", (0x554, 0x97C)),
    "sf3_fog_jungle3_first_hook": ("SF3FOG_Jungle3FirstHook", (0xCFC,)),
    "jungleHookTwo": ("SF3FOG_Jungle3SetFlagIfZero", (0x55C,)),
    "jungleHookThree": ("SF3FOG_Jungle3GatedVectorCall", (0x568,)),
    "sf3_fog_jungle3_vector_call": ("SF3FOG_Jungle3ReactToThreat", (0xBFC, 0xC98)),
}
RESIDENT = {
    "jungleObjects": ("gGobjArray", (0x63C, 0x784)),
    "jungleObjectInfo": ("gameObjectsInfo", (0x15C, 0xA7C)),
    "junglePlayer": ("gPlayerInfo", (0x704, 0xA28)),
    "junglePlayer2": ("gPlayer2Info", (0xA3C,)),
    "junglePlayerMode": ("gPlayerInfoE4", (0x8E4,)),
    "sf3_fog_jungle3_gate": ("gPlayerInfoE4", (0xC40,)),
}
VIEWS = {role: owner for role, (owner, _) in {**LOCAL, **RESIDENT}.items()}
# These names are already shared. Keep both branches of the installer and
# the return path to the resident dispatcher in the same proof.
CALLBACKS = {
    "SF3FOG_Jungle3ObjectEvent": (0xDA0,),
    "SF3FOG_Jungle3Destroyed": (0xDA8,),
    "sf3_fog_object_event_hook": (0xDB4,),
    "DamageSetDestroyedCallback": (0xDBC,),
    "SF3FOG_Jungle3GatedVectorCall": (0xD04,),
    "SysPostMessage": (0x1E0,),
    "npcMovementGobjSetPathEndPoints": (0x35C, 0x870),
}
DIRECT = {"sf3_fog_jungle3_vector_call", "DamageSetDestroyedCallback", "SysPostMessage",
          "npcMovementGobjSetPathEndPoints"}


def check(objects, *, base=0x80150950):
    """Reject ambiguous ownership or a different set of live relocation sites."""
    expected = {k: offsets for k, (_, offsets) in {**LOCAL, **RESIDENT}.items()}
    expected.update(CALLBACKS)
    sites = {name: [] for name in expected}
    for obj in objects:
        if obj.section != ".text":
            continue
        elf = read_elf(obj.path)
        for section in elf["sections"]:
            if section["name"] != ".rel.text":
                continue
            for offset, info in struct.iter_unpack("<II", section["data"]):
                role = elf["symbols"][info >> 8]["name"]
                if role not in sites:
                    continue
                sites[role].append((obj.start - base + offset, info & 255))
                owner = VIEWS.get(role, role)
                if role in LOCAL or owner.startswith("SF3FOG_"):
                    provider, = [o for o in objects if owner in o.exports]
                    is_code = owner.startswith("SF3FOG_")
                    if ((provider.section == ".text") != is_code
                            or is_code and provider.start != provider.exports[owner]
                            or obj.imports.get(role) != provider.exports[owner]):
                        raise ValueError(f"Wrong JUNGLE3 provider for {role}")
                elif any(owner in o.exports for o in objects):
                    raise ValueError(f"JUNGLE3 shadows resident provider {owner}")
    for role, offsets in expected.items():
        required = ([(i, 4) for i in offsets] if role in DIRECT else
                    [pair for i in offsets for pair in ((i, 5), (i + 4, 6))])
        if sorted(sites[role]) != required:
            raise ValueError(f"Unexpected JUNGLE3 relocations for {role}")
