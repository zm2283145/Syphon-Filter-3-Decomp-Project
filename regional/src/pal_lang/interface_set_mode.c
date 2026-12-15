/* Localized PAL version of src/recovered/interface_set_mode.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>

/* InterfaceSetMode: SF2 prototype SYPHON.MAP name. With no interface it sets the mode on every
 * active interface (the second one only follows modes 0-1 and 11-12, otherwise it is reset to 0)
 * and returns the first one's previous mode. Returns the previous mode (recovered.h declares it
 * void; callers ignore the result, so this file carries its own declarations). */
extern uint32_t gInterface[];

uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode)
{
    uint32_t old;
    int i;

    if (iface == 0) {
        old = *(uint32_t *)(gInterface[0] + 100);
        for (i = 0; i < 2; i++) {
            if (gInterface[i]) {
                if (i == 0 || mode < 2 || mode - 11 < 2)
                    InterfaceSetMode(gInterface[i], mode);
                else
                    InterfaceSetMode(gInterface[i], 0);
            }
        }
    } else {
        if (mode != *(uint32_t *)(iface + 100)) {
            old = *(uint32_t *)(iface + 100);
            *(int32_t *)(iface + 108) = 1;
            *(int32_t *)(iface + 104) = 14;
            *(uint32_t *)(iface + 100) = mode;
            *(int32_t *)(iface + (704 + PAL_HUD_SHIFT)) = -1;
        } else {
            old = mode;
        }
    }
    return old;
}
