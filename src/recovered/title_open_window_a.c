#include "sf3/recovered.h"

extern SfAddress titleWindow_8015E91C;
extern void TitleCallee_80152408(SfAddress window, int32_t a, int32_t b, int32_t c);

void iTitleOpenWindowA(void)
{
    TitleCallee_80152408(titleWindow_8015E91C, 1, 0, 0);
}
