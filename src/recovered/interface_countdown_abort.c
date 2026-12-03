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
    if (TextIsStringShowing(*(int *)(iface + 0xc48)))
        TextRemoveString(*(int *)(iface + 0xc48));
    *(int *)(iface + 0xc48) = -1;
    *(int *)(iface + 0xc4c) = -1;
    *(int *)(iface + 0xc50) = -1;
    *(int *)(iface + 0xc54) = 0;
    *(int *)(iface + 0xc58) = 0;
}
