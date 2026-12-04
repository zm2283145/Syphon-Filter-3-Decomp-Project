#include "sf3/recovered.h"

/* SysPlayWpnSnd: name from the SF2 prototype SYPHON.MAP (same neighbour position after SysSoundSetReverbDepth and same 216-byte size as SF2 0x8008E370); plays a weapon sound with a random +-1 note detune. */

extern SfAddress mSndBankList[];
extern int32_t snd_GetSoundNote(SfAddress bank, int32_t sound, int32_t index);
extern void snd_SetSoundNoteFine(SfAddress bank, int32_t sound, int32_t note, int32_t index);
extern int rand(void);
extern void SysPlaySong(int32_t bank, int32_t sound, uint32_t volume, uint32_t d);

void SysPlayWpnSnd(int32_t bank, int32_t sound, uint32_t volume, int32_t offset)
{
    int32_t note, delta;
    int32_t s = sound + offset;
    note = snd_GetSoundNote(mSndBankList[bank], s, -1);
    delta = rand() % 3 - 1;
    snd_SetSoundNoteFine(mSndBankList[bank], s, note + delta, -2);
    SysPlaySong(bank, s, volume, 0);
    snd_SetSoundNoteFine(mSndBankList[bank], s, -1, -2);
}