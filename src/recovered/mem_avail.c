#include "sf3/recovered.h"

extern uint32_t sf3_static_chunk;
extern uint32_t sf3_static_chunk_current;

uint32_t EGSMemAvail(void)
{
    return sf3_static_chunk_current - sf3_static_chunk;
}
