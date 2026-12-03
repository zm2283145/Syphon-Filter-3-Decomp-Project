#include "sf3/recovered.h"

/* DamageTerrain: SYPHON.MAP name by position (between iDamageTerrain and DamageShowTerrainBulletHole) with the same SF2 references. */

/* DamageTerrain: SYPHON.MAP name by position (between iDamageTerrain and DamageShowTerrainBulletHole) with the same
 * SF2 references (gGobjArray, gPlayerInfo / player 2 gobj, gameObjectsInfo, iDamageHandleCrossbowEffect, iDamageTerrain):
 * picks the attacker's weapon type and forwards the hit to iDamageTerrain. */
typedef struct SfDamageObjectInfo {
    uint8_t pad_00[36];
    uint16_t flags_24;
    uint8_t pad_26[4];
    uint8_t kind_2a;
    uint8_t pad_2b[33];
} SfDamageObjectInfo;

extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern SfDamageObjectInfo *gameObjectsInfo_far;
extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);

void DamageTerrain(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[index];
    int32_t type;

    if (gobj == gPlayerInfo || gobj == gPlayer2Gobj[0]) {
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    } else {
        type = gameObjectsInfo_far[*(int16_t *)(gobj + 2)].flags_24 & 0x3F;
    }
    if (gameObjectsInfo_far[index].kind_2a == 24) {
        type = gobj[0];
    }
    iDamageHandleCrossbowEffect(0, type, &effect);
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}