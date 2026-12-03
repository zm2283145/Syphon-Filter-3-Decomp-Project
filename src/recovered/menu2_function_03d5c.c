#include "sf3/recovered.h"

// SYM MenuCallee_8008FFC4=0x8008FFC4
// SYM MenuCallee_800908E4=0x800908E4
// SYM MenuCallee_80090028=0x80090028
// SYM MenuCallee_8008FCD8=0x8008FCD8
// SYM MenuCallee_80090408=0x80090408
extern void MenuCallee_8008FFC4(int32_t a);
extern void MenuCallee_800908E4(int32_t a);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_8008FCD8(int32_t a, int32_t b);
extern void MenuCallee_80090408(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);

void MenuFunction_03D5C(void)
{
    MenuCallee_8008FFC4(0);
    MenuCallee_800908E4(2);
    if (!MenuCallee_80090028()) {
        MenuCallee_8008FCD8(1, 27);
        MenuCallee_80090408(0, 0, 0, 0, 80);
    }
}
