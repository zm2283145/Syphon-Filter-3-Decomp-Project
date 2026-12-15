/* SF3 retail BIN/INIT.OVL +0x82C4 and +0x8478: one 464-byte .text.
 * +0x8478 NIGHTVISIONObjInit is ported from the SF2 recovered src/recovered/overlay_init.c
 * (zm2283145/Syphon-Filter-2-Decomp-Project, MIT); name from SF2 (prototype SYPHON.MAP).
 * +0x82C4 was recovered from an m2c draft; its name is a placeholder. */
#include "sf2/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
extern void InitCallee_8002DA48(SfAddress frame, int32_t zero);
extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
extern void InitCallee_8003A5F4(uint8_t *object, int32_t a, int32_t b);
extern void InitCallee_800923E8(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
extern void InitCallee_80166BEC(SfAddress unused, uint8_t *light, uint32_t value);
extern void InitCallee_80017AD4(uint32_t *light, SfAddress frame, uint8_t enabled);
extern uint8_t InitGlobal_8012FB0C;

void InitFunction_082C4(uint8_t *object, int32_t mode)
{
    uint8_t *light;
    uint8_t *inner;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = 0xB;
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(SfAddress *)(object + 0x10) = 0;
    if (mode != 0x40) {
        *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0x18) = 0;
        *(int8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 9) = 0x17;
        object[0] &= 0xDF;
        InitCallee_8002DA48(*(SfAddress *)(object + 8) + 0xC, 0);
    } else {
        inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
        inner[8] |= 8;
        object[0] |= 0x20;
        *(int32_t *)(object + 4) = (*(int32_t *)(object + 4) & ~0xFF) | 0x12;
    }
    object[1] = 0;
    object[0] = (object[0] | 3) & 0xB7;
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0x800, 1);
    InitCallee_800923E8(object, *(int32_t *)(uintptr_t)(*(SfAddress *)(object + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
    light = (uint8_t *)(uintptr_t)EGSMemMalloc(0x50);
    *(uint8_t **)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 0x24) = light;
    InitCallee_80166BEC((SfAddress)object, light, 0xFF);
    InitCallee_80017AD4((uint32_t *)light, *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    if (mode != 0x40)
        *(int32_t *)(light + 4) |= 2;
}

void NIGHTVISIONObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNightVisionGobjID;
    gNightVisionGobjID = id;
    gobj[0x27] = 0;
    gobj[0x24] &= 0xFD;
}
