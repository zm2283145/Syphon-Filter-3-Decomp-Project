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
