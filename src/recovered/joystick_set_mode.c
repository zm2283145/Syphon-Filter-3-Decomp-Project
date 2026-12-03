#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_set_mode.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

int JoystickSetMode(char *joy, int mode)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    struct btn { int f[4]; int value; int f5; };
    extern struct btn mJoyBtnInfo[][8][16];
    int player;
    int old = *(int *)(joy + 8);
    int i;
    player = *(char **)(joy + 4) == gPlayerInfo[0].gobj ? 0 : *(char **)(joy + 4) == gPlayerInfo[1].gobj ? 1 : -1;
    *(int *)(joy + 8) = mode;
    *(struct btn **)(joy + 16) = mJoyBtnInfo[player][mode];
    for (i = 0; i < 16; i++)
        (*(struct btn **)(joy + 16))[i].value = mJoyBtnInfo[player][old][i].value;
    return old;
}
