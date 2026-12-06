/* SF3 retail BIN/MENU.OVL +0xE38. Name is a guess: map-section test (3 below Y -400,
 * otherwise the section from MENU+0x4E8). */
#include "sf2/recovered.h"

extern uint8_t *menuPlayerActor_8012D79C;
extern int32_t MenuMapSection_04E8(void);

int32_t MenuMapSection_0E38(void)
{
    SfOffset4 position = **(SfOffset4 **)(menuPlayerActor_8012D79C + 12);
    if ((int32_t)position.word[1] < -400) {
        return 3;
    }
    return MenuMapSection_04E8();
}

/* iDrawInstructions: SF3 retail BIN/MENU.OVL +0xE9C (444 bytes), grouped in this source with
 * MenuMapSection_0E38 so the emitted .text (100 + 444 = 544 bytes) is exactly the retail
 * allocation 0xE38-0x1058. Name from the SF2 SYPHON.MAP order (iLabs1WhichMap, iDrawInstructions,
 * iSetTargetRect; SF2 callers pass (first, second) with 10 meaning none); the existing MENU sources
 * already link it as iDrawInstructions at 0x801477EC. Own reconstruction (no SF2 source exists).
 * Shows the instruction line text[first] (or "text[first] / text[second]" through the format at
 * 0x80146C28) in window 0x8014F6B8 unless it is already showing; 10 removes it.
 * The constant 10 in the window-removal test takes $v1 in retail; the local register hint
 * (`register ... __asm__("$3")`) reproduces that allocation and emits no extra code. */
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
    extern int32_t mMenuWindowB8;
    extern int32_t MenuGlobal_8014FB60[];
    extern int32_t MenuGlobal_8014FB64;
    extern char *MenuInstructionText_80150058[];
    int32_t *shown = MenuGlobal_8014FB60;
    char buffer[40];
    char *text;
    int32_t font;
    int32_t string;
    TextRect *rect;

    if (*shown != first || MenuGlobal_8014FB64 != second) {
        *shown = first;
        MenuGlobal_8014FB64 = second;
        if (mMenuWindowB8 != -1) {
            register int32_t none __asm__("$3") = 10;
            if (first == none) {
                TextRemoveWindow(mMenuWindowB8);
            } else {
                TextRemoveWindowNow(mMenuWindowB8);
            }
        }
        if (first != 10) {
            text = MenuInstructionText_80150058[first];
            if (second != 10) {
                sprintf(buffer, MenuInstructionFormat_80146C28, text, MenuInstructionText_80150058[second]);
            } else {
                strcpy(buffer, text);
            }
            font = MenuGlobal_80117688 + 0x5820;
            TextSetWindowJustification(mMenuWindowB8, 0);
            TextSetWindowColor(mMenuWindowB8, 0x82, 0xA0, 0xC8);
            string = TextAddString(mMenuWindowB8, buffer, -1, font);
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