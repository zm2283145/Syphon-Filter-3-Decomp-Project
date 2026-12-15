/* Localized PAL version of src/recovered/i_interface_countdown_display.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iInterfaceCountdownDisplay: SF2 SYPHON.MAP name (SF2 source sf2_i_interface_countdown_display.c, adapted: SF3 passes
 * the countdown record separately and samples "over 1200 ticks" before regenerating the text). Regenerates the countdown
 * text and creates or replaces its string; up to 1200 ticks it is drawn at full alert intensity (192,80,96), otherwise in
 * the interface colour (the IR colour in mode 1). sf_interface_ir_color_80121e50 is an AUTHORED name (3 colour bytes at
 * gp+1304, the counterpart of SF2's authored sf_interface_ir_color_8011f12c). */
void iInterfaceCountdownDisplay(uint8_t *iface, uint8_t *cd)
{
    extern void iInterfaceCountdownGenerateString(uint8_t *iface, uint8_t *cd, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, uint8_t *owner, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, uint8_t r, uint8_t g, uint8_t b);
    extern uint8_t sf_interface_ir_color_80121e50[3];
    char text[16];
    uint8_t calm = *(uint32_t *)(cd + 196) > 1200;

    iInterfaceCountdownGenerateString(iface, cd, text);
    if (*(int32_t *)(cd + 192) != -1) {
        *(int32_t *)(cd + 192) = TextReplaceString(*(int32_t *)(cd + 192), text);
    } else {
        *(int32_t *)(cd + 192) = TextAddPersistentString(text, cd, 400, 400);
        TextSetStringJustification(*(int32_t *)(cd + 192), 0);
    }
    if (calm) {
        if (*(int32_t *)(cd + 212) != 2) {
            *(int32_t *)(cd + 212) = 2;
            if (*(int32_t *)(iface + 100) == 1)
                TextSetStringIntensity(*(int32_t *)(cd + 192), sf_interface_ir_color_80121e50[0] + 20,
                                       sf_interface_ir_color_80121e50[1] + 30, sf_interface_ir_color_80121e50[2] + 40);
            else
                TextSetStringIntensity(*(int32_t *)(cd + 192), iface[(3176 + PAL_HUD_SHIFT)], iface[(3177 + PAL_HUD_SHIFT)], iface[(3178 + PAL_HUD_SHIFT)]);
        }
    } else if (*(int32_t *)(cd + 212) != 0) {
        *(int32_t *)(cd + 212) = 0;
        TextSetStringIntensity(*(int32_t *)(cd + 192), 192, 80, 96);
    }
}
