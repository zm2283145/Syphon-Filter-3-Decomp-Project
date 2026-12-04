#include "sf3/recovered.h"

/* Script command 0x4D (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd4D). Stops a song on channel 0. Compiled with gcc-2.7.2-psx. */

/* Script command 0x4D (name unknown in the SF2 MAP; guess: stop a song). */
void ssCmd4D(uint16_t song)
{
    extern void SysStopSong(int32_t channel, int32_t song);
    SysStopSong(0, song);
}