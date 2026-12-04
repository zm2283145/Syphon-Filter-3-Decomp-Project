#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd): insert a free SRAM node into the size-ordered free tree. Name from the SF2 SYPHON.MAP (snd_SRAMAddNode); compiled with gcc-2.8.1-psx. */

typedef struct SRAMNode {
    uint32_t addr;
    uint32_t size;
    uint32_t in_use;
    struct SRAMNode *parent;
    struct SRAMNode *smaller;
    struct SRAMNode *larger;
} SRAMNode;
extern SRAMNode *gSRAMFreeListHead;
extern int32_t gSRAMFreeNodesInUse;
void snd_SRAMAddNode(SRAMNode *node)
{
    SRAMNode *walk;
    if (node == 0)
        return;
    walk = gSRAMFreeListHead;
    node->in_use = 1;
    gSRAMFreeNodesInUse += 1;
    if (walk == 0) {
        gSRAMFreeListHead = node;
        node->parent = 0;
        return;
    }
    while (1) {
        if (node->size < walk->size) {
            if (walk->smaller == 0) {
                walk->smaller = node;
                node->parent = walk;
                return;
            }
            walk = walk->smaller;
        } else {
            if (walk->larger == 0) {
                walk->larger = node;
                node->parent = walk;
                return;
            }
            walk = walk->larger;
        }
    }
}