#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/animate_init.c, SF2 retail 0x800A09EC); names from the SF2 SYPHON.MAP. */

void AnimateGobjRequestShotRecoil(SfAddress gobj, uint8_t recoil)
{
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x44];
        uint8_t request_44;
        uint8_t pad_45[3];
        int32_t recoil_48;
        uint8_t pad_4c[0x18];
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = recoil;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].recoil_48 = 10;
        } else {
            mAnimateAimListInfo[slot].recoil_48 = 0;
        }
        mAnimateAimListInfo[slot].request_44 = 1;
    }
}
