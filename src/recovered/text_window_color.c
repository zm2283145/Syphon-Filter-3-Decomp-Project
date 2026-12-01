#include "sf3/recovered.h"

void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    if (window) {
        window->color[0] = (uint8_t)color0;
        window->color[1] = (uint8_t)color1;
        window->color[2] = (uint8_t)color2;
    }
}
