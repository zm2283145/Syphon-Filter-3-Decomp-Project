/* SF3 retail BIN/INIT.OVL +0x7750: HELICOPTERObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round129.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void HELICOPTERObjInit(uint8_t *object, int32_t mode)
{
    extern void InitCallee_80161B70(int16_t id, int32_t zero);
    extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t mode);
    extern int32_t InitCallee_80164824(uint8_t *object);
    extern void InitCallee_8002DA48(uint8_t *value, int32_t zero);
    extern void InitCallee_80068D78(uint8_t *object, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void InitCallee_8003A5F4(uint8_t *object, int32_t value, int32_t flag);
    extern void InitCallee_800923E8(uint8_t *object, int32_t value, int32_t constant,
                                     int32_t step, int32_t limit, int32_t extra);
    extern void InitCallee_80164DFC(uint8_t *object);
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = 0x11;
    *(SfAddress *)(object + 0x10) = 0;
    InitCallee_8004E24C(object, (void *)(uintptr_t)*(SfAddress *)(object + 0x14), 3);
    object[0x24] = (object[0x24] | 0x10) & 0x7F;
    object[0] &= 0x17;
    if ((uint8_t)InitCallee_80164824(object) != 0) {
        object[1] |= 0x80;
    } else {
        object[1] &= 0x7F;
    }
    InitCallee_8002DA48((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC), 0);
    InitCallee_80068D78(object, 0, 0, 0, 0);
    InitCallee_8003A5F4(object, 0xA000, 1);
    InitCallee_800923E8(object, *(int32_t *)(*(SfAddress *)(object + 0xC) + 4),
                         -1, 0x800, -1, 0xC00);
    if (mode == 0x2D) InitCallee_80164DFC(object);
}
