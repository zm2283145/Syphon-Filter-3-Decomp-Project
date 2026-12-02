#include "sf3/recovered.h"

extern uint32_t menuWord_8014F6C0;
extern void MenuCallee_801492B4(uint32_t value);

void MenuFunction_01BCC(void)
{
    MenuCallee_801492B4(menuWord_8014F6C0 + 1);
}
