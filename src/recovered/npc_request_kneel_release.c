#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_request_kneel_release.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int npcRequestKneelRelease(short *npc)
{
    extern void CASRequestAction(int, int);
    unsigned char *info = *(unsigned char **)(npc + 14);
    int result = 0;
    if (*(unsigned char *)(*(char **)(npc + 8) + 12) == 2 && info[0x16] == 0
        && !(*(unsigned int *)(*(char **)(info + 8) + 0x24) & 0x1f0000)
        && !(*(unsigned int *)info & 0x4000)) {
        CASRequestAction(npc[1], 12);
        result = 1;
        info[0x16] = 100;
        *(unsigned int *)info |= 0x4000;
    }
    return result;
}
