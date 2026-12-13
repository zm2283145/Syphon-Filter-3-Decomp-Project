/* PAL member of src/recovered/menu_menu_function_05500.c, adapted from SF2 overlay_sweep_round14.c (MIT). */
#include "sf2/recovered.h"

extern void iWeaponLoader(uint32_t index);

void iSetupWeapon(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014FBB8[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F6C4;
    extern uint32_t D_8014F6C8;
    extern int32_t D_8014FA44;
    extern uint8_t D_8014FF70[];
    extern char D_80146D14[];
    extern int32_t WeaponGetNextID(uint8_t *gobj, int32_t id);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iWeaponLoader(uint32_t index);
    uint8_t *player = gPlayerInfo;
    Ent *e = mGenericMenuEntries;
    int32_t first;
    int32_t id;
    int32_t i;
    int32_t ok;
    uint8_t *sprite;
    char name[20];

    first = WeaponGetNextID(player, 0);
    id = first;
    if (WeaponNumAvailable(player)) {
        do {
            e->a = 0;
            e->b = gUseMsgs[gWeaponInfo[id].msg];
            e->c = &MenuSource_8014FBB8[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014FA44 = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014F6C4 & 0x40)) {
            sprite = MenuGlobal_80117688 + (0x1dccc + SF3_PAL_MENU_DELTA_B);
            D_8014F6C8 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014F6C4 &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80117688 + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0x17000, 0, (SfAddress)iWeaponLoader);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_80146D14, (SfAddress)(MenuGlobal_80117688 + (0x6c74 + SF3_PAL_MENU_DELTA_B)), 0x17000, -1, (SfAddress)iWeaponLoader))
            MenuGlobal_8014F6C4 |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014FF70;
        mGenericMenuEntries[0].c = MenuSource_8014FBB8;
        D_8014FA44 = 1;
    }
}
