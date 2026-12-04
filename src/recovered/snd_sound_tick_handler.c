#include "sf3/recovered.h"

/* snd_SoundTickHandler: SYPHON.MAP name (989snd tick: MyGP/TheirGP bracket, gSoundTickBusy/gLockMasterTick guard, per-voice envelope auto-free, event list, MIDI/XA tick procs, pending voice stop/start). Built with -fno-schedule-insns2 (compiler_extra_flags): retail keeps 'move v0,zero' right after the TheirGP call, before the register restores; with sched2 it moves below them. */

typedef struct SfChannelStatus72 {
    int32_t status_00;
    uint8_t opaque_04[68];
} SfChannelStatus72;
extern int32_t gSoundTickBusy;
extern int32_t gLockMasterTick;
extern int32_t gVoiceAllocatorInUse;
extern int32_t gTickAttentionNeeded;
extern int32_t gSoundTickCount;
extern uint32_t gAwaitingKeyOn;
extern uint32_t gKeyedOffVoices;
extern uint32_t gKeyedOnVoices;
extern int16_t gEnvelopeStatus[];
extern uint8_t gAutoFreeState[];
extern SfChannelStatus72 gChannelStatus[];
extern void (*g_sndproc_MIDITickProc)(void);
extern void (*g_sndproc_XATickProc)(void);
void MyGP(void);
void TheirGP(void);
void snd_CheckStop(void);
void SpuGetVoiceEnvelope(int32_t voice, int16_t *envx);
void snd_VoiceIsDone(int32_t voice);
void snd_KeyOffVoice(int32_t voice);
void snd_ProcessEventList(void);
void snd_StopPendingVoices(void);
void snd_StartPendingVoices(void);

int32_t snd_SoundTickHandler(void)
{
    int32_t voice;
    uint32_t bit;
    int16_t envx;
    MyGP();
    if (gSoundTickBusy == 0 && gLockMasterTick == 0) {
        gSoundTickBusy = 1;
        if (gVoiceAllocatorInUse) {
            gTickAttentionNeeded = 1;
        } else {
            gSoundTickCount++;
            snd_CheckStop();
            for (voice = 0; voice < 24; voice++) {
                if (gChannelStatus[voice].status_00 == 1 && !(gAwaitingKeyOn & (bit = 1 << voice))) {
                    SpuGetVoiceEnvelope(voice, &envx);
                    if (envx == 0) {
                        if (gKeyedOffVoices & bit) {
                            snd_VoiceIsDone(voice);
                        } else if (gKeyedOnVoices & bit) {
                            if (gEnvelopeStatus[voice] != 0)
                                gAutoFreeState[voice] = 8;
                            else if (--gAutoFreeState[voice] == 0)
                                snd_KeyOffVoice(voice);
                            gEnvelopeStatus[voice] = envx;
                        }
                    }
                }
            }
            snd_ProcessEventList();
            if (g_sndproc_MIDITickProc)
                g_sndproc_MIDITickProc();
            if (g_sndproc_XATickProc)
                g_sndproc_XATickProc();
            snd_StopPendingVoices();
            snd_StartPendingVoices();
        }
        gSoundTickBusy = 0;
    }
    TheirGP();
    return 0;
}