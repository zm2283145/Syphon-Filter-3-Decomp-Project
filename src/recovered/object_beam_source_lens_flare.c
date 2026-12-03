#include "sf3/recovered.h"

/* Name from the SF2 prototype SYPHON.MAP; game object records are 76 bytes
 * with the class byte at +0x2a (authored view). Classes 36, 58, 59 and 65
 * can carry a lens flare. */
extern uint8_t *gameObjectsInfoAbs[]; /* alias of gameObjectsInfo */

uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source)
{
    uint8_t result = 0;
    uint32_t kind = *((uint32_t)(source * 76) + gameObjectsInfoAbs[0] + 0x2a);
    if (kind == 65 || kind == 58 || kind == 59 || kind == 36)
        result = 1;
    return result;
}