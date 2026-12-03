#include "sf3/script.h"

void CASRequestAction(int16_t index, uint32_t action);

void ssGabeForceWalk(uint16_t on)
{
    if (on) {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 129);
    } else {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 130);
    }
}
