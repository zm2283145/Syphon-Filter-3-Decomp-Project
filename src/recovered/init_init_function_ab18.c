/* SF3 retail BIN/INIT.OVL +0xAB18. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void InitNative_80027AB8(int32_t first, int32_t second, int32_t *out_a, int32_t *out_b);
extern void InitNative_800277AC(int32_t *object, int32_t second, int32_t third);

void InitFunction_AB18(int32_t *object, int32_t second, int32_t third)
{
    int32_t a;
    int32_t b;
    InitNative_80027AB8(*object, second, &a, &b);
    InitNative_800277AC(object, second, third);
}
