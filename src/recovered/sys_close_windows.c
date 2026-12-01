#include "sf3/recovered.h"

void iSysCloseWindows(void)
{
    if (mDemoWin != -1) {
        TextRemoveWindow(mDemoWin);
        mDemoWin = -1;
    }
}
