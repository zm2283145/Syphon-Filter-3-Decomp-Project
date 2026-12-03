/* SF3 retail BIN/INIT.OVL +0xAB74: InitFunction_0A9B0. Ported from the SF2 recovered
 * src/recovered/overlay_init_round18.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_0A9B0(uint8_t use_alternate)
{
    extern uint8_t initBuffer_80115FD8;
    extern uint8_t initBuffer_80116270;
    extern uint8_t initBuffer_8012D3C8;
    extern void InitCallee_8002DF84(void *dest, void *src, int32_t count);
    if (use_alternate) {
        InitCallee_8002DF84(&initBuffer_80115FD8, &initBuffer_8012D3C8, 0);
    } else {
        InitCallee_8002DF84(&initBuffer_80116270, &initBuffer_8012D3C8, 0xA5);
    }
}
