#include "sf3/recovered.h"

extern void MenuCallee_14D4_A(void);
extern void MenuCallee_14D4_B(void);
extern void MenuCallee_14D4_C(uint32_t a, uint32_t b);
extern void MenuCallee_14D4_D(void);
extern void MenuCallee_14D4_E(void);
extern void MenuCallee_14D4_F(int32_t id, uint32_t a, uint32_t b);
extern int16_t menuId_14D4;

void MenuFunction_014D4(int32_t enabled)
{
    if (enabled) {
        MenuCallee_14D4_A();
        MenuCallee_14D4_B();
        MenuCallee_14D4_C(0, 0);
        MenuCallee_14D4_D();
        MenuCallee_14D4_E();
        MenuCallee_14D4_F(menuId_14D4, 1, 1);
    }
}
