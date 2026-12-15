/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU.OVL +0x829C: iMenuStop (1,092 bytes). Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). (Grouping with iCreateMultiString and iMenuGenericStart would be whole-allocation exact, 2,352 bytes, but iMenuGenericStart carries the jump-table .rdata and the gate allows rdata_address only on the first function of a source.) */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0805C). iMenuStop: MENU overlay shutdown (leave handlers, poly/window cleanup, VRAM page restore, back to interface mode 1). SF3 poly ranges +0xCD8, fade block +0xD58, extra VRAM page 0x1D. Renamed labels: D_8011F1E0->D_80121F14, D_80136B4C->D_8013A6E0, D_80142188->D_80146988, D_801423FC->D_80146C34, D_8014AC48->D_8014F6C8, D_8014AEEC->D_8014F974, MenuCallee_801434C8->iMenuPopMenu, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_80120906->MenuGlobal_80123666, MenuGlobal_8014AC30->MenuGlobal_8014F6B0, MenuGlobal_8014AC34->MenuGlobal_8014F6B4, MenuGlobal_8014AC38->MenuGlobal_8014F6B8, MenuGlobal_8014AC3C->MenuGlobal_8014F6BC, MenuGlobal_8014AEE4->MenuGlobal_8014F96C, MenuGlobal_8014B1B4->MenuGlobal_8014FC44. */
/* iMenuStop: MENU overlay shutdown: forces the interface off, plays the exit cue, removes the pending query string, runs the current mode's leave handler (or the highlighted item's when on the top menu) once the change delay has elapsed, deletes every menu poly from the text camera, removes the four text windows, frees the packet area, pops the system state, restores the saved background, restreams any VRAM pages the menu evicted, and returns the interface to mode 1. */
void iMenuStop(void) {
    extern uint8_t *MenuGlobal_80117688[];
    extern int32_t MenuGlobal_8014FC44[];
    extern char D_80146C34[];
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014F974[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern int32_t MenuGlobal_8014F6B0;
    extern int32_t MenuGlobal_8014F6B4;
    extern int32_t MenuGlobal_8014F6B8;
    extern int32_t MenuGlobal_8014F6BC;
    extern int32_t MenuGlobal_8014F96C;
    extern int32_t D_8014F6C8;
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
    if (MenuGlobal_8014FC44[0] != -1) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014FC44[0], D_80146C34));
        MenuGlobal_8014FC44[0] = -1;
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
        else if (mode == 0 && modes[D_8014F974[mCurItem]].leave != 0)
            modes[D_8014F974[mCurItem]].leave(0xE);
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
    for (p = base + (0x69D0 + SF3_PAL_MENU_DELTA_B); p < base + (0x6C10 + SF3_PAL_MENU_DELTA_B); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + (0x6C10 + SF3_PAL_MENU_DELTA_B));
    for (p = base + (0x1E290 + SF3_PAL_MENU_DELTA_B); p < base + (0x1E2B0 + SF3_PAL_MENU_DELTA_B); p += 0x20)
        EGSDisplayDeletePoly(cam, p);
    TextRemoveWindowNow(MenuGlobal_8014F6B0);
    TextRemoveWindowNow(MenuGlobal_8014F6B4);
    TextRemoveWindowNow(MenuGlobal_8014F6B8);
    TextRemoveWindowNow(MenuGlobal_8014F6BC);
    MenuGlobal_8014F96C = -1;
    mMenuChangeTime = -1;
    TextActivateAllWindows(1);
    EGSDisplayPacketAreaFree();
    SysStatePop();
    DrawSync(0);
    LoadImage(D_80146988, base + (0x1E2B0 + SF3_PAL_MENU_DELTA_B));
    if (D_8014F6C8 & 0x80) {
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
    if (D_8014F6C8 & 0x40) {
        StreamVramPage(0xE, 0);
        StreamVramPage(0xF, 0);
        StreamVramPage(0x1D, 0);
        StreamVramPage(0x1E, 0);
    }
    MenuGlobal_80123666 = (MenuGlobal_80123666 | 1) & ~0x80;
    InterfaceSetMode(0, 1);
}
