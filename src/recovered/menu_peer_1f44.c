#include "sf3/recovered.h"

extern SfAddress menuState_1F44;
extern int32_t MenuCallee_1F44(SfAddress state, int32_t previous);

int32_t MenuFunction_01F44(int32_t count)
{
    int32_t previous = 0;
    SfAddress state = menuState_1F44;
    while (count-- >= 0)
        previous = MenuCallee_1F44(state, previous);
    return previous;
}
