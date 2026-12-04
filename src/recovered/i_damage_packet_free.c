#include "sf3/recovered.h"

/* iDamagePacketFree: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-a, SF2 0x80087B08); symbols relocated to SF3 addresses. */

void iDamagePacketFree(unsigned char *packet, int index)
{
    extern struct { unsigned char pad[0x1d]; unsigned char next; unsigned char pad2[2]; } damagePacketList[];
    extern unsigned char damagePacketListStart;
    if (index != 16)
        damagePacketList[index].next = packet[0x1d];
    else
        damagePacketListStart = packet[0x1d];
}
