/* ObjectUpdateAmbientObjectSetting: names from the SF2 prototype SYPHON.MAP (0x80046F00); GameObjectInfo field names are guesses. */
#include <stdint.h>

typedef struct {
    uint8_t pad0[36];
    uint8_t flags;
    uint8_t pad1[5];
    uint8_t type;
    uint8_t pad2[31];
    short setting;
    uint8_t pad3[0];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern int gLevelGameObjCount;

#define OBJECT_INFO(index) ({ int16_t _i = (index); &gameObjectsInfo[_i]; })

void ObjectUpdateAmbientObjectSetting(int index, int type)
{
    int i;
    int setting = gameObjectsInfo[index].setting;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo[i].type) {
            GameObjectInfo *obj = OBJECT_INFO(i);

            if (setting == gameObjectsInfo[i].setting) {
                obj->flags |= 0x20;
            } else {
                obj->flags &= ~0x20;
            }
        }
    }
}




