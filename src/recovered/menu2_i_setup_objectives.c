/* SF3 retail BIN/MENU2.OVL +0x5B2C..+0x609C: iSetupObjectives (744 bytes), iSetupParameters (508) and MenuFunction_06010 (140), linked as one 1,392-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05C94, SF2 637040a). SF3 objective arrays have 11 entries, so the name words start at gObjectives+0xA4 (SF2 +0x98). Renamed SF2-address labels: D_8014AFFC->D_8014F580, D_8014B4E8->D_8014FA60, D_8014B610->D_8014FB8C, D_8014B614->D_8014FB90, D_8014B618->D_8014FB94, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupObjectives: Objectives menu list builder. Writes a header entry (D_8014FB8C) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_8014FB90 header before the first) and failed ones (active and failed; a D_8014FB94 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014FA60 placeholder is used. The entry count is stored in D_8014F580. */
void iSetupObjectives(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x94]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern Obj *gObjectives;
    extern uint8_t D_8014FB8C[];
    extern uint8_t D_8014FB90[];
    extern uint8_t D_8014FB94[];
    extern uint8_t D_8014FA60[];
    extern int32_t D_8014F580;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014F6A8;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8014FB8C;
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
                e->b = D_8014FB90;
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
                e->b = D_8014FB94;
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
        mGenericMenuEntries[1].b = D_8014FA60;
        mGenericMenuEntries[1].c = src;
    }
    D_8014F580 = e - mGenericMenuEntries;
}

/* SF3 port of SF2 src/recovered/overlay_claude_co2.c (iSetupParameters, SF2 branch claude/sf2-match-ovl 87b658e). Objective message table at gObjectives+0xF0 (SF2 +0xE0). Renamed labels: D_8014B01C->D_8014F5A0, D_8014B4E8->D_8014FA60, D_8014B61C->D_8014FB98, D_8014B620->D_8014FB9C, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014F6A8[];
    extern uint8_t *gObjectives;
    extern char *D_8014FB98;
    extern char *D_8014FB9C;
    extern char *D_8014FA60;
    extern int32_t D_8014F5A0;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014F6A8;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_8014FB98;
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
                e->text = &D_8014FB9C;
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
        e->text = &D_8014FA60;
        e->data = src;
        e++;
    }
    D_8014F5A0 = e - mGenericMenuEntries;
}

/* SF3 MENU2 +0x6010: ported from SF2 src/recovered/overlay_sweep_round11.c (menu_06178) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 tests the menu-global flag at +16000 (SF2: +13672).
 * Renamed SF2-address labels: D_8014B03C->D_8014F5C0, MenuGlobal_80114920->MenuGlobal_80117688, MenuSource_8014B128->MenuSource_8014F6A8. */

/* MenuFunction_06010: Fills the generic menu entries with the briefing pointers and menu source slots when the briefing menu is not already set up. */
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

    if (*(int32_t *)(MenuGlobal_80117688 + 16000) == 0) {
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
