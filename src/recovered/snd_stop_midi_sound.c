#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd). Ported from SF2 main-b's matched 989snd source; names from the SF2 SYPHON.MAP.
 * Compiled with gcc-2.8.1-psx (the 989snd library was built with a gcc 2.8-era compiler). */

extern SfAddress gBankListHead;
extern uint32_t gTransfering;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern SfAddress gTransferDoneCallback;
uint32_t snd_GetTick(void);

void snd_StopMIDISound(uint32_t handle)
{
    uint8_t *snd_GetRealMIDIStream(uint32_t handle);
    void snd_StopMIDI(uint8_t *stream);
    uint8_t *stream = snd_GetRealMIDIStream(handle);
    if (stream)
        snd_StopMIDI(stream);
}
