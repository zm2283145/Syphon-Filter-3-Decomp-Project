/* PAL member of src/recovered/menu2_i_setup_objectives.c, adapted from SF2 overlay_sweep_round11.c (MIT). */
#include <stdint.h>

void MenuFunction_06010(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern int32_t D_8014F5C0;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80117688 + (0x3E80 + SF3_PAL_MENU_DELTA_A)) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014F6A8[i];
        }
        m[3].c = &MenuSource_8014F6A8[3];
        m[3].a = 0;
        D_8014F5C0 = 4;
        m[3].b = &gBriefings[4];
    }
}
