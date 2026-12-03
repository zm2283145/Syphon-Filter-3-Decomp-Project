#include "sf3/recovered.h"

extern void TitleCallee_80151AF4(int32_t value);

void iTitleSetModeIfTrue(int32_t enabled)
{
    if (enabled)
        TitleCallee_80151AF4(7);
}
