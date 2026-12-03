#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsanim_gun_flash.c; names from the SF2 SYPHON.MAP. */

void EGSAnimGunFlash(unsigned char *anim, int type)
{
    extern char gDLA_npc_gun_flash[];
    int *flash = *(int **)(anim + 0x1c);
    if (flash[0] == 0) {
        flash[0] = (int)gDLA_npc_gun_flash;
        anim[10] |= 0x10;
        if (type != 666)
            EGSDisplayQueueInterrupt((SfAddress)EndFlash, type, (uint32_t)anim);
        *(int *)(*(char **)(anim + 0x10) + 0x1c) = 0x304050;
    }
}
