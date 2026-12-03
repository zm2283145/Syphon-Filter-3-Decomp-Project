#include "sf3/recovered.h"

/* iCobjAdd: name from the SF2 prototype SYPHON.MAP (neighbour after iCobjInfoAdd, same 204-byte size and references as SF2 0x800927DC); copies a collision object record into a node from mCobjInfoUnusedList unless its owner is already listed. Assembler -G8 reproduces the load-delay nop before the gp store. */

/* mCobjInfoUnusedList is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfCobjNode {
    uint32_t owner_00;
    uint8_t pad_04[3];
    uint8_t pooled_07;
    uint8_t pad_08[8];
    struct SfCobjNode *next_10;
} SfCobjNode;

extern SfCobjNode *mCobjInfoUnusedList;
extern uint32_t iCobjInfoAdd(SfCobjNode *info, SfCobjNode **list);

uint32_t iCobjAdd(SfCobjNode *info, SfCobjNode **list)
{
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (mCobjInfoUnusedList == NULL)
        return 0;
    node = *list;
    while (node != NULL && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = mCobjInfoUnusedList;
    mCobjInfoUnusedList = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    iCobjInfoAdd(fresh, list);
    return 1;
}