/* SF3 unit: snd_sound_tick_handler | snd_SoundTickHandler */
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
/* SF3 unit: sound_tick | snd_GetTick */
#include "sf3/recovered.h"

uint32_t snd_GetTick(void)
{
    extern uint32_t sf_sound_tick_word;
    return sf_sound_tick_word;
}

/* SF3 unit: snd_init_event_engine | snd_InitEventEngine */
#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd). Ported from SF2 main-b's matched 989snd source; names from the SF2 SYPHON.MAP.
 * Compiled with gcc-2.8.1-psx (the 989snd library was built with a gcc 2.8-era compiler). */

extern SfAddress gBankListHead;
extern uint32_t gTransfering;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern SfAddress gTransferDoneCallback;
uint32_t snd_GetTick(void);

void snd_InitEventEngine(void)
{
    typedef struct SfSoundEvent36 {
        uint32_t word_00;
        uint32_t word_04;
        uint32_t word_08[3];
        uint16_t half_14;
        uint16_t half_16;
        uint32_t word_18[3];
    } SfSoundEvent36;
    extern SfSoundEvent36 gEventList[];
    extern SfAddress gEventListHead;
    int32_t i;
    gLockoutEventProcessing = 1;
    gEventListHead = 0;
    for (i = 0; i < 32; i++) {
        gEventList[i].half_14 = 0;
        gEventList[i].word_00 = 0;
        gEventList[i].word_04 = 0;
    }
    gSEventsPaused = 0;
    gLockoutEventProcessing = 0;
}

/* SF3 unit: snd_process_event_list | snd_ProcessEventList */
#include "sf3/recovered.h"

/* snd_ProcessEventList: SYPHON.MAP name (989snd, SF2 counterpart, same 216 bytes). */

/* snd_ProcessEventList (SYPHON.MAP; 989snd, gcc-2.8.1-psx): runs the sound event list unless event processing is
 * locked out or paused. Each event with repeat mode 1 counts down; at zero its callback gets the value advanced by its
 * step, and a repeating event that is not finished reloads its countdown; finished events are removed. The step is
 * loaded into the result variable first (retail reuses that register). Field names authored. */

void snd_ProcessEventList(void)
{
    typedef struct SfSoundEvent36 {
        struct SfSoundEvent36 *prev_00;
        struct SfSoundEvent36 *next_04;
        uint32_t handle_08;
        uint32_t sound_0c;
        int32_t value_10;
        int16_t kind_14;
        int16_t reload_16;
        int16_t delta_18;
        int16_t countdown_1a;
        int16_t repeat_1c;
        int16_t pad_1e;
        int32_t (*proc_20)(struct SfSoundEvent36 *event, int32_t value);
    } SfSoundEvent36;

    extern SfSoundEvent36 *gEventListHead;
    extern uint32_t gLockoutEventProcessing;
    extern uint32_t gSEventsPaused;

    

    

    void snd_RemoveEvent(SfSoundEvent36 *event);
    SfSoundEvent36 *event, *current;
    int32_t done;
    if (gLockoutEventProcessing || gSEventsPaused)
        return;
    event = gEventListHead;
    while (event) {
        done = 0;
        if (event->repeat_1c == 1)
            event->countdown_1a--;
        if (event->countdown_1a == 0) {
            done = event->delta_18;
            done = event->proc_20(event, event->value_10 += done);
            if (done == 0 && event->repeat_1c == 1)
                event->countdown_1a = event->reload_16;
        }
        current = event;
        event = event->next_04;
        if (done)
            snd_RemoveEvent(current);
    }
}

/* SF3 unit: snd_remove_event | snd_RemoveEvent */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104F28); names from the SF2 SYPHON.MAP. */

