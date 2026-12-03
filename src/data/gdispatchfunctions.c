/* gDispatchFunctions: MAIN data 0x8010F0F0, 532 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x80105B14, 524 bytes there): same layout with SF3 addresses in the pointer slots and two
 * more entries at the end (0x8010F2FC/0x8010F300 -> gStubOBJ_SND/gStubOBJ_VEH); the following
 * prototype object mSystemStateStack starts at 0x8010F304 in SF3 (code references agree).
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char D_80150998[];
extern char func_80039C18[];
extern char func_8003B488[];
extern char func_800493B4[];
extern char func_800799A8[];
extern char func_8007B168[];
extern char func_80084A48[];
extern char func_800AF538[];
extern char func_800C583C[];
extern char gStubOBJ_BEAM[];
extern char gStubOBJ_DOOR[];
extern char gStubOBJ_DORP[];
extern char gStubOBJ_EFX[];
extern char gStubOBJ_EFX2[];
extern char gStubOBJ_EFX3[];
extern char gStubOBJ_EFX4[];
extern char gStubOBJ_ELEF[];
extern char gStubOBJ_ELEV[];
extern char gStubOBJ_FIRE[];
extern char gStubOBJ_FNPC[];
extern char gStubOBJ_GEN[];
extern char gStubOBJ_GLSS[];
extern char gStubOBJ_HELI[];
extern char gStubOBJ_IMAG[];
extern char gStubOBJ_INTR[];
extern char gStubOBJ_LDET[];
extern char gStubOBJ_LIR[];
extern char gStubOBJ_LIT[];
extern char gStubOBJ_LROT[];
extern char gStubOBJ_LSPT[];
extern char gStubOBJ_NVIS[];
extern char gStubOBJ_NVNS[];
extern char gStubOBJ_PARA[];
extern char gStubOBJ_PART[];
extern char gStubOBJ_PATH[];
extern char gStubOBJ_PROP[];
extern char gStubOBJ_RAIN[];
extern char gStubOBJ_ROT[];
extern char gStubOBJ_SCAM[];
extern char gStubOBJ_SND[];
extern char gStubOBJ_SNKF[];
extern char gStubOBJ_SNOW[];
extern char gStubOBJ_SWIT[];
extern char gStubOBJ_TGT[];
extern char gStubOBJ_VEH[];

/* SF2 prototype 0x80105B14 */
unsigned int gDispatchFunctions[133] = {
    (unsigned int)func_8003B488, (unsigned int)func_80084A48, (unsigned int)func_80084A48, (unsigned int)func_80084A48, (unsigned int)gStubOBJ_GEN, (unsigned int)func_8007B168,
    (unsigned int)gStubOBJ_SND, (unsigned int)gStubOBJ_PART, (unsigned int)func_8003B488, (unsigned int)gStubOBJ_BEAM, (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_INTR,
    (unsigned int)gStubOBJ_INTR, (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_DOOR, (unsigned int)gStubOBJ_DORP, (unsigned int)gStubOBJ_DORP, (unsigned int)gStubOBJ_DORP,
    (unsigned int)gStubOBJ_DOOR, (unsigned int)gStubOBJ_ELEF, (unsigned int)gStubOBJ_SND, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_ELEV, (unsigned int)func_800493B4,
    (unsigned int)gStubOBJ_FNPC, (unsigned int)gStubOBJ_ROT, (unsigned int)gStubOBJ_FIRE, (unsigned int)gStubOBJ_FIRE, (unsigned int)gStubOBJ_FIRE, (unsigned int)gStubOBJ_FIRE,
    (unsigned int)func_800493B4, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_EFX3, (unsigned int)gStubOBJ_GEN,
    (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS,
    (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_HELI, (unsigned int)gStubOBJ_ROT, (unsigned int)gStubOBJ_IMAG,
    (unsigned int)gStubOBJ_IMAG, (unsigned int)gStubOBJ_INTR, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LROT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT,
    (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT,
    (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LDET, (unsigned int)gStubOBJ_LIR, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LROT, (unsigned int)gStubOBJ_LSPT,
    (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_NVIS, (unsigned int)gStubOBJ_NVNS, (unsigned int)gStubOBJ_PATH, (unsigned int)func_800AF538,
    (unsigned int)func_800AF538, (unsigned int)func_800AF538, (unsigned int)gStubOBJ_RAIN, (unsigned int)gStubOBJ_EFX4, (unsigned int)func_80039C18, (unsigned int)func_80039C18,
    (unsigned int)gStubOBJ_EFX, (unsigned int)gStubOBJ_EFX, (unsigned int)gStubOBJ_SNKF, (unsigned int)gStubOBJ_SNOW, (unsigned int)gStubOBJ_EFX2, (unsigned int)gStubOBJ_EFX2,
    (unsigned int)gStubOBJ_SWIT, (unsigned int)gStubOBJ_SWIT, (unsigned int)gStubOBJ_SWIT, (unsigned int)gStubOBJ_SWIT, (unsigned int)gStubOBJ_SWIT, (unsigned int)gStubOBJ_SWIT,
    (unsigned int)gStubOBJ_SWIT, (unsigned int)func_800493B4, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_EFX, (unsigned int)gStubOBJ_VEH,
    (unsigned int)gStubOBJ_VEH, (unsigned int)gStubOBJ_GLSS, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_LIT, (unsigned int)gStubOBJ_PARA, (unsigned int)gStubOBJ_DOOR,
    (unsigned int)func_8003B488, (unsigned int)gStubOBJ_INTR, (unsigned int)func_8003B488, (unsigned int)func_8003B488, (unsigned int)func_8003B488, (unsigned int)gStubOBJ_INTR,
    (unsigned int)gStubOBJ_PARA, (unsigned int)func_8003B488, (unsigned int)gStubOBJ_PROP, (unsigned int)func_8003B488, (unsigned int)D_80150998, (unsigned int)func_800C583C,
    (unsigned int)gStubOBJ_SCAM, (unsigned int)func_8003B488, (unsigned int)func_8003B488, (unsigned int)func_8003B488, (unsigned int)func_8003B488, (unsigned int)gStubOBJ_INTR,
    (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_LIR, (unsigned int)gStubOBJ_GEN, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_TGT, (unsigned int)gStubOBJ_TGT,
    (unsigned int)func_8003B488, (unsigned int)gStubOBJ_SND, (unsigned int)gStubOBJ_LIT, (unsigned int)func_800799A8, (unsigned int)gStubOBJ_SND, (unsigned int)gStubOBJ_SND,
    (unsigned int)gStubOBJ_VEH,
};
