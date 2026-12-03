#include "sf3/recovered.h"

/* gCameraArray is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t gCameraArray[];

void EGSDisplayDeleteAnim(void *camera, SfAddress anim);
void NPCDeactivate(uint32_t index);

void NPCDeactivateImmediate(uint32_t index)
{
    EGSDisplayDeleteAnim(gCameraArray, *(SfAddress *)(uintptr_t)(gGobjArray[index] + 8u));
    NPCDeactivate(index);
}
