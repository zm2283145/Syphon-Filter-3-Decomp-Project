#include "sf3/recovered.h"

extern int32_t titleLevelStartState;
extern void titleBeginLevel(int32_t level);

void iStartFirstLevel(int32_t should_start)
{
    if (should_start != 0) {
        titleLevelStartState = 0;
        titleBeginLevel(11);
    }
}
