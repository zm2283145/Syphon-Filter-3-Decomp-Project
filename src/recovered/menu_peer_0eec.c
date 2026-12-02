#include "sf3/recovered.h"

extern void MenuCallee_801479A8(int32_t left, int32_t top,
                                int32_t right, int32_t bottom);

void MenuFunction_00EEC(const int16_t *rect)
{
    MenuCallee_801479A8(rect[0] - 3, rect[1] - 4,
                        rect[2] + 6, rect[3] + 8);
}
