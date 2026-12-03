#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_do_point_action.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void doPointAction(short *npc, int index)
{
    extern struct { short action; short pad; void (*callback)(short *); int unused; } NPCActionData[];
    extern void CASRequestAction(int, int);
    if (NPCActionData[index].action)
        CASRequestAction(npc[1], NPCActionData[index].action);
    if (NPCActionData[index].callback)
        NPCActionData[index].callback(npc);
}
