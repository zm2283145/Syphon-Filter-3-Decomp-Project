/* Localized PAL version of src/recovered/interface_start_countdown.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceStartCountdown: name from the SF2 prototype SYPHON.MAP. Starts the countdown display (+2952) of the given
 * interface, or of both gInterface entries when iface is NULL, through iInterfaceCountdownSetup (name is a GUESS). */
#include <stdint.h>

extern uint8_t *gInterface[];
extern void iInterfaceCountdownSetup(uint8_t *iface, uint8_t *countdown, int16_t x, int16_t y, int32_t time);

void InterfaceStartCountdown(uint8_t *iface, int32_t x, int32_t y, int32_t time)
{
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            uint8_t *it = gInterface[i];
            if (it != 0) {
                iInterfaceCountdownSetup(it, it + (2952 + PAL_HUD_SHIFT), x, y, time);
            }
        }
    } else {
        iInterfaceCountdownSetup(iface, iface + (2952 + PAL_HUD_SHIFT), x, y, time);
    }
}
