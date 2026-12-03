#include "sf3/script.h"

void ssNpcReport(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->report = enable;
}
