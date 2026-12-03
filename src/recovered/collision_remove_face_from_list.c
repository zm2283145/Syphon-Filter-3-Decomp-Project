#include "sf3/recovered.h"

/* iCollisionRemoveFaceFromListAndDecrementIndex: name from the SF2 prototype SYPHON.MAP (neighbour after PlayerCollisionWithWall, same 268-byte size as SF2 0x800B31D8); swaps the face with the last list entry through an inlined generic swap and decrements count and index. */

/* Name from the SF2 prototype SYPHON.MAP (same 268-byte size as SF2 0x800B31D8, neighbour after
   PlayerCollisionWithWall). Body is a generic element swap (unit chosen from the alignment). */
static inline void iCollisionSwap(void *first, void *second, uint32_t size)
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

void iCollisionRemoveFaceFromListAndDecrementIndex(void **list, int32_t *index, int32_t *count)
{
    --*count;
    iCollisionSwap(&list[*index], &list[*count], 4);
    --*index;
}