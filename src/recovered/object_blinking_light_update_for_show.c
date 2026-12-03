/* ObjectBlinkingLightUpdateForShow: name from the SF2 prototype SYPHON.MAP. A blinking light whose object is
 * flagged (+0 bit 0x20) or whose model counter (+24 -> +8) ran out is destroyed through DamageDestroyImmediately
 * (credited to player 1) unless it is marked persistent (bit 0x01); otherwise it is switched on again
 * (ObjectSetLightState - callee name is a GUESS by position) and marked shown (bit 0x40). */
#include <stdint.h>

extern uint8_t *gPlayerInfo[];
extern void ObjectSetLightState(uint8_t *obj, int state);
extern void DamageDestroyImmediately(int16_t by, int16_t id);

void ObjectBlinkingLightUpdateForShow(uint8_t *obj)
{
    if ((!(obj[0] & 0x20) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0) || (obj[0] & 1)) {
        obj[39] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        DamageDestroyImmediately(*(int16_t *)(gPlayerInfo[0] + 2), *(int16_t *)(obj + 2));
    }
}