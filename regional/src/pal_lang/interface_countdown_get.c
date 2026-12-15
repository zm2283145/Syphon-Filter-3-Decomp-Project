/* Localized PAL version of src/recovered/interface_countdown_get.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceCountdownGet: name by position from the SF2 prototype SYPHON.MAP; field names are guesses. */
#include <stdint.h>

int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + (3148 + PAL_HUD_SHIFT));
    *seconds = *(int32_t *)(iface + (3152 + PAL_HUD_SHIFT));
    return *(int32_t *)(iface + (3160 + PAL_HUD_SHIFT));
}
