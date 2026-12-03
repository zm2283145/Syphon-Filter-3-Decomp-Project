#include "sf3/script.h"

void CASRequestAction(uint16_t index, uint32_t action);

void ssNpcBeating(uint16_t index)
{
    CASRequestAction(index, 1);
}
