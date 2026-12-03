#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcopen_door_message.c; names from the SF2 SYPHON.MAP. */

void NPCOpenDoorMessage(short *npc)
{
    int door = *(int *)(gameObjectsInfo + npc[1] * 76 + 0x30);
    unsigned char *gobj = (unsigned char *)gGobjArray[door];
    if (gobj && !(gobj[0] & 0x20))
        SysPostMessage(22, 3, npc[1], door, 0, 0, 0, 0);
}
