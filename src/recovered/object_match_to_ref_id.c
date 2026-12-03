/* ObjectMatchToRefID: names from the SF2 prototype SYPHON.MAP (0x800446E8). */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t pad0[42];
    uint8_t type;
    uint8_t pad1[5];
    int32_t refID;
    uint8_t pad2[24];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int gLevelGameObjCount;

#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray[_i]; \
    if (_g == NULL || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })

uint8_t *ObjectMatchToRefID(short refID, short type)
{
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo[i].type && gameObjectsInfo[i].refID == refID) {
            uint8_t *gobj = gGobjArray[i];

            if (gobj != NULL && gobj[38] != 4) {
                return gobj;
            }
        }
    }
    return gGobjArray[refID];
}

