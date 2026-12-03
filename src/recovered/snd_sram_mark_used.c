#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sram.c, SF2 retail 0x80105550); names from the SF2 SYPHON.MAP. */

uint32_t snd_SRAMMarkUsed(uint32_t address, uint32_t size)
{
    typedef struct SfSRAMNode24 {
        uint32_t address_00;
        uint32_t size_04;
        uint32_t used_08;
        SfAddress parent_0c;
        SfAddress left_10;
        SfAddress right_14;
    } SfSRAMNode24;
    extern SfSRAMNode24 sram_mark_nodes[] __asm__("gSRAMFreeNodeStorage");
    void snd_SRAMRemoveNode(uint8_t *node);
    void snd_SRAMAddNode(uint8_t *node);
    SfSRAMNode24 *node, *base = sram_mark_nodes;
    int32_t remain = 0;
    uint32_t start = 0;
    int32_t i, slot = 17;
    uint32_t end;
    uint32_t rem = size & 0x3f;
    if (rem) {
        uint32_t t = size + 0x40;
        size = t - rem;
    }
    for (i = 0, end = address + size; i < 17; i++) {
        node = &base[i];
        if (node->used_08) {
            if (address >= node->address_00 && address < node->address_00 + node->size_04) {
                snd_SRAMRemoveNode((uint8_t *)node);
                start = node->address_00;
                if (address == start) {
                    node->address_00 = end;
                    node->size_04 -= size;
                    if (node->size_04)
                        snd_SRAMAddNode((uint8_t *)node);
                    return address;
                }
                if (end == start + node->size_04) {
                    node->size_04 -= size;
                    if (node->size_04)
                        snd_SRAMAddNode((uint8_t *)node);
                    return address;
                }
                remain = node->size_04;
                node->size_04 = address - start;
                snd_SRAMAddNode((uint8_t *)node);
                start = end;
                remain -= node->size_04;
                remain -= size;
            }
        } else if (i < slot) {
            slot = i;
        }
    }
    if (remain) {
        if (slot >= 17)
            return 0;
        if (remain > 0) {
            SfSRAMNode24 *fresh = (SfSRAMNode24 *)((uintptr_t)(slot * 24) + (uintptr_t)base);
            fresh->size_04 = remain;
            fresh->address_00 = start;
            fresh->parent_0c = 0;
            fresh->left_10 = 0;
            fresh->right_14 = 0;
            snd_SRAMAddNode((uint8_t *)fresh);
        }
        return address;
    }
    return 0;
}
