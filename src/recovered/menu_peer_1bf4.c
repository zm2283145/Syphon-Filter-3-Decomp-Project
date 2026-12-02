#include "sf3/recovered.h"

extern uint32_t menuWord_8012238C;
extern void MenuCallee_8014EBEC(void);
extern void MenuCallee_800137C8(void *callback, uint32_t a, uint32_t b);
extern void MenuCallback_8002E24C(void);

void MenuFunction_01BF4(void)
{
    menuWord_8012238C = 1;
    MenuCallee_8014EBEC();
    MenuCallee_800137C8((void *)MenuCallback_8002E24C, 1, 1);
}
