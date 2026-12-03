#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sram.c, SF2 retail 0x80105384); names from the SF2 SYPHON.MAP. */

uint32_t snd_SRAMMalloc(uint32_t size)
{
    extern SfAddress gSRAMFreeListHead;
    void snd_SRAMRemoveNode(uint8_t *node);
    void snd_SRAMAddNode(uint8_t *node);
    uint8_t *node;
    uint32_t address, rem;
    uint8_t *head = (uint8_t *)(uintptr_t)gSRAMFreeListHead;
    rem = size & 0x3f;
    if (rem) {
        uint32_t t = size + 0x40;
        size = t - rem;
    }
    node = snd_SRAMSearch(head, size);
    if (node == 0)
        return 0;
again:
    head = snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x10), size);
    if (head) {
        node = head;
        goto again;
    }
    address = *(uint32_t *)node;
    snd_SRAMRemoveNode(node);
    *(uint32_t *)(node + 4) -= size;
    if (*(uint32_t *)(node + 4)) {
        *(uint32_t *)node += size;
        snd_SRAMAddNode(node);
    }
    return address;
}
