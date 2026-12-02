#include "sf3/recovered.h"

extern uint32_t movieUserFuncStatus;

int32_t UserFuncComplete(void)
{
    return movieUserFuncStatus >> 31;
}
