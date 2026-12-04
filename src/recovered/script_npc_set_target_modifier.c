#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetTargetModifier (masked-relocation match). Stores (modifier - 7)
 * into bits 8-11 of the object-info halfword at +0x24 (76-byte gameObjectsInfo records). */
typedef struct SfObjectInfoMod {
    uint8_t pad_00[0x24];
    uint16_t low_24 : 8;
    uint16_t target_modifier_24 : 4;
    uint16_t high_24 : 4;
    uint8_t pad_26[76 - 0x26];
} SfObjectInfoMod;
extern SfObjectInfoMod *gObjectInfoMod __asm__("gameObjectsInfo");

void ssNpcSetTargetModifier(uint32_t npc, int32_t modifier)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoMod[*(int16_t *)(object + 2)].target_modifier_24 = modifier - 7;
}