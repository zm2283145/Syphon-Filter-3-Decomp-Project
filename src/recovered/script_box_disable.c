#include "sf3/recovered.h"

/* gbfHotboxOn is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint32_t *gbfHotboxOn;

void ssBoxDisable(uint16_t box)
{
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] &= ~mask;
}
