#include "sf3/recovered.h"

extern void MenuCallee_8014EBEC(void);
extern void MenuCallee_800907A4(void);
extern void MenuCallee_80062D10(uint32_t a, uint32_t b);
extern void MenuCallee_8002E3B8(void);

void MenuFunction_01494(int32_t enabled)
{
    if (enabled) {
        MenuCallee_8014EBEC();
        MenuCallee_800907A4();
        MenuCallee_80062D10(0, 0);
        MenuCallee_8002E3B8();
    }
}
