#include "sf3/recovered.h"

/* mCobjInfoUnusedList is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfCobjNodeView {
    uint32_t owner_00;
    uint8_t pad_04[3];
    uint8_t pooled_07;
    uint8_t pad_08[8];
    struct SfCobjNodeView *next_10;
} SfCobjNodeView;

extern SfCobjNodeView *mCobjInfoUnusedList;

uint32_t iCobjRemove(uint32_t owner, SfCobjNodeView **list)
{
    SfCobjNodeView *node;
    SfCobjNodeView *previous = NULL;

    for (node = *list; node != NULL; node = node->next_10) {
        if (node->owner_00 == owner) {
            break;
        }
        previous = node;
    }
    if (node == NULL) {
        return 0;
    }
    if (previous == NULL) {
        *list = node->next_10;
    } else {
        previous->next_10 = node->next_10;
    }
    if (node->pooled_07 == 1) {
        node->next_10 = mCobjInfoUnusedList;
        mCobjInfoUnusedList = node;
    } else {
        node->next_10 = NULL;
    }
    return 1;
}
