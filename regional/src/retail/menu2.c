/* SF3 unit: menu2_function_05500 | iWeaponLoader */
#include "sf3/menu_peer_names.h"
/* PAL adaptation of src/recovered/menu2_function_05500.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU2.OVL +0x4EC8..+0x53B8: iWeaponLoader (484 bytes) and iSetupWeapon (628) precede iMapLoadingDone (152) in this source: the 1,264-byte .text is exactly the retail allocation. iWeaponLoader and iSetupWeapon are the MENU placements (src/recovered/menu_menu_function_05500.c, from SF2 src/recovered/overlay_sweep_round14.c, MIT) with the MENU2 data; MENU2 streams 0xC000-byte weapon picture blocks (MENU 0x17000). */
#include "sf2/recovered.h"

/* iWeaponLoader, MENU2 placement of the MENU routine: chained weapon picture loader passed by iSetupWeapon as its stream callback. MENU2 stream size 0xC000 (MENU 0x17000). Renamed labels: D_80146D08->D_80146CC0, D_80146D14->D_80146CCC, MenuFunction_00F2C->iMenuSetupTextPointers, MenuGlobal_8014F6C4->MenuGlobal_8014F1EC. */
/* iWeaponLoader (MENU +0x5264, 492 bytes) and iSetupWeapon (+0x5450, 636 bytes) precede iMapLoadingDone (+0x56CC, 152 bytes) in this source: the 1,280-byte .text is exactly the retail allocation 0x5264-0x5764. */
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
    extern int32_t iGetWeaponID(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iMenuSetupTextPointers(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80117688;
    uint8_t *buffer = base + (0x6c74 + SF3_PAL_MENU_DELTA_B);
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 40) {
        sprite = base + (0x1dccc + SF3_PAL_MENU_DELTA_B) + index * 44;
        first = iGetWeaponID(0);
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
            id = iGetWeaponID(index);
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
        EGSMiscMemcpy(base + 0xc84, buffer, 3137);
        iMenuSetupTextPointers(0x28, base + (0x3b00 + 0x28c), base + 0xc84);
        MenuGlobal_8014F1EC |= 0x40;
    }
}

/* SF3 unit: menu2_i_draw_instructions | iDrawInstructions */
/* PAL adaptation of src/recovered/menu2_i_draw_instructions.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU2.OVL +0xE7C: iDrawInstructions. Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). Same C as MENU iDrawInstructions (src/recovered/menu_menu_map_section_0e38.c) with the MENU2 data addresses. */
#include "sf2/recovered.h"

void iDrawInstructions(int32_t first, int32_t second)
{
    typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; } TextRect;
    extern int32_t TextAddString(int32_t window, char *text, int32_t x, int32_t font);
    extern void TextStringMakeNoise(int32_t string, int32_t on);
    extern void TextStringLength(int32_t string, int32_t on);
    extern TextRect *TextStringRect(int32_t string, int32_t which);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    extern int32_t MenuGlobal_80117688;
    extern char MenuInstructionFormat_80146C28[];
    extern int32_t MenuGlobal_8014F1E0;
    extern int32_t MenuGlobal_8014F654[];
    extern int32_t MenuGlobal_8014F658;
    extern char *MenuInstructionText_8014FB48[];
    int32_t *shown = MenuGlobal_8014F654;
    char buffer[40];
    char *text;
    int32_t font;
    int32_t string;
    TextRect *rect;

    if (*shown != first || MenuGlobal_8014F658 != second) {
        *shown = first;
        MenuGlobal_8014F658 = second;
        if (MenuGlobal_8014F1E0 != -1) {
            register int32_t none __asm__("$3") = 10;
            if (first == none) {
                TextRemoveWindow(MenuGlobal_8014F1E0);
            } else {
                TextRemoveWindowNow(MenuGlobal_8014F1E0);
            }
        }
        if (first != 10) {
            text = MenuInstructionText_8014FB48[first];
            if (second != 10) {
                sprintf(buffer, MenuInstructionFormat_80146C28, text, MenuInstructionText_8014FB48[second]);
            } else {
                strcpy(buffer, text);
            }
            font = MenuGlobal_80117688 + (0x5820 + PAL_INSTRUCTION_SHIFT);
            TextSetWindowJustification(MenuGlobal_8014F1E0, 0);
            TextSetWindowColor(MenuGlobal_8014F1E0, 0x82, 0xA0, 0xC8);
            string = TextAddString(MenuGlobal_8014F1E0, buffer, -1, font);
            TextStringMakeNoise(string, 1);
            TextStringLength(string, 1);
            if (first == 9) {
                TextMoveString(string, 0x60, 0x58);
            } else {
                rect = TextStringRect(string, 0);
                if (rect->h >= 13) {
                    TextMoveString(string, rect->x + rect->w / 2, rect->y - 8);
                }
            }
        }
    }
}

