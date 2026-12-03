#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/animate_init.c, SF2 retail 0x800A0A94); names from the SF2 SYPHON.MAP. */

typedef struct SfVector3Words12 { uint32_t word[3]; } SfVector3Words12;

void AnimateGobjRequestHit(SfAddress gobj, SfVector3Words12 *direction, uint8_t hit)
{
    typedef struct SfVector16View { uint32_t word[4]; } SfVector16View;
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x4C];
        uint8_t request_4c;
        uint8_t pad_4d[3];
        int32_t hit_50;
        SfVector16View direction_54;
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = hit;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].hit_50 = 10;
        } else {
            mAnimateAimListInfo[slot].hit_50 = 0;
        }
        mAnimateAimListInfo[slot].request_4c = 1;
        mAnimateAimListInfo[slot].direction_54 = *(SfVector16View *)direction;
        GTEMath_VectorNormal(mAnimateAimListInfo[slot].direction_54.word, mAnimateAimListInfo[slot].direction_54.word);
    }
}
