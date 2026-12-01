#include "sf3/recovered.h"

extern SfAddress sf3_list_cache;
extern uint16_t sf3_list_count;

void EGSListRemove(SfAddress *list, SfListNode *node)
{
    SfAddress address;
    SfAddress previous;
    SfAddress next;
    SfListNode *cache;
    if (!node || !*list)
        return;
    address = (SfAddress)(uintptr_t)node;
    if ((address >> 24) != 0x80 || (address & 0x00ffffffu) < 0x10000u ||
        address > 0x801ff000u || (address & 3))
        return;
    next = node->next;
    if (!EGSListFind(list, node, 0))
        return;
    previous = node->unknown_04;
    if (previous)
        ((SfListNode *)(uintptr_t)previous)->next = node->next;
    else
        *list = next;
    if (next)
        ((SfListNode *)(uintptr_t)next)->unknown_04 = node->unknown_04;
    cache = (SfListNode *)(uintptr_t)sf3_list_cache;
    sf3_list_cache = (SfAddress)(uintptr_t)node;
    cache->unknown_04 = (SfAddress)(uintptr_t)node;
    node->unknown_04 = 0;
    node->next = (SfAddress)(uintptr_t)cache;
    --sf3_list_count;
}
