#include "sf3/recovered.h"

extern void MenuCallee_80147E20(uint32_t value);
extern void MenuCallee_801479A8(uint32_t a, uint32_t b,
                                uint32_t c, uint32_t d);

void MenuFunction_01D20(void)
{
    MenuCallee_80147E20(13);
    MenuCallee_801479A8(0, 0, 0, 0);
}
