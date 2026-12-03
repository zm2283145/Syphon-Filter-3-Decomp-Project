/* SF3 retail BIN/INIT.OVL +0xF960: InitFunction_0F6EC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round87.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_0F6EC(void)
{
    extern int32_t InitGlobal_8012272C;
    extern volatile uint8_t InitArray_80140310;
    extern uint8_t InitArray_80140340;
    int32_t outer;
    int32_t offset;
    int32_t inner;
    InitGlobal_8012272C = 0;
    outer = 0;
    offset = 0;
    do {
        int32_t cell;
        inner = 0;
        cell = offset;
        do {
            *(volatile int32_t *)(&InitArray_80140310 + cell) = 0;
            *(int32_t *)(&InitArray_80140340 + offset) = 0;
            cell += 0x30;
        } while (++inner <= 0);
        outer++;
        offset += 0x3C;
    } while (outer < 6);
}
