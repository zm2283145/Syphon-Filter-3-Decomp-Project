#include "sf3/recovered.h"

/* Game object records are 76 bytes (authored view). gNightVisionGobjID is
 * the SF2 prototype SYPHON.MAP name of the selected night-vision object. */
typedef struct SfGameObjectFlags76 {
    uint8_t unknown_00[0x24];
    uint8_t flags_24;
    uint8_t unknown_25[0x27];
} SfGameObjectFlags76;

extern SfGameObjectFlags76 *gameObjectsInfoFlags;
extern int16_t gNightVisionGobjID;

uint32_t ObjectNightVisionGetState(void)
{
    int32_t id = gNightVisionGobjID;
    uint32_t state = 0;
    if (id != -1) {
        SfGameObjectFlags76 *info = &gameObjectsInfoFlags[id];
        state = info->flags_24 & 2;
    }
    return state;
}

void ObjectNightVisionSetState(uint8_t enable)
{
    int32_t id = gNightVisionGobjID;
    if (id != -1)
        SysPostMessage(enable ? 16 : 17, 5, id, id, 0, 0, 0, 0);
}