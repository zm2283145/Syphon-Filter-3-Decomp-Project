#include "sf3/recovered.h"

extern int32_t sf3_xa_queue_word;

int32_t SysSoundIsXAQueued(void)
{
    return sf3_xa_queue_word == -3;
}
