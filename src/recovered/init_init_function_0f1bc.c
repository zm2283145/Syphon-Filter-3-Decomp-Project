/* SF3 retail BIN/INIT.OVL +0xF430: InitFunction_0F1BC. Ported from the SF2 recovered
 * src/recovered/overlay_init_round8.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

SfAddress InitFunction_0F1BC(void)
{
    extern void InitCallee_8016DDE0(SfAddress object);
    SfAddress object = EGSMemMalloc(0x1D44);
    InitCallee_8016DDE0(object);
    return object;
}
