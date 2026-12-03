#include "sf3/recovered.h"

/* SwapCancel: name from the SF2 SYPHON.MAP counterpart (iStopCD neighbour, same size 88); gInterface/gSystemState from the same MAP. Declaring gSystemState as a plain scalar lets gcc schedule its load above the gInterface store, as retail does. Compiled with gcc-2.7.2-psx. */

typedef struct SfInterfaceView {
    int32_t word_00[4];
    int32_t swap_window_10;
} SfInterfaceView;

extern SfInterfaceView gInterface;
extern int32_t gSystemState;
void SwapCancel(void)
{
    TextRemoveWindowNow(gInterface.swap_window_10);
    gInterface.swap_window_10 = -1;
    if (gSystemState == 13)
        SysStatePop();
}
