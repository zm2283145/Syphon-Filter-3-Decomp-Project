#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A770C); names from the SF2 SYPHON.MAP. */

int16_t *iTextWindowRect(SfTextWindowView *window)
{
    /* sf_text_window_rect: authored name for the function-static RECT that the MAP lists as "rect.448". */
    extern int16_t sf_text_window_rect[4];
    extern int16_t *iTextStringRect(uint8_t *string, int32_t all);
    SfListNode *node = (SfListNode *)(uintptr_t)window->strings;
    int16_t *rect;
    uint8_t *first = (uint8_t *)(uintptr_t)node->value;
    if (node) {
        rect = iTextStringRect(first, 1);
        sf_text_window_rect[0] = rect[0];
        sf_text_window_rect[1] = rect[1];
        sf_text_window_rect[2] = rect[2];
        sf_text_window_rect[3] = rect[3];
        while ((node = (SfListNode *)(uintptr_t)node->next) != 0) {
            rect = iTextStringRect((uint8_t *)(uintptr_t)node->value, 1);
            if (rect[0] < sf_text_window_rect[0]) {
                sf_text_window_rect[2] += sf_text_window_rect[0] - rect[0];
                sf_text_window_rect[0] = rect[0];
            }
            if (rect[1] < sf_text_window_rect[1]) {
                sf_text_window_rect[3] += sf_text_window_rect[1] - rect[1];
                sf_text_window_rect[1] = rect[1];
            }
            if (rect[0] + rect[2] > sf_text_window_rect[0] + sf_text_window_rect[2]) {
                sf_text_window_rect[2] = rect[0] + rect[2] - sf_text_window_rect[0];
            }
            if (rect[1] + rect[3] > sf_text_window_rect[1] + sf_text_window_rect[3]) {
                sf_text_window_rect[3] = rect[1] + rect[3] - sf_text_window_rect[1];
            }
        }
        sf_text_window_rect[0] -= 3;
        sf_text_window_rect[1] -= 2;
        sf_text_window_rect[2] += 7;
        sf_text_window_rect[3] += 4;
    } else {
        sf_text_window_rect[3] = 0;
        sf_text_window_rect[2] = 0;
        sf_text_window_rect[1] = 0;
        sf_text_window_rect[0] = 0;
    }
    return sf_text_window_rect;
}
