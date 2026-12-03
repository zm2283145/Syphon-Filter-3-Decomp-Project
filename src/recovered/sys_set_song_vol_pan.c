#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_song_control.c, SF2 retail 0x8008D678); names from the SF2 SYPHON.MAP. */

void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t a3, int32_t vol_override, int32_t pan_override)
{
    extern int32_t mSndBankList[];
    extern void iSndCalcVolPan(int32_t, int32_t, int32_t, int32_t, int16_t *, int16_t *);
    extern void snd_SetSoundNoteFine(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void snd_SetSoundVolPan(int32_t, int32_t, int32_t, int32_t);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, a2, a3, &vol, &pan);
    if (vol_override != -1)
        vol = vol_override;
    if (pan_override != -1)
        pan = pan_override;
    snd_SetSoundNoteFine(mSndBankList[bank], (int16_t)sound, pan, 0, 30, 4);
    snd_SetSoundVolPan(mSndBankList[bank], sound, vol, -2);
}
