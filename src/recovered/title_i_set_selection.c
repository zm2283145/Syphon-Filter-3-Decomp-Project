#include "sf3/recovered.h"

void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h)
{
    typedef struct { int16_t x, y, w, h; } SfRect16;
    extern SfRect16 mTitleSelection[6];
    SfRect16 *current = &mTitleSelection[index];
    SfRect16 *target = &mTitleSelection[index + 2];
    SfRect16 *step = &mTitleSelection[index + 4];
    ((int32_t *)target)[0] = ((x << 6) & 0xFFFF) | (y << 22);
    ((int32_t *)target)[1] = ((w << 6) & 0xFFFF) | (h << 22);
    step->x = (target->x - current->x) / 8;
    step->y = (target->y - current->y) / 8;
    step->w = (target->w - current->w) / 8;
    step->h = (target->h - current->h) / 8;
}
