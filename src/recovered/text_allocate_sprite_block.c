#include "sf3/recovered.h"

/* iTextAllocateSpriteBlock: name from the SF2 prototype SYPHON.MAP (neighbour after Textstrlen, same 192-byte size as SF2 0x800A103C; globals mCurSpriteIndex/mTextSpriteCache from the same MAP refs); finds count free 16-byte sprite cache slots, wrapping once. */

typedef struct SfTextSpriteBlock {
    int32_t used_00;
    int32_t opaque_04[3];
} SfTextSpriteBlock;

SfTextSpriteBlock *iTextAllocateSpriteBlock(int32_t count)
{
    int32_t cur = mCurSpriteIndex;
    int32_t wrapped = 0;
    int32_t start = cur;
    SfTextSpriteBlock *block;
    int32_t i;

    do {
        if (count + cur >= 175) {
            if (wrapped)
                return 0;
            wrapped = 1;
            cur = 0;
        }
        block = &((SfTextSpriteBlock *)mTextSpriteCache)[cur];
        for (i = count - 1; i >= 0; i--) {
            if (block[i].used_00) {
                int32_t next = cur + i + 1;
                int32_t end = next + count;
                if (cur < start && next >= start)
                    return 0;
                cur = next;
                if (end >= 175 && start < count)
                    return 0;
                block = 0;
                break;
            }
        }
    } while (block == 0);
    mCurSpriteIndex = cur + count;
    return block;
}