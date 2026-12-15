/* PAL adaptation of src/recovered/menu_menu_execute.c. Address notes refer to the US source. */
/* SF3 retail BIN/MENU.OVL +0x8BCC: MenuExecute (400 bytes), the per-frame menu update; its 400-byte .text is exactly the retail allocation (last routine of the MENU code). */
#include "sf3/recovered.h"

/* MenuExecute (SF2 SYPHON.MAP order name): per-frame menu update - starts the menu (saving the sound settings) before the first update tick, allocates the menu once, runs the mode update callback and the cursor/fade/plasma/joystick work. Renamed labels: menuNextUpdate_8014F468->menuNextUpdate_8014F96C, MenuCallee_8014E684->iMenuStart, MenuCallee_8014E2D4->iMenuAllocate, menuEndTime_8014F46C->menuEndTime_8014F970, MenuCallee_8014EC28->iMenuGenericStart, menuWord_8014F478->menuWord_8014F97C, MenuCallee_8014D33C->iMenuMoveCursor, MenuCallee_8014D66C->iMenuJoystickHandle, menuTables_8014F484->menuTables_8014F988. */
/* iMenuGenericStart (MENU2 +0x82D8, 1108 bytes) is grouped with MenuExecute (+0x872C, 348 bytes): the 1,456-byte .text is exactly the retail allocation 0x82D8-0x8888. */
/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (menu_0852C, SF2 637040a). Menu font at MenuGlobal+16000 (SF2 +13672). Name from the SF2 SYPHON.MAP (iMenuGenericStart, 1108 bytes). Renamed SF2-address labels: D_80142580->D_80146D58, D_8014AEEC->D_8014F470, D_8014B4D8->D_8014FA50, D_8014B578->D_8014FAF4, D_8014B580->D_8014FAFC, D_8014B5A8->D_8014FB24, D_8014B5C4->D_8014FB40, MenuGlobal_80114920->MenuGlobal_80117688, MenuGlobal_8014AC30->MenuGlobal_8014F1D8, MenuSource_8014B128->MenuSource_8014F6A8. */
/* iMenuGenericStart: MENU overlay mode text builder: clears the menu string-ticket pool, picks the current mode (or the mode mapped from the current item), runs its init hook when restarting, skips used font slots for mode 10, then for each entry from the start index builds one to three strings by entry type (plain, dashed, on/off or slider pairs via iCreateMultiString, fixed labels), adds them to the menu text window, records their tickets and advances the font cursor; it truncates the mode on a full window and finally runs the mode's done and enter hooks. */
void iMenuGenericStart(int32_t start);


// SYM menuTime_801223B8=0x801223B8
// SYM menuNextUpdate_8014F96C=0x8014F468
// SYM menuEndTime_8014F970=0x8014F46C
// SYM menuWord_8014F97C=0x8014F478
// SYM menuTables_8014F988=0x8014F484
// SYM menuFlag_801219AC=0x801219AC
// SYM menuBase_80117688=0x80117688
// SYM mCursorStep=0x8014F748
// SYM iMenuStart=0x8014E684
// SYM MenuCallee_80062D10=0x80062D10
// SYM iMenuAllocate=0x8014E2D4
// SYM iMenuGenericStart=0x8014EC28
// SYM iMenuMoveCursor=0x8014D33C
// SYM MenuCallee_800C54EC=0x800C54EC
// SYM iMenuJoystickHandle=0x8014D66C
// SYM MenuCallee_800AA6AC=0x800AA6AC
// SYM MenuCallee_8005DC60=0x8005DC60
typedef struct MenuSlotTable { uint8_t unknown0[24]; void (*update)(void); uint8_t unknown28[4]; } MenuSlotTable;
extern uint32_t menuTime_801223B8;
extern uint32_t menuNextUpdate_8014F96C;
extern uint32_t menuEndTime_8014F970;
extern int32_t menuWord_8014F97C;
extern MenuSlotTable menuTables_8014F988[];
extern int32_t menuFlag_801219AC;
extern SfAddress menuBase_80117688;
extern int32_t mCursorStep[2];
extern void iMenuStart(void);
extern void MenuCallee_80062D10(int32_t a, int32_t b);
extern void iMenuAllocate(void);
extern void iMenuGenericStart(int32_t a);
extern void iMenuMoveCursor(void);
extern void MenuCallee_800C54EC(uint8_t *fade);
extern void iMenuJoystickHandle(void);
extern void MenuCallee_800AA6AC(void);
extern void MenuCallee_8005DC60(void);

void MenuExecute(void)
{
    extern int32_t SysSoundGetMasterVolume(uint32_t index);
    extern int32_t SysSoundGetStereoFlag(void);
    extern int16_t D_8014F6CC, D_8014F6CE, palSavedVolume2, D_8014F6D0;
    uint8_t *fade;

    if (menuTime_801223B8 < menuNextUpdate_8014F96C) {
        iMenuStart();
        D_8014F6CC = SysSoundGetMasterVolume(0);
        D_8014F6CE = SysSoundGetMasterVolume(1);
        palSavedVolume2 = SysSoundGetMasterVolume(2);
        D_8014F6D0 = (uint8_t)SysSoundGetStereoFlag();
    }
    if (!menuFlag_801219AC) {
        MenuCallee_80062D10(0, 8);
        iMenuAllocate();
    }
    if (menuTime_801223B8 == menuEndTime_8014F970) {
        iMenuGenericStart(-1);
    } else if (menuEndTime_8014F970 < menuTime_801223B8) {
        if (menuTables_8014F988[menuWord_8014F97C].update)
            menuTables_8014F988[menuWord_8014F97C].update();
    }
    if (!(menuTime_801223B8 < menuNextUpdate_8014F96C)) {
        fade = (uint8_t *)(uintptr_t)(menuBase_80117688 + (0x1E6B0 + SF3_PAL_MENU_DELTA_B));
        if (mCursorStep[0] || mCursorStep[1])
            iMenuMoveCursor();
        MenuCallee_800C54EC(fade);
        if (*fade != 26)
            *fade = (*fade + 26) >> 1;
        iMenuJoystickHandle();
        MenuCallee_800AA6AC();
        MenuCallee_8005DC60();
    }
}
