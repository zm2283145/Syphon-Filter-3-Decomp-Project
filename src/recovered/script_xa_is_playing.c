#include "sf3/recovered.h"

int32_t SysXAGetQuipID(void);

uint32_t ssXAIsPlaying(uint16_t id)
{
    return SysXAGetQuipID() == id;
}
