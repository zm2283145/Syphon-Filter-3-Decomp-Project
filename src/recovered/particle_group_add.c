#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_group_add.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGroupAdd(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    groupUpdateList[groupUpdateListIndex] = group[0x30];
    group[0x31] = groupUpdateListIndex;
    groupUpdateListIndex++;
    numActiveGroups++;
}
