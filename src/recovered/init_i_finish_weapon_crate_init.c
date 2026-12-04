/* SF3 retail BIN/INIT.OVL +0x87FC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iFinishWeaponCrateInit(uint8_t *object, int32_t kind)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void EGSAnimShowDetailDef(SfAddress anim);
    int16_t first;
    int16_t second;
    int32_t model;
    if (kind != 71) {
        UseObjectTeleportCameraSetup(object);
    } else {
        *(int32_t *)(object + 4) = -1;
    }
    PickupSetDataIDs(object[1], (uint16_t *)&first, (uint16_t *)&second);
    if (second == 0) {
        if (first != 0) {
            return;
        }
        object[0] |= 0x20;
        model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76);
        if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0
            && (((uint8_t *)(uintptr_t)*(SfAddress *)(object + 8))[10] & 8)) {
            EGSAnimShowDetailDef(*(SfAddress *)(object + 8));
        }
    } else if (first != 0) {
        object[1] &= ~0x40;
    }
}
