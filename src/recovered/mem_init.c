#include "sf3/recovered.h"

extern uint8_t sf3_heap_origin[];
extern SfAddress sf3_end_of_memory;
extern SfAddress sf3_static_chunk;
extern SfAddress sf3_static_chunk_current;
extern SfAddress sf3_static_chunk_end;

void EGSMemInit(SfAddress top)
{
    register SfAddress span __asm__("$2") = top;
    register SfAddress base __asm__("$3") =
        (SfAddress)(uintptr_t)sf3_heap_origin;
    sf3_end_of_memory = span;
    /* Retain the observed span arithmetic between the state stores. */
    __asm__ volatile ("" : "=r"(span) : "0"(span) : "memory");
    span -= base;
    sf3_static_chunk = base;
    __asm__ volatile ("" : "=r"(base) : "0"(base), "r"(span) : "memory");
    base = span + base;
    sf3_static_chunk_current = base;
    sf3_static_chunk_end = base;
}
