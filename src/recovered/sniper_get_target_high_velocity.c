/* SniperGetTargetHighVelocity: name by position from the SF2 prototype SYPHON.MAP (same 152-byte size); layout guesses. */
#include <stdint.h>
extern uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *hit);

uint8_t *SniperGetTargetHighVelocity(uint8_t *sniper, int id)
{
    int32_t hit;
    uint8_t *target = SniperGetTarget(sniper, &hit);

    if (hit >= 0 && hit != id) {
        uint8_t *obj = *(uint8_t **)(sniper + 32);
        int i;
        for (i = 0; i < 4; i++) {
            int16_t v = ((int16_t *)(obj + 552))[i];
            if (v < 0) break;
            if (v == id) {
                target = obj + 564 + i * 16;
                break;
            }
        }
    }
    return target;
}

