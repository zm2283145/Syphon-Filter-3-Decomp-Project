/* SF3 retail BIN/MENU2.OVL +0x4EC8..+0x53B8: iWeaponLoader (484 bytes) and iSetupWeapon (628) precede MenuFunction_05500 (152) in this source: the 1,264-byte .text is exactly the retail allocation. iWeaponLoader and iSetupWeapon are the MENU placements (src/recovered/menu_menu_function_05500.c, from SF2 src/recovered/overlay_sweep_round14.c, MIT) with the MENU2 data; MENU2 streams 0xC000-byte weapon picture blocks (MENU 0x17000). */
#include "sf2/recovered.h"

/* iWeaponLoader, MENU2 placement of the MENU routine: chained weapon picture loader passed by iSetupWeapon as its stream callback. MENU2 stream size 0xC000 (MENU 0x17000). Renamed labels: D_80146D08->D_80146CC0, D_80146D14->D_80146CCC, MenuFunction_00F2C->iMenuSetupTextPointers, MenuGlobal_8014F6C4->MenuGlobal_8014F1EC. */
/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede MenuFunction_05500 (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05098, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift); 40 pictures (SF2 34), special id 0x20 (SF2 0x17), 3000-byte palette copy +0xC20 -> +0x3B00 (SF2 2500, +0xAF0 -> +0x3200). Name from the SF2 SYPHON.MAP (iWeaponLoader). Renamed SF2-address labels: D_8013E6AA->D_80142EAA, D_801424E8->D_80146CC0, D_801424F4->D_80146CCC, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC. */
/* iWeaponLoader: Chained menu picture loader. For an index below 40 it uploads the picture already streamed into the work buffer (MenuGlobal_80117688+0x6C74) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 40 and above it copies the buffer into the palette area, runs iMenuSetupTextPointers over the 40 entries and sets flag 0x40. */
void iWeaponLoader(uint32_t index)
{
    struct HogName { int32_t word[3]; };
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F1EC;
    extern uint16_t POSITION;
    extern uint16_t D_80142EAA;
    extern struct HogName D_80146CC0;
    extern char D_80146CCC[];
    extern int32_t MenuFunction_01F44(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iMenuSetupTextPointers(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80117688;
    uint8_t *buffer = base + 0x6c74;
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 40) {
        sprite = base + 0x1dccc + index * 44;
        first = MenuFunction_01F44(0);
        texture[0] = buffer;
        EGSTextureCreate(texture);
        EGSTextureCreateSprite(texture, sprite, POSITION + 0x27, D_80142EAA - 0x56, 0, 0);
        EGSTextureLoad(texture);
        *(int32_t *)(sprite + 0x24) = 3;
        DrawSync(0);
        if (MenuGlobal_8014F1EC & 0x40)
            return;
        index++;
        do {
            id = MenuFunction_01F44(index);
            if (id != first) {
                if (id == 0x20)
                    *(struct HogName *)name = D_80146CC0;
                else
                    MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)buffer, 0xc000, index, (SfAddress)iWeaponLoader);
            } else
                ok = StreamHogBlock(D_80146CCC, (SfAddress)buffer, 0xc000, -1, (SfAddress)iWeaponLoader);
            if (!ok)
                return;
            index++;
        } while (id != first);
    } else {
        EGSMiscMemcpy(base + 0xc20, buffer, 0xbb8);
        iMenuSetupTextPointers(0x28, base + 0x3b00, base + 0xc20);
        MenuGlobal_8014F1EC |= 0x40;
    }
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05284, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift). Name from the SF2 SYPHON.MAP (iSetupWeapon). Renamed SF2-address labels: D_801424F4->D_80146CCC, D_801471E8->iWeaponLoader, D_8014AC48->D_8014F6C8, D_8014AFBC->D_8014FA44, D_8014B4E8->D_8014FF70, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC, MenuSource_8014B128->MenuSource_8014FBB8. */
/* iSetupWeapon: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014FBB8 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader iWeaponLoader as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void iSetupWeapon(void);


void MenuFunction_05500(void);

/* iSetupWeapon, MENU2 placement of the MENU routine. MENU2 stream size 0xC000 (MENU 0x17000). Renamed labels: D_80146D14->D_80146CCC, MenuGlobal_8014F6C4->MenuGlobal_8014F1EC, D_8014F6C8->D_8014F1F0, D_8014FA44->D_8014F540, D_8014FF70->D_8014FA60, MenuSource_8014FBB8->MenuSource_8014F6A8. */
/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede MenuFunction_05500 (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05098, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift); 40 pictures (SF2 34), special id 0x20 (SF2 0x17), 3000-byte palette copy +0xC20 -> +0x3B00 (SF2 2500, +0xAF0 -> +0x3200). Name from the SF2 SYPHON.MAP (iWeaponLoader). Renamed SF2-address labels: D_8013E6AA->D_80142EAA, D_801424E8->D_80146D08, D_801424F4->D_80146CCC, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC. */
/* iWeaponLoader: Chained menu picture loader. For an index below 40 it uploads the picture already streamed into the work buffer (MenuGlobal_80117688+0x6C74) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 40 and above it copies the buffer into the palette area, runs MenuFunction_00F2C over the 40 entries and sets flag 0x40. */
void iWeaponLoader(uint32_t index);


/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_05284, SF2 637040a). SF3 picture work buffer at MenuGlobal+0x6C74 (SF2 +0x5F9C) and sprite records at +0x1DCCC (SF2 +0x1CFF4) (the +0xCD8 menu-area shift). Name from the SF2 SYPHON.MAP (iSetupWeapon). Renamed SF2-address labels: D_801424F4->D_80146CCC, D_801471E8->iWeaponLoader, D_8014AC48->D_8014F1F0, D_8014AFBC->D_8014F540, D_8014B4E8->D_8014FA60, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC44->MenuGlobal_8014F1EC, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iSetupWeapon: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014F6A8 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader iWeaponLoader as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void iSetupWeapon(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014F6A8[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80117688;
    extern uint32_t MenuGlobal_8014F1EC;
    extern uint32_t D_8014F1F0;
    extern int32_t D_8014F540;
    extern uint8_t D_8014FA60[];
    extern char D_80146CCC[];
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
            e->c = &MenuSource_8014F6A8[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014F540 = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014F1EC & 0x40)) {
            sprite = MenuGlobal_80117688 + 0x1dccc;
            D_8014F1F0 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014F1EC &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0xc000, 0, (SfAddress)iWeaponLoader);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_80146CCC, (SfAddress)(MenuGlobal_80117688 + 0x6c74), 0xc000, -1, (SfAddress)iWeaponLoader))
            MenuGlobal_8014F1EC |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014FA60;
        mGenericMenuEntries[0].c = MenuSource_8014F6A8;
        D_8014F540 = 1;
    }
}

void MenuFunction_05500(void);

void MenuFunction_05500(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + 0x1DC74;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + 0x1DC9C) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + 0x1DCC8) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}
