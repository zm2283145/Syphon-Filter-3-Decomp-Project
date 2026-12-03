#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npcshoot.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void NPCShoot(char *npc)
{
    extern void doShootingLogic(char *, int);
    if (**(int **)(npc + 0x1c) & 0x40)
        doShootingLogic(npc, 0);
}
