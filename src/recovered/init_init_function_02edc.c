/* SF3 retail BIN/INIT.OVL +0x2E3C: InitFunction_02EDC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round7.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_02EDC(void *object)
{
    extern uint8_t initData_80122404;
    extern uint8_t initData_801223FC;
    extern void InitCallee_8015F590(void *object, void *data);
    InitCallee_8015F590(object, &initData_80122404);
    InitCallee_8015F590(object, &initData_801223FC);
}
