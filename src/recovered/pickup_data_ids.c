#include "sf3/recovered.h"

void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id)
{
    uint32_t id = packed & 0x3f;
    uint32_t bit = (packed >> 6) & 1;
    *data_id = id;
    *bit6 = bit;
}
