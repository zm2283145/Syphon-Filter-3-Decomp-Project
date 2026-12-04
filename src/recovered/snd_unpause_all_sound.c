#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd). Ported from SF2 main-b's matched 989snd source; names from the SF2 SYPHON.MAP.
 * Compiled with gcc-2.8.1-psx (the 989snd library was built with a gcc 2.8-era compiler). */

extern SfAddress gBankListHead;
extern uint32_t gTransfering;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern SfAddress gTransferDoneCallback;
uint32_t snd_GetTick(void);

void snd_UnpauseAllSound(void)
{
    extern SfAddress g_sndproc_UnpauseAllMIDIStreams;
    void snd_UnpauseAllMIDIVoices(void);
    void snd_UnpauseAllSFX(void);
    if (g_sndproc_UnpauseAllMIDIStreams)
        ((void (*)(void))(uintptr_t)g_sndproc_UnpauseAllMIDIStreams)();
    snd_UnpauseAllMIDIVoices();
    snd_UnpauseAllSFX();
}
