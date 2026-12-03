#include "sf3/recovered.h"

/* NPCActivateImmediate: SYPHON.MAP name by position (between NPCDeactivateImmediate and NPCDamagedByPC); same SF2 references (gGobjArray, gCameraArray, EGSDisplayAddAnim, NPCNumActive, NPCActivate at 0x80089434 by MAP order). */

/* gCameraArray / NPCNumActive are the SF2 prototype SYPHON.MAP counterpart names. */
extern uint8_t gCameraArray[];
extern uint8_t NPCNumActive;

void EGSDisplayAddAnim(void *camera, SfAddress anim);
int32_t NPCActivate(uint32_t index);

void NPCActivateImmediate(uint32_t index)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[index];

    if (NPCNumActive == 5) {
        return;
    }
    if (**(int32_t **)(gobj + 8) != 0) {
        return;
    }
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) < 0) {
        return;
    }
    if (NPCActivate(index)) {
        gobj[39] &= ~2;
        EGSDisplayAddAnim(gCameraArray, *(SfAddress *)(gobj + 8));
        {
            uint8_t *info = *(uint8_t **)(gobj + 8);

            NPCNumActive++;
            info[8] |= 0x10;
        }
    }
}