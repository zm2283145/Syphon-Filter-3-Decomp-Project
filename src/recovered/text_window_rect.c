#include "sf3/recovered.h"

uint32_t iTextWindowRect(SfTextWindowView *window);

uint32_t TextWindowRect(uint32_t index)
{
    SfTextWindowView *window;

    if (index >= 8) {
        window = NULL;
    } else {
        window = &mWindowList[index];
    }
    return iTextWindowRect(window);
}
