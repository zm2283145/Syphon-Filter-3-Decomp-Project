#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FDC54); names from the SF2 SYPHON.MAP. */
extern uint32_t gPauseMIDIPlayback;

void snd_StopMIDI(uint8_t *stream)
{
    extern SfAddress gMIDIPlayList;
    extern uint32_t gMIDITickSuspended;
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoice(int32_t voice);
    void snd_ProcessMIDITick(void);
    uint8_t *walk = (uint8_t *)(uintptr_t)gMIDIPlayList;
    uint8_t *status;
    SfAddress next;
    int32_t voice;
    if (stream == 0 || !(stream[6] & 4))
        return;
    stream[6] &= ~4;
    gPauseMIDIPlayback = 1;
    if (stream == walk) {
        next = *(SfAddress *)(stream + 0xa4);
        *(SfAddress *)(stream + 0xa4) = 0;
        gPauseMIDIPlayback = 0;
        gMIDIPlayList = next;
    } else {
        while (walk && *(SfAddress *)(walk + 0xa4) != (SfAddress)(uintptr_t)stream)
            walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0xa4);
        if (walk) {
            *(SfAddress *)(walk + 0xa4) = *(SfAddress *)(stream + 0xa4);
            *(SfAddress *)(stream + 0xa4) = 0;
        }
    }
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
        if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream)
            snd_KeyOffVoice(voice);
    }
    snd_UnlockVoiceAllocator();
    gPauseMIDIPlayback = 0;
    if (gMIDITickSuspended)
        snd_ProcessMIDITick();
}
