/* SF3 retail BIN/INIT.OVL +0x5A38: AnimateLoadingScreen. Ported from the SF2 recovered
 * src/recovered/overlay_init_round130.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

int32_t AnimateLoadingScreen(uint8_t flag, void *screen)
{
    extern uint8_t InitGlobal_8016EE08;
    extern uint8_t InitGlobal_8016F1F8;
    extern uint8_t InitGlobal_8016F5E8;
    extern int32_t InitGlobal_80117478[];
    extern uint32_t InitGlobal_8016FA08[];
    extern uint8_t InitGlobal_8016FA38[];
    extern SfAddress InitGlobal_80122720;
    extern void InitCallee_8006496C(void *screen, int32_t kind, void *a, void *b);
    extern void InitCallee_80064B4C(void *screen, int32_t kind, int32_t value, void *b);
    extern void InitCallee_800A8984(int32_t value);
    extern void InitCallee_800129C8(SfAddress global, void *item);
    uint8_t *item;
    int32_t index;
    InitCallee_8006496C(screen, 0x15, &InitGlobal_8016EE08, &InitGlobal_8016F1F8);
    InitCallee_80064B4C(screen, 0x1B, 0x11, &InitGlobal_8016F5E8);
    if (flag != 0) return 1;
    {
        int32_t *status = InitGlobal_80117478;
        if (*status != -1) {
            InitCallee_800A8984(*status);
            *status = -1;
        }
    }
    {
        uint32_t *slot = InitGlobal_8016FA08;
        if (*slot != 0) InitCallee_800129C8(InitGlobal_80122720, slot);
    }
    item = InitGlobal_8016FA38;
    index = 0;
    do {
        if (*(uint32_t *)item != 0) {
            InitCallee_800129C8(InitGlobal_80122720, item);
        }
        index++;
        item += 0x18;
    } while (index < 5);
    return 1;
}
