#include "sf3/recovered.h"

void iTitleStop(void)
{
    extern void MemCardStop(void);
    extern uint8_t mCursorPoly[2][32];
    extern uint8_t *mData;
    extern void iRemoveWindows(void);
    extern uint8_t titleStopFlag_GUESS;

    MemCardStop();
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[0]);
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[1]);
    EGSFileClose((SfAddress *)(mData + 0x18CEC));
    InterfaceForceOff(0, 1);
    iRemoveWindows();
    EGSDisplayPacketAreaFree();
    titleStopFlag_GUESS = 0;
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
}
