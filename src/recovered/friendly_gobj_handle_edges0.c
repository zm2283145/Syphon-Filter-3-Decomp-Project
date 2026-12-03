#include "sf3/recovered.h"

/* iFriendlyGobjHandleEdges0: name from the SF2 prototype SYPHON.MAP (same 396-byte size and single call to iFriendlyGobjHandleEdges as SF2 0x800B726C); bit test written as the BIT_ARRAY_TEST statement-expression macro, removal through the inlined generic swap. */

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 0x800B726C and single call to
   iFriendlyGobjHandleEdges). Drops edges whose bit 1 (tagged bit array at edge+0x45) is clear by swapping
   them with the last entry, then handles the remaining edges. */
typedef struct SfEdgeList {
    uint8_t opaque_00[0x48];
    int32_t count_48;
    uint8_t *edges_4c[1];
} SfEdgeList;

extern void iFriendlyGobjHandleEdges(uint8_t *gobj, SfEdgeList *list, SfEdgeList *edges);

static inline void iFriendlySwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}


void iFriendlyGobjHandleEdges0(uint8_t *gobj, SfEdgeList *list)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    int32_t i;

    for (i = 0; i < list->count_48; i++) {
        if (!BIT_ARRAY_TEST(list->edges_4c[i] + 0x45, 1)) {
            iFriendlySwap(&list->edges_4c[i], &list->edges_4c[list->count_48 - 1], 4);
            list->count_48--;
        }
    }
    iFriendlyGobjHandleEdges(gobj, list, list);
}