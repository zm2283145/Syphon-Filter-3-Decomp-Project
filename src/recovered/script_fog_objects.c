#include "sf3/recovered.h"

/* gObjectFog is the SF2 prototype SYPHON.MAP name of the counterpart global.
 * ssFogTerrain shares this code address in the SF2 prototype map. */
extern uint32_t gObjectFog;

void ssFogObjects(uint16_t near, uint32_t far)
{
    gObjectFog = (far << 16) | near;
}
