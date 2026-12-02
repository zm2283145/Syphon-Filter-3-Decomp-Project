#include "sf3/recovered.h"

extern SfAddress menuPointerTable_8014FF60[];
extern void MenuCallee_801480DC(SfAddress value);

void MenuFunction_01634(int32_t index)
{
    MenuCallee_801480DC(menuPointerTable_8014FF60[index]);
}
