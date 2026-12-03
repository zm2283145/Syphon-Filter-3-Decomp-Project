#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/damage_wrappers.c, SF2 retail 0x8008BA18); names from the SF2 SYPHON.MAP. */

void DamageDestroyImmediately(uint32_t attacker, int32_t index)
{
    extern void iDamageDestroyedGobjChecks(uint8_t *gobj, int32_t attacker);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    iDamageDestroyedGobjChecks(object, (int16_t)attacker);
    if (object[0x26] == 2 && *(SfAddress *)(object + 0x1C) == 0) {
        object[0x27] |= 2;
        return;
    }
    SysPostMessage(12, 5, attacker, index, 0, 0, 0, 0);
}
