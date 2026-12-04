#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E14C); names from the SF2 SYPHON.MAP. */

void SysSoundClearCBINFO(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    SfSndCBInfo *p;
    int32_t i;
    for (i = 0; i < 3; i++) {
        p = &mSndCallbackInfo[i];
        p->state = -1;
        p->id = -1;
        p->a = -1;
        p->b = -1;
        p->c = 0xFF;
        p->d = 0x50;
    }
}
