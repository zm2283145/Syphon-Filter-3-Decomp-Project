/* Localized PAL version of src/recovered/interface_countdown_reset.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceCountdownReset: name by position from the SF2 prototype SYPHON.MAP (same 144-byte size).
 * NULL interface resets both players; a negative time aborts the countdown. Field offset is a guess. */
#include <stdint.h>
#include <stddef.h>
extern uint8_t *gInterface[];
extern void InterfaceCountdownAbort(uint8_t *iface);

void InterfaceCountdownReset(uint8_t *iface, int32_t time)
{
    int i;

    if (iface == NULL) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != NULL)
                InterfaceCountdownReset(gInterface[i], time);
        }
    } else if (time < 0) {
        InterfaceCountdownAbort(iface);
    } else {
        *(int32_t *)(iface + (3148 + PAL_HUD_SHIFT)) = time;
    }
}
