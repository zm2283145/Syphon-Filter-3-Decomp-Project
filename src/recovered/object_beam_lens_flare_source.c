#include "sf3/recovered.h"

/* Names from the SF2 prototype SYPHON.MAP; game object records are 76 bytes
 * with the lens-flare source index at +0x30 (authored view). gGobjArrayFar
 * aliases gGobjArray with an incomplete type (absolute addressing). */
extern SfAddress *gGobjArrayFar[];
extern uint8_t *gameObjectsInfoAbs[]; /* alias of gameObjectsInfo */
extern uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source);

SfAddress ObjectBeamGetLensFlareSourceObject(int16_t *beam)
{
    int32_t source = *(int32_t *)((uint32_t)(beam[1] * 76) + (uint32_t)gameObjectsInfoAbs[0] + 0x30);
    if (source == -1)
        return 0;
    if (!ObjectBeamSourceCanHaveLensFlare(source))
        return 0;
    return gGobjArrayFar[0][source];
}