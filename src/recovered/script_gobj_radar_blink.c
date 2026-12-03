#include "sf3/script.h"

/* SF3 version of the SF2 prototype ssGobjRadarBlink (SF2 calls
 * ObjectSetBlinkingRadar); the 0x800453F8 callee name is a guess. */
void ObjectSetBlinkingRadarOn(uint16_t index);
void ObjectSetBlinkingRadar(uint16_t index);

void ssGobjRadarBlink(uint16_t index, uint32_t on)
{
    if (on) {
        ObjectSetBlinkingRadarOn(index);
    } else {
        ObjectSetBlinkingRadar(index);
    }
}