/* SF3 unit: menu2_i_menu_stop | iMenuStop */
/* PAL adaptation of src/recovered/menu2_i_menu_stop.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU2.OVL +0x7DFC: iMenuStop (1,092 bytes). Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0805C). iMenuStop, MENU2 placement (five item poly rows). Renamed labels: D_8011F1E0->D_80121F14, D_80136B4C->D_8013A6E0, D_80142188->D_80146988, D_801423FC->D_80146C34, D_8014AC48->D_8014F1F0, D_8014AEEC->D_8014F470, MenuCallee_801434C8->iMenuPopMenu, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuGlobal_8014AC34->MenuGlobal_8014F1DC, MenuGlobal_8014AC38->MenuGlobal_8014F1E0, MenuGlobal_8014AC3C->MenuGlobal_8014F1E4, MenuGlobal_8014AEE4->MenuGlobal_8014F468, MenuGlobal_8014B1B4->MenuGlobal_8014F734. */
/* iMenuStop: MENU overlay shutdown: forces the interface off, plays the exit cue, removes the pending query string, runs the current mode's leave handler (or the highlighted item's when on the top menu) once the change delay has elapsed, deletes every menu poly from the text camera, removes the four text windows, frees the packet area, pops the system state, restores the saved background, restreams any VRAM pages the menu evicted, and returns the interface to mode 1. */
void iMenuStop(void) {
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t MenuGlobal_8014F734[];
    extern char D_80146C34[];
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F470[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern int32_t MenuGlobal_8014F1D8;
    extern int32_t MenuGlobal_8014F1DC;
    extern int32_t MenuGlobal_8014F1E0;
    extern int32_t MenuGlobal_8014F1E4;
    extern int32_t MenuGlobal_8014F468;
    extern int32_t D_8014F1F0;
    extern int16_t D_80121F14;
    extern uint8_t D_8013A6E0[];
    extern uint16_t MenuGlobal_80123666;
    extern uint8_t D_80146988[];
    extern void iMenuPopMenu(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextActivateAllWindows(int32_t on);
    extern void SysStatePop(void);
    extern void LoadImage(void *rect, void *src);
    extern void StreamVramPage(int32_t page, int32_t bank);
    uint8_t *base;
    uint8_t *p;
    uint8_t *cam;
    int32_t i;
    int32_t mode;
    struct SF2MenuMode32 *modes;

    base = MenuGlobal_80117688[0];
    InterfaceForceOff(0, 1);
    SysPlaySong(5, 2, 0, 0);
    if (MenuGlobal_8014F734[0] != -1) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014F734[0], D_80146C34));
        MenuGlobal_8014F734[0] = -1;
    }
    if (gSystemTick[0] >= mMenuChangeTime) {
        mode = mMenuMode;
        if (mode == 5) {
            iMenuPopMenu();
            mode = mMenuMode;
        }
        modes = mMenuModes;
        if (modes[mode].leave != 0)
            modes[mode].leave(0xE);
        else if (mode == 0 && modes[D_8014F470[mCurItem]].leave != 0)
            modes[D_8014F470[mCurItem]].leave(0xE);
    }
    cam = (uint8_t *)gTextCamera;
    MenuGlobal_80117688[0] = 0;
    for (p = base + (0x59B0 + SF3_PAL_MENU_DELTA_B); p < base + (0x5F50 + SF3_PAL_MENU_DELTA_B); p += 0x30)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (0x5F50 + SF3_PAL_MENU_DELTA_B); p < base + (0x64F0 + SF3_PAL_MENU_DELTA_B); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (0x64F0 + SF3_PAL_MENU_DELTA_B); p < base + (0x6820 + SF3_PAL_MENU_DELTA_B); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (0x6820 + SF3_PAL_MENU_DELTA_B); p < base + (0x69D0 + SF3_PAL_MENU_DELTA_B); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (0x69D0 + SF3_PAL_MENU_DELTA_B); p < base + (0x6BB0 + SF3_PAL_MENU_DELTA_B); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + (0x6C10 + SF3_PAL_MENU_DELTA_B));
    for (p = base + (0x1E290 + SF3_PAL_MENU_DELTA_B); p < base + (0x1E2B0 + SF3_PAL_MENU_DELTA_B); p += 0x20)
        EGSDisplayDeletePoly(cam, p);
    TextRemoveWindowNow(MenuGlobal_8014F1D8);
    TextRemoveWindowNow(MenuGlobal_8014F1DC);
    TextRemoveWindowNow(MenuGlobal_8014F1E0);
    TextRemoveWindowNow(MenuGlobal_8014F1E4);
    MenuGlobal_8014F468 = -1;
    mMenuChangeTime = -1;
    TextActivateAllWindows(1);
    EGSDisplayPacketAreaFree();
    SysStatePop();
    DrawSync(0);
    LoadImage(D_80146988, base + (0x1E2B0 + SF3_PAL_MENU_DELTA_B));
    if (D_8014F1F0 & 0x80) {
        for (i = 0; i < 3; i++) {
            if (D_8013A6E0[i])
                StreamVramPage(i, 0);
            else if (D_8013A6E0[i + 6])
                StreamVramPage(i + 6, 0);
            else if (D_80121F14 >= 2) {
                if (D_8013A6E0[i + 0x20])
                    StreamVramPage(i, 1);
                else if (D_8013A6E0[i + 0x26])
                    StreamVramPage(i + 6, 1);
            }
        }
    }
    if (D_8014F1F0 & 0x40) {
        StreamVramPage(0xE, 0);
        StreamVramPage(0xF, 0);
        StreamVramPage(0x1D, 0);
        StreamVramPage(0x1E, 0);
    }
    MenuGlobal_80123666 = (MenuGlobal_80123666 | 1) & ~0x80;
    InterfaceSetMode(0, 1);
}

