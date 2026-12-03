#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FD1CC); names from the SF2 SYPHON.MAP. */

void snd_StartPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gReverbVoices;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    extern uint32_t gAwaitingReverbChange;
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    void SpuSetKey(int32_t on, uint32_t voices);
    void SpuSetReverbVoice(int32_t on, uint32_t voices);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    uint32_t voices;
    if (gAwaitingKeyOn) {
        SpuSetReverbVoice(8, gReverbVoices);
        SpuSetKey(1, gAwaitingKeyOn);
        voices = gAwaitingKeyOn;
        gAwaitingKeyOn = 0;
        gKeyedOffVoices &= ~voices;
        gKeyedOnVoices |= voices;
        if (gAwaitingReverbChange) {
            SpuSetReverbModeDepth(gReverbDepthL, gReverbDepthR);
            gAwaitingReverbChange = 0;
        }
    }
}
