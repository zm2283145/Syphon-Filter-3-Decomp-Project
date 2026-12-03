#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_find_grenade.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned char *npcFindGrenade(short *npc)
{
    extern short npcGrenadeThrowerID[4];
    extern unsigned char *gNPCGrenadeGobj[];
    unsigned char *found = 0;
    int i;
    for (i = 0; i < 3; i++) {
        unsigned char *grenade = gNPCGrenadeGobj[i];
        if (npc[1] == npcGrenadeThrowerID[grenade[0x25]]) {
            found = grenade;
            break;
        }
    }
    return found;
}
