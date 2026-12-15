/* SF3 INIT +0x89C4: ported from SF2 src/recovered/overlay_sweep_round8.c (PICKUPObjInit) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8012F624->D_80132B70, D_80158BA4->D_8015EC18, InitCallee_8015BB50->InitCallee_80161B70, func_8015E4E8->func_80164624, func_80160E64->func_80166EAC, func_80160F74->sf_func_80160F74. */
#include "sf2/recovered.h"

/* PICKUPObjInit: January SYPHON.MAP name. Sets object type 0xA, resolves the pickup data ids, and either initialises
 * the model or creates the weapon crate model by name. */
void PICKUPObjInit(uint8_t *obj, int32_t kind, int32_t subtype) {
    extern uint8_t *gameObjectsModelInfo;
    struct Gobj;
    struct InitObject5CAC;
    extern void func_80166EAC(struct Gobj *);
    extern void InitCallee_80161B70(int16_t, uint32_t);
    extern void func_80164624(struct InitObject5CAC *, int32_t);
    extern void sf_func_80160F74(int16_t id, char *name);
    extern uint8_t D_80132B70[][0x24];
    extern char D_8015EC18[];
    int16_t bit6;
    int16_t dataId;
    (void)subtype;
    bit6 = 0;
    dataId = 0;
    obj[0x26] = 0xA;
    if (*(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) != 0) {
        if (kind != 0x49) {
            func_80166EAC((struct Gobj *)obj);
            PickupSetDataIDs(obj[1], (uint16_t *)&bit6, (uint16_t *)&dataId);
        }
        *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) = 0;
    }
    if (kind != 0x47) {
        if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
            InitCallee_80161B70(*(int16_t *)(obj + 2), 0);
            (*(uint8_t **)(obj + 8))[9] = 0x40;
            func_80164624((struct InitObject5CAC *)obj, 0x60);
            if (kind == 0x49) {
                (*(uint8_t **)(obj + 8))[0xB] |= 0x40;
            }
        }
    } else {
        sf_func_80160F74(*(int16_t *)(obj + 2), dataId != 0 ? *(char **)D_80132B70[dataId] : D_8015EC18);
        if (bit6 == 1) {
            *(int16_t *)(*(uint8_t **)(obj + 8) + 0x16) = 0x40;
        }
    }
    obj[0] &= 0xDB;
    *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
}
