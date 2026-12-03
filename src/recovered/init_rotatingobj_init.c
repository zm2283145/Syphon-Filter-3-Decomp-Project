/* SF3 retail BIN/INIT.OVL +0x8BA4: ROTATINGObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round128.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void ROTATINGObjInit(uint8_t *object)
{
    typedef struct EffectRecord {
        uint8_t pad[0x4A];
        int16_t effect;
        uint8_t tail[76 - 0x4C];
    } EffectRecord;
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t zero);
    extern void InitCallee_801644AC(uint8_t *object, int32_t a, int32_t b, int32_t c);
    extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_8003A5F4(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_800923E8(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t zero);
    extern SfAddress InitGlobal_80121BFC;
    extern uint8_t InitGlobal_8012FB0C;
    int32_t effect = ((EffectRecord *)(uintptr_t)InitGlobal_80121BFC)[*(int16_t *)(object + 2)].effect;
    object[0x26] = 0;
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    InitCallee_8004E24C(object, &InitGlobal_8012FB0C, 0);
    *(int16_t *)(*(SfAddress *)(object + 0x18) + 8) = 0x7FFF;
    object[0] &= 0x3F;
    if (effect == 0) {
        object[0] &= 0xFE;
    } else {
        object[0] |= 1;
    }
    *(uint8_t *)(*(SfAddress *)(object + 8) + 9) = 0x40;
    InitCallee_801644AC(object, 0x20, 0x20, 0x20);
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0x800, 1);
    InitCallee_800923E8(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         0x666, 0x1000, 0x800, 0);
}
