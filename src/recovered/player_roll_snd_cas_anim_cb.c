#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_player_roll_snd_casanim_cb.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PlayerRollSndCASAnimCB(void)
{
    extern void SysPlaySong(int, int, int, int);
    SysPlaySong(0, 7, 0, 0);
}
