#include "sf3/recovered.h"

/* Script command 0x4C (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd4C). Plays a song positioned at a gobj (gGobjArray). Compiled with gcc-2.7.2-psx. */

/* Script command 0x4C (name unknown in the SF2 MAP; guess: play a song positioned at a gobj). */
void ssCmd4C(uint16_t song, int16_t gobj)
{
    extern void SysPlaySong(int32_t channel, int32_t song, SfAddress position, int32_t flags);
    SfAddress position = gGobjArray[gobj];
    SysPlaySong(0, song, position, 0);
}
