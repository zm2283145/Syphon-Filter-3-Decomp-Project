/* Localized PAL version of src/recovered/interface_radar_remove_gobj.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceRadarRemoveGobj: name from the SF2 prototype SYPHON.MAP. Clears the radar blip record (+4 object, +8)
 * that tracks the game object, on both gInterface entries when iface is NULL. */
#include <stdint.h>

extern uint8_t **gGobjArray;
extern uint8_t *gInterface[];

void InterfaceRadarRemoveGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + (744 + PAL_HUD_SHIFT);
    uint8_t *gobj = gGobjArray[id];
    uint8_t **p;
    int32_t off;
    int32_t i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceRadarRemoveGobj(gInterface[i], id);
            }
        }
        return;
    }
    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == gobj) {
            break;
        }
    }
    if (i < 12) {
        p[0] = 0;
        p[1] = 0;
    }
}
