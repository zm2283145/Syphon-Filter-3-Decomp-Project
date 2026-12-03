#include "sf3/recovered.h"

typedef struct SfCobjInfoView {
    uint8_t pad_00[16];
    struct SfCobjInfoView *next_10;
} SfCobjInfoView;

uint32_t iCobjInfoAdd(SfCobjInfoView *info, SfCobjInfoView **list)
{
    SfCobjInfoView *node = *list;

    while (node != NULL && node != info) {
        node = node->next_10;
    }
    if (node == info) {
        return 0;
    }
    info->next_10 = *list;
    *list = info;
    return 1;
}
