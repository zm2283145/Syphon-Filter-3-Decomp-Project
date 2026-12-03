#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_npc_set_grenade_destination.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void npcSetGrenadeDestination(unsigned char *npc, int *pos, int time)
{
    extern struct grenade_dest { int x, y, z; int time; } npcGrenadeDestinationPos[];
    struct grenade_dest *dest = &npcGrenadeDestinationPos[npc[0x25]];
    dest->x = pos[0];
    dest->y = pos[1];
    dest->z = pos[2];
    dest->time = time;
}
