#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FD9AC); names from the SF2 SYPHON.MAP. */

void snd_MIDIFunctionsNeeded(void)
{
    extern uint32_t gLockMasterTick;
    extern SfAddress g_sndproc_MIDITickProc;
    extern SfAddress g_sndproc_PlayMIDISoundProc;
    extern SfAddress g_sndproc_GetRealMIDIStream;
    extern SfAddress g_sndproc_StopMIDISound;
    extern SfAddress g_sndproc_StopMIDI;
    extern SfAddress g_sndproc_PauseAllMIDIStreams;
    extern SfAddress g_sndproc_UnpauseAllMIDIStreams;
    extern SfAddress g_sndproc_SetMIDIStreamVolumePan;
    extern SfAddress gMIDIPlayList;
    void snd_ProcessMIDITick(void);
    uint8_t *snd_GetRealMIDIStream(uint8_t *handle);
    void snd_StopMIDISound(uint8_t *handle);
    int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan);
    void snd_StopMIDI(uint8_t *stream);
    void snd_SetMIDIStreamVolumePan(void);
    gLockMasterTick = 1;
    g_sndproc_MIDITickProc = (SfAddress)(uintptr_t)snd_ProcessMIDITick;
    g_sndproc_PlayMIDISoundProc = (SfAddress)(uintptr_t)snd_PlayMIDISound;
    g_sndproc_GetRealMIDIStream = (SfAddress)(uintptr_t)snd_GetRealMIDIStream;
    g_sndproc_StopMIDISound = (SfAddress)(uintptr_t)snd_StopMIDISound;
    g_sndproc_StopMIDI = (SfAddress)(uintptr_t)snd_StopMIDI;
    g_sndproc_PauseAllMIDIStreams = (SfAddress)(uintptr_t)snd_PauseAllMIDIStreams;
    g_sndproc_UnpauseAllMIDIStreams = (SfAddress)(uintptr_t)snd_UnpauseAllMIDIStreams;
    gMIDIPlayList = 0;
    g_sndproc_SetMIDIStreamVolumePan = (SfAddress)(uintptr_t)snd_SetMIDIStreamVolumePan;
    gLockMasterTick = 0;
}
