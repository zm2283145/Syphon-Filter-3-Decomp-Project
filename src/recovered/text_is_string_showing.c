#include "sf3/recovered.h"

/* SF2 SYPHON.MAP names this string-cache query. The low byte of an ID selects
 * the slot. Its upper bits must match the slot generation. */
#ifdef SF_PS1_MATCHING
#define TEXT_REGISTER(name) __asm__(name)
#else
#define TEXT_REGISTER(name)
#endif

uint32_t TextIsStringShowing(uint32_t id)
{
    register SfTextStringView *string;
    register uint32_t slotGeneration TEXT_REGISTER("$5");
    register uint32_t generationDifference TEXT_REGISTER("$2");
    register uint32_t glyphs;
    register uint32_t showing TEXT_REGISTER("$5");

    if (id == (uint32_t)-1)
        goto hidden;

    string = &mStringCache[id & 0xff];
    generationDifference = id >> 8;
    slotGeneration = string->unknown_15[0];
    glyphs = string->glyphs;
    generationDifference = slotGeneration ^ generationDifference;
    showing = generationDifference == 0;

    if (glyphs) {
#ifdef SF_PS1_MATCHING
        /* Preserve the retail byte-mask sequence after the glyph-pointer test. */
        __asm__("" : "=r"(showing) : "0"(showing));
#endif
        showing &= 1;
    } else {
        showing = 0;
    }

    if (string->deadline_08 != (uint32_t)-1) {
        if (string->deadline_08 < mNextUpdate)
            goto hidden;
        showing &= 1;
    }
    goto done;

hidden:
    showing = 0;
done:
    return showing;
}
