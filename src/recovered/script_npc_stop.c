#include "sf3/script.h"

void ssNpcStop(int16_t index)
{
    SfNpcAiFlagsView *ai = SS_NPC_AI(index);

    ai->stopped = 1;
    ai->moving = 0;
}
