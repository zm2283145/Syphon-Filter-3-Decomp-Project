/* SF3 retail BIN/INIT.OVL +0x8E68: SNEAKFAILObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round106.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void SNEAKFAILObjInit(uint8_t *object, int32_t id)
{
    extern SfAddress InitGlobal_80121BFC;
    extern int16_t InitGlobal_8012237C;
    extern SfAddress InitGlobal_801222C0;
    extern int8_t InitGlobal_801222F0;
    extern void InitCallee_8002B608(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                                    int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int32_t value = *(int16_t *)(uintptr_t)(InitGlobal_80121BFC + id * 76 + 0x4A);
    int32_t selected = -1;
    InitGlobal_8012237C = id;
    if (value >= 0 && value < *(int32_t *)(uintptr_t)(InitGlobal_801222C0 + 0x18)) {
        selected = value;
    }
    InitGlobal_801222F0 = selected;
    object[0x27] = 0;
    object[0x24] &= 0xFD;
    InitCallee_8002B608(0x10, 5, InitGlobal_8012237C, InitGlobal_8012237C, 0, 0, 0, 0);
}
