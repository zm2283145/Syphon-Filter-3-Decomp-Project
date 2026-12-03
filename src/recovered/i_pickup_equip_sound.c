#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/pickup_equip_sound.c, SF2 retail 0x800AB9F0); names from the SF2 SYPHON.MAP. */

void iPickupEquipSound(uint32_t sound)
{
    extern void SysPlaySong(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    SysPlaySong(1, 0x18, sound, 0);
}
