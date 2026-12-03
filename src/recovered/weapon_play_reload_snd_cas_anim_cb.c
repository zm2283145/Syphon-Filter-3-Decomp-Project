#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_play_reload_snd_casanim_cb.c with the SF3 0x594-byte player record and SF3 constants (204->228, 8->16, 6->7, 19->23); names from the SF2 SYPHON.MAP. */

void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void SysPlaySong(int, int, uint8_t *, int);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int type;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        type = *(int *)(*(uint8_t **)(gobj + 32) + 228);
    else
        type = *(unsigned short *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 36) & 0x3f;
    if (type == 16) {
        if (empty)
            return;
        SysPlaySong(1, 7, gobj, 0);
    } else {
        SysPlaySong(1, 23, gobj, 0);
    }
}
