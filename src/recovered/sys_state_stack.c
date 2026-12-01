#include "sf3/recovered.h"

void SysStatePush(uint32_t state)
{
    ++mSystemStateDepth;
    mSystemStateStack[mSystemStateDepth] = state;
    iSysStartState(state, 1);
}

void SysStatePop(void)
{
    --mSystemStateDepth;
    iSysStartState(mSystemStateStack[mSystemStateDepth], 0);
}
