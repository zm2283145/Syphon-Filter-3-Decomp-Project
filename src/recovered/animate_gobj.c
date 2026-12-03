#include "sf3/recovered.h"

/* mAnimateAimListInfo is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfAnimateAimInfoView {
    uint8_t byte_00;
    uint8_t value_01;
    uint8_t pad_02[98];
} SfAnimateAimInfoView;

extern SfAnimateAimInfoView mAnimateAimListInfo[];

int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);

void AnimateGobj(SfAddress gobj, uint8_t value, uint8_t request)
{
    uint8_t local = request;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);

    if (slot >= 0) {
        mAnimateAimListInfo[slot].value_01 = value;
    }
}
