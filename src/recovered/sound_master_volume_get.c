#include "sf3/recovered.h"

extern int8_t sf3_master_volume_bytes[];

int32_t SysSoundGetMasterVolume(uint32_t index)
{
    return sf3_master_volume_bytes[index];
}
