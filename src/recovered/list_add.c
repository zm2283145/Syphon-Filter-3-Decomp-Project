#include "sf3/recovered.h"

extern SfAddress sf3_list_cache;
extern uint16_t sf3_list_count;

SfAddress EGSListAdd(SfAddress *list, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)sf3_list_cache;
    if (node) {
        sf3_list_cache = node->next;
        ((SfListNode *)(uintptr_t)sf3_list_cache)->unknown_04 = 0;
        node->value = value;
        node->next = *list;
        node->unknown_04 = 0;
        if (*list)
            ((SfListNode *)(uintptr_t)*list)->unknown_04 =
                (SfAddress)(uintptr_t)node;
        *list = (SfAddress)(uintptr_t)node;
        ++sf3_list_count;
        return *list;
    }
    return 0;
}

SfAddress EGSListAddToEnd(SfAddress *list, SfListNode *end, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)sf3_list_cache;
    if (node) {
        sf3_list_cache = node->next;
        ((SfListNode *)(uintptr_t)sf3_list_cache)->unknown_04 = 0;
        node->value = value;
        node->next = 0;
        node->unknown_04 = 0;
        if (!*list) {
            *list = (SfAddress)(uintptr_t)node;
        } else {
            if (!end) {
                end = (SfListNode *)(uintptr_t)*list;
                while (end->next)
                    end = (SfListNode *)(uintptr_t)end->next;
            }
            end->next = (SfAddress)(uintptr_t)node;
            node->unknown_04 = (SfAddress)(uintptr_t)end;
        }
        ++sf3_list_count;
        return *list;
    }
    return 0;
}
