#include "sf3/recovered.h"

// SYM TitleCallee_80151AF4=0x80151AF4
// SYM TitleCallee_801525B8=0x801525B8
// SYM TitleCallee_80152408=0x80152408
// SYM titleWindow_8015E8E8=0x8015E8E8
// SYM titleData_80152144=0x80152144
extern void TitleCallee_80151AF4(int32_t value);
extern int32_t TitleCallee_801525B8(void);
extern void TitleCallee_80152408(SfAddress window, int32_t a, int32_t b, void *c);
extern SfAddress titleWindow_8015E8E8;
extern uint8_t titleData_80152144[];

void TitleFunction_01D94(void)
{
    TitleCallee_80151AF4(5);
    if (TitleCallee_801525B8())
        TitleCallee_80152408(titleWindow_8015E8E8, 1, 1, titleData_80152144);
}
