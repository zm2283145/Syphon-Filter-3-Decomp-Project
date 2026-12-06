/* SF3 retail BIN/MENU.OVL +0x5EDC: iSetupObjectives. Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05C94, SF2 637040a). SF3 objective arrays have 11 entries, so the name words start at gObjectives+0xA4 (SF2 +0x98). Renamed SF2-address labels: D_8014AFFC->D_8014FA84, D_8014B4E8->D_8014FF70, D_8014B610->D_8015009C, D_8014B614->D_801500A0, D_8014B618->D_801500A4, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupObjectives: Objectives menu list builder. Writes a header entry (D_8015009C) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_801500A0 header before the first) and failed ones (active and failed; a D_801500A4 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014FF70 placeholder is used. The entry count is stored in D_8014FA84. */
void iSetupObjectives(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x94]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern Obj *gObjectives;
    extern uint8_t D_8015009C[];
    extern uint8_t D_801500A0[];
    extern uint8_t D_801500A4[];
    extern uint8_t D_8014FF70[];
    extern int32_t D_8014FA84;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014FBB8;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8015009C;
    e++;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && !(gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_801500A0;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_801500A4;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->a = 1;
        e++;
        mGenericMenuEntries[1].b = D_8014FF70;
        mGenericMenuEntries[1].c = src;
    }
    D_8014FA84 = e - mGenericMenuEntries;
}
