#include "sf3/recovered.h"

uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet)
{
    SfTextWindowView *window = sf3_text_window_for_index(index);
    uint8_t *previous = 0;
    if (window) {
        previous = (uint8_t *)(uintptr_t)window->background;
        window->background = (SfAddress)(uintptr_t)packet;
        window->flags |= 0x24;
        if (*(uint32_t *)packet == 0) {
            EGSDisplayBuildPoly4F(packet, 0, 0, 0, 0, 0);
            *(uint16_t *)(packet + 4) = 7;
        }
    }
    return previous;
}
