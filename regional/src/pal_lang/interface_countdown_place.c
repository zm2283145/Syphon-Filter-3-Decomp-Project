/* Localized PAL version of src/recovered/interface_countdown_place.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x8005DEF8. Own SF3 C reconstruction (main-a draft, 12 words off; closed by building the slide from 12 down,
 * a separate multiply step and one documented register hint for the final offset).
 * iInterfaceCountdownPlace: SF2 prototype SYPHON.MAP name (0x8005A360, shape ratio 0.918) (between iInterfaceCountdownDisplay and iInterfaceCountdownUpdate in both
 * games). Moves the countdown string (cd+192) to the interface's packed countdown anchor (+744: x in the low half, y in
 * the high half) relative to the client origin (+4/+8), sliding it down while the interface scrolls in (+40, 0..12). */
void iInterfaceCountdownPlace(uint8_t *iface, uint8_t *cd)
{
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t pos;
    /* Register hint (SF1-derived technique): retail keeps the slide offset in v0. */
    register int32_t off __asm__("$2");
    int32_t slide = 12;
    int32_t h = 68;
    slide -= *(int32_t *)(iface + 40);
    slide *= h;
    off = slide / 12 - 30;
    pos = *(int32_t *)(iface + (744 + PAL_HUD_SHIFT));
    TextMoveString_l(*(int32_t *)(cd + 192), (pos & 0xFFFF) + *(int32_t *)(iface + 4),
                     (pos >> 16) + off + *(int32_t *)(iface + 8));
}
