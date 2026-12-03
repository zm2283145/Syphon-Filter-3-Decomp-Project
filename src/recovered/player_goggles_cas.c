#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_player_goggles_cas.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PlayerGogglesCAS(short gobj, int cas)
{
    extern void PlayerGogglesCASAnimCB(int, int, int);
    PlayerGogglesCASAnimCB(gobj, cas, 0);
}