/* SF3 unit: menu2_i_menu_text_finally_here | iMenuTextFinallyHere */
/* PAL adaptation of src/recovered/menu2_i_menu_text_finally_here.c. Address notes refer to the US source. */
#include "sf2/recovered.h"

void iMenuTextFinallyHere(void)
{
    struct SF2Font16 {
        uint32_t word[4];
    };
    extern uint8_t gInterface[];
    extern char *mMenuStringTable[];
    extern int32_t mMainMenuWindow;
    extern struct SF2MenuEntry12 {
        int32_t value;
        char **text;
        int32_t *string;
    } mMainMenuEntries[];
    extern uint8_t gMultiPlayerFlag;
    extern int32_t mMenuMode;
    extern uint32_t mMenuChangeTime;
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    extern void iMenuSetupTextPointers(int32_t count, char **table, uint8_t *base);
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern void TextSetStringSpeed(int32_t string, int32_t speed);
    extern void iMenuStop(void);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void iMenuAbortGame(void);
    extern void iChangeMain(int32_t item);
    extern int32_t TextStringLength(int32_t string, int32_t on);
    uint8_t *base = (uint8_t *)*(SfAddress *)(gInterface + 0x21c);
    struct SF2Font16 *font = (struct SF2Font16 *)(base + (0x3ba0 + 0x28c));
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + (0x6c74 + SF3_PAL_MENU_DELTA_B), 801);
    iMenuSetupTextPointers(120, mMenuStringTable, base);
    entry = mMainMenuEntries;
    for (i = 0; i < 5; i++, entry++) {
        *entry->string = TextAddString(mMainMenuWindow, *entry->text, -1, font);
        if (*entry->string == -1) {
            iMenuStop();
            break;
        }
        TextSetStringSpeed(*entry->string, 2048);
        font += TextStringLength(*entry->string, 1);
    }
    if (gMultiPlayerFlag) {
        mMenuMode = 5;
        iMenuQuery(76, 2, 0, iMenuAbortGame);
    } else {
        mSelectionRect.current[0] = PAL_SELECTION_LEFT;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

/* SF3 unit: menu2_preinitialize_map | iPreinitializeMap */
/* PAL adaptation of src/recovered/menu2_preinitialize_map.c. Address notes refer to the US source. */
/* PAL retail MENU2 +0x54D0. */
#define MAP_TEXT_COUNT 5
#define MAP_STREAM_CAPACITY 0xC000
#include "menu_map_initializer.inc"

