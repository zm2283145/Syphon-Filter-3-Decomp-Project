#include "sf3/recovered.h"

int32_t MenuFunction_0070C(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[0] > 6000 && (int32_t)values.word[1] < 1600) {
        return 2;
    }
    return 1;
}