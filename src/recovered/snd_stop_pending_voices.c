#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FD258); names from the SF2 SYPHON.MAP. */

void snd_StopPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOff;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    void SpuSetKey(int32_t on, uint32_t voices);
    uint32_t voices;
    if (gAwaitingKeyOff) {
        SpuSetKey(0, gAwaitingKeyOff);
        voices = gAwaitingKeyOff;
        gAwaitingKeyOff = 0;
        gKeyedOnVoices &= ~voices;
        gKeyedOffVoices |= voices;
    }
}
