#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_player_exit_sniper_mode.c: SF3 player
 * records are 0x594 bytes with the sniper flag at +0x21c; gMultiPlayerFlag
 * uses an incomplete type to keep absolute addressing. Names from the SF2
 * SYPHON.MAP. */
void PlayerExitSniperMode(void)
{
    extern struct { short *gobj; char pad[0x218]; int sniper; char pad2[0x374]; } gPlayerInfo[];
    extern unsigned char gMultiPlayerFlag[];
    extern void CASRequestAction(int, int);
    if (gPlayerInfo[0].sniper)
        CASRequestAction(gPlayerInfo[0].gobj[1], 14);
    if (gMultiPlayerFlag[0] && gPlayerInfo[1].sniper)
        CASRequestAction(gPlayerInfo[1].gobj[1], 14);
}