#include "sf3/script.h"

void CASRequestAction(uint32_t index, uint32_t value);

void ssNpcCASAction(uint16_t index, uint32_t value)
{
    CASRequestAction(index, value);
}
