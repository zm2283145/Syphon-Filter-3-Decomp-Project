#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/damage_crossbow_effect.c, SF2 retail 0x80089444); names from the SF2 SYPHON.MAP. */

void iDamageHandleCrossbowEffect(uint8_t *gobj, int32_t type, int32_t *effect)
{
    if ((gobj == 0 || (gobj[0x26] != 4 && gobj[0x26] != 0xE)) && type == 0x1C) {
        int32_t e = *effect;
        if (e != 0xC && e != 0x10 && e != 3 && e != 0x13)
            *effect = 0xF;
    }
}
