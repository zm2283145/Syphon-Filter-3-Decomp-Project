#include "sf3/recovered.h"

int32_t MenuFunction_00898(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    int32_t y = values.word[1];
    if (y < -150)
        return 1;
    if (y < 530)
        return 2;
    if (y < 1100)
        return 3;
    return 4;
}
