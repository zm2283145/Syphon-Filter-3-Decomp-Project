#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_group_delete.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGroupDelete(unsigned char *group)
{
    extern short groupUpdateListIndex;
    extern unsigned char *groupUpdateList;
    extern short numActiveGroups;
    extern unsigned char *particleGroupPool;
    groupUpdateListIndex--;
    numActiveGroups--;
    groupUpdateList[group[0x31]] = groupUpdateList[groupUpdateListIndex];
    particleGroupPool[groupUpdateList[groupUpdateListIndex] * 60 + 0x31] = group[0x31];
    groupUpdateList[groupUpdateListIndex] = 255;
}
