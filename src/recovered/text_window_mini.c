#include "sf3/recovered.h"

void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (window) {
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
    }
}
