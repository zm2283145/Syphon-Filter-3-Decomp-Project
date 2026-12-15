/* Localized PAL version of src/recovered/interface_countdown_abort.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_countdown_abort.c with SF3 interface offsets (+4); names from the SF2 SYPHON.MAP. */

void InterfaceCountdownAbort(char *iface)
{
    extern char *gInterface[];
    extern int TextIsStringShowing(int);
    extern void TextRemoveString(int);
    int i;
    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceCountdownAbort(gInterface[i]);
        }
        return;
    }
    if (TextIsStringShowing(*(int *)(iface + (0xc48 + PAL_HUD_SHIFT))))
        TextRemoveString(*(int *)(iface + (0xc48 + PAL_HUD_SHIFT)));
    *(int *)(iface + (0xc48 + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc4c + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc50 + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc54 + PAL_HUD_SHIFT)) = 0;
    *(int *)(iface + (0xc58 + PAL_HUD_SHIFT)) = 0;
}
