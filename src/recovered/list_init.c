#include "sf3/recovered.h"

extern uint16_t sf3_list_count;
extern SfAddress sf3_list_cache;
extern SfListNode sf3_list_pool[910];

void EGSListInit(void)
{
    int32_t index;
    sf3_list_count = 0;
    for (index = 0; index < 910; ++index) {
        if (index < 909)
            sf3_list_pool[index].next =
                (SfAddress)(uintptr_t)&sf3_list_pool[index + 1];
        else
            sf3_list_pool[index].next = 0;
        /* Offset 4 is the previous link in this pool. */
        if (index)
            sf3_list_pool[index].unknown_04 =
                (SfAddress)(uintptr_t)&sf3_list_pool[index - 1];
        else
            sf3_list_pool[index].unknown_04 = 0;
        sf3_list_pool[index].value = 0xbadbadffu;
    }
    sf3_list_cache = (SfAddress)(uintptr_t)sf3_list_pool;
    __asm__ volatile ("" : : : "memory");
}
