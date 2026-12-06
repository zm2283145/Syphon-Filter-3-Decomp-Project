/* SF3 retail BIN/TITLE2.OVL +0x7894..+0x7A18: Title2Function_07894 (388 bytes); the assembler pads its .text to 400 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_07894 (SF2 twin title_06BB0): fades a row of title sprites (selected one brightens and is displayed, the others dim and are removed at 0). */
/* Title2Function_07894: Fades a row of title sprites: the selected sprite brightens towards 0x40 (0x80 when highlighted, with transparency mode 4) and is added to the display, the others dim by 10 and are removed when they reach 0. */
void Title2Function_07894(struct TitleSprite { uint8_t pad00[0x14]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[0x11]; int32_t f28; } *s, int32_t n, int32_t sel, int32_t big)
{
    extern int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
    extern void EGSTextureSetSpriteTransparency(struct TitleSprite *s, int32_t mode);
    uint8_t c[3];
    int32_t i, max;

    for (i = 0; i < n; i++) {
        struct TitleSprite *p = &s[i];
        c[0] = p->r;
        c[1] = p->g;
        c[2] = p->b;
        if (i != sel) {
            if (c[0] != 0) {
                if (c[0] > 10) {
                    c[0] -= 10;
                } else {
                    c[0] = 0;
                    if (p->f28 != 0)
                        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)p);
                }
                c[2] = c[0];
                c[1] = c[0];
                EGSTextureSetSpriteTransparency(p, 1);
            }
        } else {
            max = big ? 0x80 : 0x40;
            if (c[0] != max) {
                if (c[0] < max - 10) {
                    c[0] += 10;
                } else {
                    if (big)
                        EGSTextureSetSpriteTransparency(p, 4);
                    c[0] = max;
                }
                c[2] = c[0];
                c[1] = c[0];
                if (p->f28 == 0)
                    EGSDisplayAddSprite((uint8_t *)gTextCamera, (uint8_t *)p);
            }
        }
        p->r = c[0];
        p->g = c[1];
        p->b = c[2];
    }
}
