/* SF3 retail BIN/INIT.OVL +0x5738..+0x5894: FinishSettingUpGameObjects (348 bytes); the assembler pads its .text to 352 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* FinishSettingUpGameObjects (SF2 twin): per-GOBJ finish callbacks and object-string flags; SF3 object-string table has 20 entries. Renamed labels: func_801621D4->func_8016829C. */
/* FinishSettingUpGameObjects: Finishes every created GOBJ: runs the level-specific finish callback and iFinishGobjInit (0x801621D4) with the object type, then flags (+0x27 |= 0x40) objects whose type and subtype appear in the object-string table. */
void FinishSettingUpGameObjects(void)
{
    extern void func_8016829C();
    struct StrTable { int32_t count; int16_t ids[20]; int16_t ids2[20]; char *str[20]; };
    struct Rt { char pad[0x27]; uint8_t f27; };
    struct GOI { char pad[0x2a]; uint8_t f2a; char pad2[0x4a - 0x2b]; int16_t f4a; };
    extern struct StrTable gObjectStringTable;
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Rt **gRtArray __asm__("gGobjArray");
    extern int32_t gLevelGameObjCount;
    extern void (*gLevelSpecificFinishGobjInitCallback)(struct Rt *rt, int32_t type);
    int32_t n;
    int32_t i;
    int32_t j;
    struct Rt *rt;
    int32_t type;
    int32_t sub;

    n = gObjectStringTable.count;
    for (i = 0; i < gLevelGameObjCount; i++) {
        rt = gRtArray[i];
        if (rt) {
            type = gGOI[i].f2a;
            sub = gGOI[i].f4a;
            if (gLevelSpecificFinishGobjInitCallback)
                gLevelSpecificFinishGobjInitCallback(rt, type);
            func_8016829C(rt, type);
            for (j = 0; j < n; j++) {
                if (gObjectStringTable.ids[j] == type && (gObjectStringTable.ids2[j] == sub || gObjectStringTable.ids2[j] == -1))
                    rt->f27 |= 0x40;
            }
        }
    }
}
