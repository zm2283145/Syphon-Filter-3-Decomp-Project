#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_equip_sound.c, SF2 retail 0x800ABB14); names from the SF2 SYPHON.MAP. */

void PickupObjectOpenCrate(uint32_t unused, int32_t index)
{
    extern void iPickupFromCrate(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint8_t *argument);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    if (!(object[0] & 0x20)) {
        SysExeTickQueueTimer(iPickupFromCrate, 16, object);
    }
}
