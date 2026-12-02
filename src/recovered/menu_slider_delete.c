#include "sf3/recovered.h"

extern uint32_t menuDisplay;
extern void menuDeletePrimitive(uint32_t display, uint8_t *item);

void iMenuDeleteSlider(uint8_t *widget)
{
    uint32_t display = menuDisplay;
    uint8_t *item;
    if (*(uint32_t *)(widget + 0)) {
        menuDeletePrimitive(display, widget);
    }
    item = widget + 0x18;
    if (*(uint32_t *)item) {
        menuDeletePrimitive(display, item);
    }
    item = widget + 0x30;
    if (*(uint32_t *)item) {
        menuDeletePrimitive(display, item);
    }
    item = widget + 0x50;
    if (*(uint32_t *)item) {
        menuDeletePrimitive(display, item);
    }
}
