#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcput_fire_on_npchide.c; names from the SF2 SYPHON.MAP. */

void NPCPutFireOnNPCHide(int id)
{
    extern void ParticleNPCFireHide(int);
    SfAddress gobj = gGobjArray[id];
    unsigned int *info;
    int i;
    for (i = 0; i < 2; i++)
        ParticleNPCFireHide((short)(id | (i << 12)));
    info = *(unsigned int **)(gobj + 0x1c);
    if (info) {
        info[0] &= ~2;
        *(unsigned char *)(*(char **)(gobj + 8) + 10) &= ~1;
    }
}
