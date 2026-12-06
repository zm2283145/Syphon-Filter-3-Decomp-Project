#include "sf3/recovered.h"

/* sf_func_800FD278 (no SYPHON.MAP name: the SF2 prototype lacks this 989snd routine; SF2 retail has the same 1020-byte
 * unmatched routine at 0x800FAF08 between snd_GetTickRate and snd_PanSweepEventProc; gcc-2.8.1-psx). Starts or
 * retargets a pan sweep of a playing sound: delta = target pan - current tone pan (+0x14), wrapped by direction (0 =
 * shortest way); mode 4 scales the time by |delta|/180, mode 3 rescales it against an existing sweep event; a zero
 * time sets the pan at once with snd_SetSoundVolPan, otherwise a type-2 event running snd_PanSweepEventProc is filled
 * (step per tick in 1/100 degree, or a 1-degree step every N ticks) and started. Own C from the SF3 retail code; field
 * names are authored. */

typedef struct SfSndEvent {
    uint8_t opaque_00[8];
    uint8_t *bank_08;
    int32_t sound_0c;
    uint8_t opaque_10[4];
    int16_t type_14;
    int16_t count_16;
    int16_t step_18;
    int16_t reload_1a;
    int16_t slow_1c;
    int16_t target_1e;
    SfAddress proc_20;
} SfSndEvent;

int abs(int);
extern int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
extern void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t volume, int32_t pan);
extern SfSndEvent *snd_FindMatchingEvent(uint8_t *bank, int32_t sound, int32_t type);
extern void snd_RemoveEvent(SfSndEvent *ev);
extern void snd_UnlockEventProcessing(void);
extern SfSndEvent *snd_GetFreeEvent(void);
extern void snd_StartEvent(SfSndEvent *ev);
extern int32_t snd_PanSweepEventProc(SfSndEvent *ev);

void sf_func_800FD278(uint8_t *bank, int16_t sound, int16_t pan, int16_t dir, int16_t time, int16_t mode)
{
    uint8_t *tone;
    int32_t delta;
    int32_t shortest;
    int32_t d2;
    int16_t steps;
    SfSndEvent *ev;

    shortest = 0;
    if (bank == 0)
        return;
    if (sound >= *(int16_t *)(bank + 0x18))
        return;
    if (sound < 0)
        return;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(int32_t *)tone == 14)
        return;
    if (!snd_IsSoundPlaying(bank, sound)) {
        *(int16_t *)(tone + 0x14) = pan;
        return;
    }
    delta = pan - *(int16_t *)(tone + 0x14);
    if (dir == 0) {
        shortest = 1;
        dir = 1;
    }
    if (dir > 0 && delta < 0)
        delta += 360;
    if (dir < 0 && delta > 0)
        delta -= 360;
    if (shortest && abs(delta) > 180) {
        dir = -dir;
        delta -= 360;
    }
    if (mode == 4)
        time = (time * abs(delta)) / 180;
    ev = snd_FindMatchingEvent(bank, sound, 2);
    if (time == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        snd_SetSoundVolPan(bank, sound, -2, pan);
        return;
    }
    if (delta == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        return;
    }
    if (mode == 3 && ev) {
        d2 = pan - ev->target_1e;
        if (dir > 0 && d2 < 0)
            d2 += 360;
        if (dir < 0 && d2 > 0)
            d2 -= 360;
        if (d2 == 0) {
            snd_RemoveEvent(ev);
            snd_SetSoundVolPan(bank, sound, -2, pan);
            return;
        }
        time = abs((delta * time) / d2);
        if (time <= 0)
            time = 1;
    }
    if (ev == 0) {
        ev = snd_GetFreeEvent();
        if (ev == 0) {
            snd_SetSoundVolPan(bank, sound, -2, pan);
            return;
        }
    }
    if (time > abs(delta)) {
        ev->slow_1c = 1;
        steps = abs(time / delta);
        ev->count_16 = steps;
        ev->reload_1a = steps;
        if (delta < 0)
            ev->step_18 = -1;
        else
            ev->step_18 = 1;
    } else {
        ev->slow_1c = 0;
        ev->reload_1a = 0;
        ev->step_18 = (delta * 100) / time;
    }
    ev->sound_0c = sound;
    ev->proc_20 = (SfAddress)(uintptr_t)snd_PanSweepEventProc;
    ev->target_1e = pan;
    ev->bank_08 = bank;
    ev->type_14 = 2;
    snd_StartEvent(ev);
}
