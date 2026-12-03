/* ObjectRadarAdd / ObjectRadarRemove: names from the SF2 prototype SYPHON.MAP.
 * gPlayerInfo +240 holds the interface (radar) handle passed to the radar
 * helpers (SF2: +216); field meaning is a guess. */
#include <stdint.h>

extern uint8_t gMultiPlayerFlag;
extern uint8_t gPlayerInfo[];
extern void InterfaceRadarAddGobj(void *interface, int id);
extern void InterfaceRadarRemoveGobj(void *interface, int id);

void ObjectRadarAdd(int id)
{
    if (!gMultiPlayerFlag) {
        InterfaceRadarAddGobj(*(void **)(gPlayerInfo + 240), id);
    }
}

void ObjectRadarRemove(int id)
{
    if (!gMultiPlayerFlag) {
        InterfaceRadarRemoveGobj(*(void **)(gPlayerInfo + 240), id);
    }
}

