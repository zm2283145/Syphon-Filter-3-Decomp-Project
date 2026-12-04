#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdevice_controller_init.c; names from the SF2 SYPHON.MAP. */

int EGSDeviceControllerInit(void)
{
    extern void MemCardInit(int);
    extern unsigned char gControllerBufSlot[];
    extern void PadInitDirect(unsigned char *, unsigned char *);
    extern void PadStartCom(void);
    extern void iControllerResetVibrationInstructions(void);
    extern unsigned char gControllerSendFlag;
    MemCardInit(0);
    PadInitDirect(gControllerBufSlot, gControllerBufSlot + 34);
    PadStartCom();
    iControllerResetVibrationInstructions();
    gControllerSendFlag = 1;
    return 0;
}
