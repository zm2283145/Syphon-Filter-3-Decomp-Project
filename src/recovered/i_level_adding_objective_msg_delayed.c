#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_level_adding_objective_msg_delayed.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iLevelAddingObjectiveMsgDelayed(uint32_t unused)
{
    extern int gStringTable[];
    extern int InterfaceMessage(int, int, int);
    extern void TextStringMakeNoise(int, int);
    extern unsigned char gAddingObjectiveViaQuip;
    int id = InterfaceMessage(0, gStringTable[3], 0);
    if (id != -1)
        TextStringMakeNoise(id, 1);
    gAddingObjectiveViaQuip = 0;
}
