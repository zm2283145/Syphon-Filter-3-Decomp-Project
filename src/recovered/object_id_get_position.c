#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_idget_position.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void ObjectIDGetPosition(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitPosition(short, int *);
    int *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(int **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[5];
        out[1] = f[6];
        out[2] = f[7];
        out[1] = -out[1];
    } else {
        objIDGetInitPosition(id, out);
    }
}
