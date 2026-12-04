#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_fade_cb.c: SF3 keeps the player's
 * record pointer at +0xf8 and both globals use absolute addressing here.
 * Names from the SF2 SYPHON.MAP. */
void FadeCB(void)
{
    extern char *gPlayerInfo[];
    extern unsigned char gPlayerRadioFlag[];
    extern void InterfaceSetMode(int, int);
    char *player = gPlayerInfo[0];
    if (player && !gPlayerRadioFlag[0] && *(int *)(*(char **)(*(char **)(player + 0x20) + 0xf8) + 0x134) != 17)
        InterfaceSetMode(0, 1);
}