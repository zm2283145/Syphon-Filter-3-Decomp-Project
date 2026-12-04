#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd). Ported from SF2 main-b's matched 989snd source; names from the SF2 SYPHON.MAP.
 * Compiled with gcc-2.8.1-psx (the 989snd library was built with a gcc 2.8-era compiler). */

extern SfAddress gBankListHead;
extern uint32_t gTransfering;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern SfAddress gTransferDoneCallback;
uint32_t snd_GetTick(void);

uint32_t snd_PlayingXA(void)
{
    extern uint32_t sf_xa_playing_word;
    extern uint32_t done_lag;
    if (sf_xa_playing_word)
        return 1;
    return snd_GetTick() < done_lag;
}