void snd_RemoveEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *prev, *next;
    if (event && *(int16_t *)(event + 0x14)) {
        prev = (uint8_t *)(uintptr_t)*(SfAddress *)event;
        if (prev)
            *(SfAddress *)(prev + 4) = *(SfAddress *)(event + 4);
        else
            gEventListHead = *(SfAddress *)(event + 4);
        next = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4);
        if (next)
            *(SfAddress *)next = *(SfAddress *)event;
        *(int16_t *)(event + 0x14) = 0;
        *(SfAddress *)event = 0;
        *(SfAddress *)(event + 4) = 0;
    }
}

/* SF3 unit: snd_get_free_event | snd_GetFreeEvent */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104F98); names from the SF2 SYPHON.MAP. */

extern SfAddress gMIDIListHead;
extern SfAddress gEventListHead;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

uint8_t *snd_GetFreeEvent(void)
{
    /* Byte view of gEventList (36-byte records). */
    extern uint8_t gEventListBytes[] __asm__("gEventList");
    uint8_t *event;
    int32_t i;
    if (gSEventsPaused)
        return 0;
    for (i = 0, event = gEventListBytes; i < 32; i++, event += 36) {
        if (*(int16_t *)(event + 0x14) == 0)
            return event;
    }
    return 0;
}

/* SF3 unit: snd_start_event | snd_StartEvent */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80104FE4); names from the SF2 SYPHON.MAP. */

extern SfAddress gMIDIListHead;
extern SfAddress gEventListHead;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;

void snd_StartEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *walk = (uint8_t *)(uintptr_t)gEventListHead;
    gLockoutEventProcessing = 1;
    if (walk != event && *(SfAddress *)event == 0) {
        *(SfAddress *)(event + 4) = 0;
        if (walk == 0) {
            gEventListHead = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = 0;
        } else {
            while (*(SfAddress *)(walk + 4))
                walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 4);
            *(SfAddress *)(walk + 4) = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = (SfAddress)(uintptr_t)walk;
        }
    }
    gLockoutEventProcessing = 0;
}

/* SF3 unit: snd_find_matching_event | snd_FindMatchingEvent */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x80105048); names from the SF2 SYPHON.MAP. */
extern uint32_t gLockoutEventProcessing;

uint8_t *snd_FindMatchingEvent(uint32_t handle, uint32_t sound, int16_t kind)
{
    extern SfAddress gEventListHead;
    uint8_t *event;
    for (event = (uint8_t *)(uintptr_t)gEventListHead; event; event = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4)) {
        if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound &&
            *(int16_t *)(event + 0x14) == kind) {
            gLockoutEventProcessing = 1;
            return event;
        }
    }
    return 0;
}

/* SF3 unit: snd_remove_all_events_for_sound | snd_RemoveAllEventsForSound */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_events.c, SF2 retail 0x801050B4); names from the SF2 SYPHON.MAP. */
extern uint32_t gLockoutEventProcessing;

void snd_RemoveAllEventsForSound(uint32_t handle, uint32_t sound)
{
    extern SfAddress gEventListHead;
    void snd_RemoveEvent(uint8_t *event);
    uint8_t *event, *next;
    if (handle) {
        next = (uint8_t *)(uintptr_t)gEventListHead;
        gLockoutEventProcessing = 1;
        event = next;
        if (next) {
            do {
                next = (uint8_t *)(uintptr_t)*(SfAddress *)(next + 4);
                if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound) {
                    snd_RemoveEvent(event);
                }
#ifdef SF_PS1_MATCHING
                __asm__ volatile ("");
#endif
                event = next;
            } while (next);
        }
        gLockoutEventProcessing = 0;
    }
}

/* SF3 unit: sound_event_controls | snd_PauseAllSoundEvents snd_UnlockEventProcessing snd_UnpauseAllSoundEvents */
#include "sf3/recovered.h"

extern uint32_t sf3_event_processing_lock_word;
extern uint32_t gSEventsPaused;

void snd_UnlockEventProcessing(void)
{
    sf3_event_processing_lock_word = 0;
}

void snd_PauseAllSoundEvents(void)
{
    gSEventsPaused = 1;
}

void snd_UnpauseAllSoundEvents(void)
{
    gSEventsPaused = 0;
}

