#include "sf3/recovered.h"

/* gLevelGameObjCount is the SF2 prototype SYPHON.MAP name; game object
 * records are 76 bytes with the start position words at +0x18 (authored).
 * Here both globals are GP-relative. */
extern int32_t gLevelGameObjCount;
extern uint8_t *gameObjectsInfoNear;

int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t *position)
{
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uint32_t)(index * 76) + (uint32_t)gameObjectsInfoNear + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
    return 1;
}