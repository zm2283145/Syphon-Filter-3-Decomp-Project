/* SF3 retail BIN/MENU2.OVL +0x77F8: iMenuTextFinallyHere. Same body as the MENU placement
 * (src/recovered/menu_i_menu_text_finally_here.c, ported from the SF2 reconstruction in
 * src/recovered/overlay_menu_ovlb7.c, MIT) with five main-menu items (MENU: six) and the
 * MENU2 data addresses. SF3 copies 776 words from +0x6C74, sets up 120 strings, places the
 * font at +0x3BA0 and asks query text 76 (SF2: 700, 0x5F9C, 118, 0x3288 and 75).
 * Exact at its own bytes; the standalone .text adds 4 alignment zero bytes past the retail
 * lease (padded row, flagged unowned_alignment_pad). */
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
    struct SF2Font16 *font = (struct SF2Font16 *)(base + 0x3ba0);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + 0x6c74, 776);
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
        mSelectionRect.current[0] = 4160;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}
