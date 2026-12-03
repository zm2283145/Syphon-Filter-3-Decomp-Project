#include "sf3/script.h"

/* gNPCGeneratorCount is the SF2 prototype SYPHON.MAP counterpart name. */
extern int32_t gNPCGeneratorCount;

void ssLevelDisableGenerators(void)
{
    int32_t i;

    for (i = 0; i < gNPCGeneratorCount; i++) {
        NPCDisableGenerator(i);
    }
}
