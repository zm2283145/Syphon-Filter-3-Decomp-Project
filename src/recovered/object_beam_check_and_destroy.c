#include "sf3/recovered.h"

/* ObjectBeamRemoveLensFlare / ObjectBeamCheckAndDestroy: names from the SF2 prototype SYPHON.MAP
 * (positional, after ObjectBeamGetLensFlareSourceObject). Callee names marked guess are guesses. */
typedef struct { uint8_t pad42[42]; uint8_t kind; uint8_t pad43[29]; int16_t link; int16_t pad74; } BeamObjectInfo;

extern uint8_t *ObjectBeamGetLensFlareSourceObject(uint8_t *gobj);
extern void iObjectBeamSetLensFlare(void *frame, int a, int b, int c, int d); /* guess: 0x80042A90 */
extern void ObjectBeamLightHide(uint8_t *gobj);                               /* guess: 0x80047F4C */
extern void EGSDisplayDeleteAnim(void *camera, void *anim);
extern uint8_t gCameraArray[];

void ObjectBeamRemoveLensFlare(uint8_t *gobj)
{
    uint8_t *source = ObjectBeamGetLensFlareSourceObject(gobj);

    if (source != NULL) {
        void *frame = *(void **)(*(uint8_t **)(source + 8) + 12);
        iObjectBeamSetLensFlare(frame, 0, 0, 0, 0);
    }
}

void ObjectBeamCheckAndDestroy(uint8_t *gobj)
{
    extern BeamObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    int link = gameObjectsInfo_l[*(int16_t *)(gobj + 2)].link;
    uint8_t *beam;

    if (link == -1)
        return;
    if (gameObjectsInfo_l[link].kind != 9)
        return;
    beam = gGobjArray_l[link];
    *(int16_t *)(*(uint8_t **)(beam + 24) + 8) = -1;
    beam[39] |= 2;
    EGSDisplayDeleteAnim(gCameraArray, *(void **)(beam + 8));
    if (beam[0] & 0x40) {
        if (beam[0] & 2)
            ObjectBeamLightHide(beam);
        ObjectBeamRemoveLensFlare(beam);
    }
}
