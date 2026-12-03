#include "sf3/recovered.h"

int32_t MenuFunction_00BA4(void)
{
    extern SfAddress menuState_8012D79C;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012D79C;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((int32_t)values.word[2] > -5000) {
        return 2;
    }
    return 1;
}
