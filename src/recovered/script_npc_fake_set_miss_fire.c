#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcFakeSetMissFire (masked-relocation match). Sets the miss-fire flag (bit 13) in the
 * object-info word at +0x28 (76-byte gameObjectsInfo records); field names are authored. */
typedef struct SfObjectInfoFlags28 {
    uint8_t pad_00[0x28];
    uint32_t low_28 : 4;
    uint32_t fire_mode_28 : 4;
    uint32_t mid_28 : 5;
    uint32_t miss_fire_28 : 1;
    uint32_t high_28 : 18;
    uint8_t pad_2c[76 - 0x2C];
} SfObjectInfoFlags28;
extern SfObjectInfoFlags28 *gObjectInfoFlags28 __asm__("gameObjectsInfo");

void ssNpcFakeSetMissFire(uint32_t npc, uint32_t value)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoFlags28[*(int16_t *)(object + 2)].miss_fire_28 = value;
}