#include "sf3/recovered.h"

extern uint8_t titleMpPlayerEntries[];
extern void *titleMpPlayerSource;
extern void titleMpPlayerCopy(void *destination, void *source, int32_t size);

void iSetupMpPlayer(int32_t index)
{
    titleMpPlayerCopy(&titleMpPlayerEntries[index * 50], titleMpPlayerSource, 100);
}
