#include "sf3/recovered.h"

extern void MenuCallee_8008FFC4(uint32_t mode);
extern void MenuCallee_8008FCD8(uint32_t mode, uint32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_800907A4(void);

void MenuFunction_03A6C(void)
{
    MenuCallee_8008FFC4(0);
    MenuCallee_8008FCD8(1, 27);
    if (MenuCallee_80090028())
        MenuCallee_800907A4();
}
