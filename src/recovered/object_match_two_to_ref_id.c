/* ObjectMatchTwoToRefID: names from the SF2 prototype SYPHON.MAP (0x800449CC). */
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

int ObjectMatchTwoToRefID(int refID, int type, int *first, int *second, unsigned char reset)
{
    int i;

    if (reset) {
        *first = -1;
    }
    *second = -1;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo[i].type && gameObjectsInfo[i].refID == refID) {
            if (OBJECT_GOBJ_INACTIVE(i) || gGobjArray[i][38] != 4) {
                if (*first == -1) {
                    *first = i;
                } else if (*first != i) {
                    *second = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}

