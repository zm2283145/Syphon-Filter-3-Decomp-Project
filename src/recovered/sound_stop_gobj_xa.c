#include "sf3/recovered.h"

/* mSndCallbackInfo is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfSndCallbackInfoView {
    uint8_t pad_00[6];
    int16_t gobj_06;
} SfSndCallbackInfoView;

extern SfSndCallbackInfoView mSndCallbackInfo;

void SysStopXA(void);

void SysStopGobjXA(int32_t gobj)
{
    if ((uint8_t)SysSoundIsXAPlaying()) {
        if (mSndCallbackInfo.gobj_06 == gobj) {
            SysStopXA();
        }
    }
}

