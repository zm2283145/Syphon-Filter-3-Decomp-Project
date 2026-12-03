#include "sf3/script.h"

void ssNpcSetHeadShot(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->head_shot = enable;
}
