#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F93E8); names from the SF2 SYPHON.MAP. */

void snd_UnprepareXA(void)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern SfAddress oldreadycallback;
    extern int32_t gCurrentXAVolGroup;
    void snd_StopXA(void);
    void SpuSetCommonCDMix(int32_t mix);
    SfAddress CdReadyCallback(SfAddress callback);
    uint8_t mode[4];
    if (sf_xa_prepared_word) {
        if (sf_xa_playing_word)
            snd_StopXA();
        SpuSetCommonCDMix(0);
        CdReadyCallback(oldreadycallback);
        mode[0] = 0x80;
        CdControlF(0x0e, mode);
        sf_xa_prepared_word = 0;
        gCurrentXAVolGroup = -1;
    }
}
