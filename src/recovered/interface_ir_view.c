#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_irview.c with SF3 field offsets/constants (224->248); names from the SF2 SYPHON.MAP. */

int InterfaceIRView(char *iface, int on)
{
    extern void iInterfaceHUDColor(char *, int, int, int);
    uint8_t *camera = *(uint8_t **)*(char **)(*(char **)(iface + 0x20) + 0xf8);
    if (on) {
        EGSDisplayInfraredOn(camera, on);
        iInterfaceHUDColor(iface, 0x285030, 0x40ff40, 0x20d020);
    } else {
        EGSDisplayInfraredOff(camera);
        iInterfaceHUDColor(iface, 0x503028, 0xe77e6b, 0xd0d0d0);
    }
    return 0;
}
