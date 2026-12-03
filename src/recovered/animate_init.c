#include "sf3/recovered.h"

/* mAnimateAimListInfo is the SF2 prototype SYPHON.MAP counterpart name
 * (seven 100-byte records; byte +1 is cleared). */
extern uint8_t mAnimateAimListInfo[];

void AnimateInit(void)
{
    int32_t i;

    for (i = 600; i >= 0; i -= 100) {
        mAnimateAimListInfo[i + 1] = 0;
    }
}
