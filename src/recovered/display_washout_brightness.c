#include "sf3/recovered.h"

void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness)
{
    display[0x13c] = brightness;
}
