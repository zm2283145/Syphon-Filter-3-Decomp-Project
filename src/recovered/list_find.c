#include "sf3/recovered.h"

SfAddress EGSListFind(const SfAddress *head, const SfListNode *wanted_node,
                      uint32_t value)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)*head;
    while (node != NULL) {
        if (node == wanted_node || node->value == value)
            return (SfAddress)(uintptr_t)node;
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}
