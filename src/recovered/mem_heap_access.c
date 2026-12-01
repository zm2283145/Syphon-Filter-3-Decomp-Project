#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk_current;

void EGSMemSetHeap(SfAddress address)
{
    sf3_static_chunk_current = address;
    __asm__ volatile ("" : : : "memory");
}

SfAddress EGSMemGetHeap(void)
{
    return sf3_static_chunk_current;
}
