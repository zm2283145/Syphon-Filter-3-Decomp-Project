/* SF3 INIT +0x7ED4: ported from SF2 src/recovered/overlay_init_sweep.c (InitFunction_07F8C) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: InitCallee_8015BB50->InitCallee_80161B70. */
#include "sf2/recovered.h"

/* INIT offset 0x7F8C (no map name). Clears the object's type and state
 * words, sets its health word to 0x7FFF and negates five of its
 * gameObjectsInfo fields. */
void InitFunction_07F8C(uint8_t *gobj)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    int16_t index;

    index = *(int16_t *)(gobj + 2);
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + index * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_80161B70(index, 0);
        *(*(uint8_t **)(gobj + 8) + 8) |= 8;
    }
    gobj[0x26] = 0;
    *(int32_t *)(gobj + 0x10) = 0;
    gobj[0] &= 0xED;
    *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 6);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xA);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0xE);
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12) = -*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x12);
    *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C) = -*(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x1C);
}
