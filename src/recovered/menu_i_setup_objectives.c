/* SF3 retail BIN/MENU.OVL +0x5EDC..+0x644C: iSetupObjectives (744 bytes), iSetupParameters (508) and MenuFunction_063C0 (140), linked as one 1,392-byte .text that is exactly the retail allocation. */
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

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iSetupParameters, SF2 branch claude/sf2-match-ovl 87b658e). Objective message table at gObjectives+0xF0 (SF2 +0xE0). Renamed labels: D_8014B01C->D_8014FAA4, D_8014B4E8->D_8014FF70, D_8014B61C->D_801500A8, D_8014B620->D_801500AC, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014FBB8[];
    extern uint8_t *gObjectives;
    extern char *D_801500A8;
    extern char *D_801500AC;
    extern char *D_8014FF70;
    extern int32_t D_8014FAA4;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014FBB8;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_801500A8;
    e->data = src;
    src += 4;
    e++;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && !(*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            e->type = 1;
            e->text = (char **)(gObjectives + 0xf0) + i;
            e->data = src;
            src += 8;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && (*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            if (n == 0) {
                e->type = 0;
                e->text = &D_801500AC;
                e->data = src;
                src += 4;
                e++;
            }
            e->type = 1;
            e->text = (char **)(gObjectives + 0xf0) + i;
            e->data = src;
            src += 8;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->type = 1;
        e->text = &D_8014FF70;
        e->data = src;
        e++;
    }
    D_8014FAA4 = e - mGenericMenuEntries;
}

/* SF3 MENU +0x63C0: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_06178) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the menu-global flag at +16000 (SF2: +13672).
 * Renamed SF2-address labels: D_8014B03C->D_8014FAC4, MenuGlobal_80114920->MenuGlobal_80117688, MenuSource_8014B128->MenuSource_8014FBB8. */

/* MenuFunction_063C0: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
void MenuFunction_063C0(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80117688;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern int32_t D_8014FAC4;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80117688 + 16000) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014FBB8[i];
        }
        m[3].c = &MenuSource_8014FBB8[3];
        m[3].a = 0;
        D_8014FAC4 = 4;
        m[3].b = &gBriefings[4];
    }
}
