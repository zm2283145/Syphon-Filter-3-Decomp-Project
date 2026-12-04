#include "sf3/recovered.h"

/* snd_SRAMFree: 989snd, SYPHON.MAP name by position (between snd_SRAMMalloc and snd_SRAMMarkUsed). Rounds the size up to 64 bytes, merges the freed block with adjacent free nodes in gSRAMFreeNodeStorage (17 nodes; snd_SRAMRemoveNode), and re-adds the merged block in the lowest free slot via snd_SRAMAddNode. */

typedef struct SfSRAMNode {
    uint32_t addr_00;
    uint32_t size_04;
    struct SfSRAMNode *list_08;
    struct SfSRAMNode *link_0c;
    struct SfSRAMNode *link_10;
    struct SfSRAMNode *link_14;
} SfSRAMNode;

extern SfSRAMNode gSRAMFreeNodeStorage[];
extern void snd_SRAMRemoveNode(SfSRAMNode *node);
extern void snd_SRAMAddNode(SfSRAMNode *node);

void snd_SRAMFree(uint32_t loc, uint32_t size)
{
    int32_t found = 17;
    int32_t i;
    SfSRAMNode *base = gSRAMFreeNodeStorage;
    SfSRAMNode *node;

    if (size & 63) {
        uint32_t up = size + 64;
        size = up - (size & 63);
    }
    for (i = 0; i < 17; i++) {
        if (base[i].list_08) {
            if (base[i].addr_00 + base[i].size_04 == loc) {
                snd_SRAMRemoveNode(&base[i]);
                loc = base[i].addr_00;
                size += base[i].size_04;
                if (i < found)
                    found = i;
            } else if (base[i].addr_00 == loc + size) {
                snd_SRAMRemoveNode(&base[i]);
                size += base[i].size_04;
                if (i < found)
                    found = i;
            }
        } else if (i < found) {
            found = i;
        }
    }    if (found < 17) {
        node = (SfSRAMNode *)(found * 24 + (uint32_t)base);
        node->size_04 = size;
        node->addr_00 = loc;
        node->link_0c = 0;
        node->link_10 = 0;
        node->link_14 = 0;
        snd_SRAMAddNode(node);
    }
}

