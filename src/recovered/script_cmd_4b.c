#include "sf3/recovered.h"

/* Script command 0x4B (ssCmdArray slot; the SF2 prototype MAP has no counterpart, name kept as the ssCmdArray placeholder ssCmd4B). Plays song 0 and 24 when the argument is 0, else the given song on channel 0. Compiled with gcc-2.7.2-psx. */

/* Script command 0x4B (name unknown in the SF2 MAP; guess: start a song, 0 = default pair). */
void ssCmd4B(uint16_t song)
{
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t position, int32_t flags);
    if (song == 0) {
        SysPlaySong(0, 0, 0, 0);
        SysPlaySong(1, 24, 0, 0);
    } else {
        SysPlaySong(0, song, 0, 0);
    }
}