#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_free_grenade.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void npcFreeGrenade(int npc)
{
    extern unsigned char *npcFindGrenade(int);
    extern short npcGrenadeThrowerID[];
    unsigned char *grenade = npcFindGrenade(npc);
    if (grenade)
        npcGrenadeThrowerID[grenade[0x25]] = -1;
}
