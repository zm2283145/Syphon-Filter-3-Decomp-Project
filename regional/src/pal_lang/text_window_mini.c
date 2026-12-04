#include "sf3/recovered.h"

/*
 * PAL French/German/Italian/Spanish builds: the mini (narrow-font) window mode
 * is not used with the localised fonts, so the setter always clears flag 0x10
 * and ignores its argument. US/PAL-E: src/recovered/text_window_mini.c.
 */
void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    (void)mini;
    if (window)
        window->flags &= ~0x10u;
}
