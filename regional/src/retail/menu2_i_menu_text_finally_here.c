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
