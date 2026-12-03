/* SF3 retail BIN/INIT.OVL +0x2FB4: InitFunction_030A8. Ported from the SF2 recovered
 * src/recovered/overlay_init_round30.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitFunction_030A8(void)
{
    extern SfAddress initObject_80122430;
    extern int16_t initResult_8012242C;
    extern void InitCallee_80017C50(int16_t a, int16_t b);
    extern int32_t InitFunction_0304C(void);
    extern void InitCallee_80017C60(int16_t a);
    SfAddress object = initObject_80122430;
    int32_t result;
    InitCallee_80017C50(*(int16_t *)(uintptr_t)(object + 0x4E),
                          *(int16_t *)(uintptr_t)(object + 0x50));
    result = InitFunction_0304C();
    initResult_8012242C = result;
    InitCallee_80017C60((int16_t)result);
}
