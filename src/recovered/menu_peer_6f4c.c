#include "sf3/recovered.h"

extern void MenuCallee_801481E0(void *field, uint32_t a,
                                uint32_t b, uint32_t c);

void MenuFunction_06F4C(uint8_t *object)
{
    MenuCallee_801481E0(object + 0x49, 0, 0, 0);
}
