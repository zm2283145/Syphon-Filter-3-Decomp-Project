/* Localized PAL version of src/recovered/interface_radar_add_gobj.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceRadarAddGobj: name from the SF2 prototype SYPHON.MAP. The radar (interface +744) holds 12 128-byte blip
 * records whose +4 is the tracked game object; the object is put in the record that already tracks it, else in the
 * first free one. Walks the records with a byte offset, as retail does. */
#include <stdint.h>

extern uint8_t **gGobjArray;

void InterfaceRadarAddGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + (744 + PAL_HUD_SHIFT);
    int32_t slot = -1;
    int32_t i;
    int32_t off;
    uint8_t **p;
    uint8_t *gobj = gGobjArray[id];

    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == 0) {
            if (slot < 0) {
                slot = i;
            }
        } else if (*p == gobj) {
            slot = i;
        }
    }
    if (slot >= 0) {
        p = (uint8_t **)(radar + (slot * 128 + 4));
        i = slot;
    }
    if (i < 12) {
        *p = gobj;
    }
}
