#include "sf3/recovered.h"

uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node)
{
    uint32_t head;
    node[0] = 0;
    head = *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40);
    node[1] = head;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40) = (uint32_t)(uintptr_t)node;
    head = node[1];
    if (head)
        *(uint32_t *)(uintptr_t)head = (uint32_t)(uintptr_t)node;
    return 1;
}
