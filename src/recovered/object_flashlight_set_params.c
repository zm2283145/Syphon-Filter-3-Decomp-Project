/* ObjectBeamSetFlashlightParams: SYPHON.MAP name (SF2 0x8004559C; byte-identical to the SF2 integrator's matched source).
 * Renamed from the guess ObjectFlashlightSetParams (main-a round 13). Sets the object's flashlight to the 'on' (220, 13) or 'off' (200, 14) parameters.
 * gameObjectsInfo records are 76 bytes; the light pointer at +36 is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad[36]; void **light; uint8_t pad2[36]; } GameObjectInfo; /* 76 bytes */
extern GameObjectInfo *gameObjectsInfo;
extern void EGSDisplayFlashlightParams(void *light, int a, int b, int c);

void ObjectBeamSetFlashlightParams(int16_t *obj, int on)
{
    if (on == 1)
        EGSDisplayFlashlightParams(*gameObjectsInfo[obj[1]].light, 220, 13, 3);
    else
        EGSDisplayFlashlightParams(*gameObjectsInfo[obj[1]].light, 200, 14, 3);
}

