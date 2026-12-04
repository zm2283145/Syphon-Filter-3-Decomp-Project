#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FECC0); names from the SF2 SYPHON.MAP. */

extern uint32_t gPauseMIDIPlayback;

void snd_SetMIDIStreamVolumePan(uint8_t *stream, uint8_t volume, int16_t pan)
{
    extern uint32_t gMIDITickSuspended;
    void snd_ProcessMIDITick(void);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    uint8_t *status;
    int32_t voice, channel, angle;
    int16_t level[2];
    typedef struct SfMidiPan { uint8_t opaque_00[0x64]; int16_t pan_64[16]; } SfMidiPan;
    stream[0x3c] = volume;
    *(int16_t *)(stream + 0x3e) = pan;
    if (!(stream[6] & 4))
        return;
    gPauseMIDIPlayback = 1;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
        if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream) {
            channel = *(int16_t *)(status + 0x10);
            angle = ((SfMidiPan *)stream)->pan_64[channel] + *(int16_t *)(stream + 0x3e);
            if (angle >= 360)
                angle -= 360;
            snd_MakeVolumes((*(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(stream + 0x14) + 0x12) * stream[0x3c]) / 127,
                            (status[0x3c] * *(stream + channel + 0x54)) / 127, angle,
                            ((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x38))[1],
                            *(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x38) + 2),
                            ((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x34))[1],
                            *(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x34) + 4),
                            (int16_t *)(status + 0x0c));
            level[0] = snd_AdjustVolToGroup(*(int16_t *)(status + 0x0c), *(int32_t *)(status + 0x30));
            level[1] = snd_AdjustVolToGroup(*(int16_t *)(status + 0x0e), *(int32_t *)(status + 0x30));
            SpuSetVoiceVolume(voice, level[0], level[1]);
        }
    }
    snd_UnlockVoiceAllocator();
    gPauseMIDIPlayback = 0;
    if (gMIDITickSuspended)
        snd_ProcessMIDITick();
}
