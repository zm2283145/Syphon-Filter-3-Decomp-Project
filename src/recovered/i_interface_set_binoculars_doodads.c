#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_set_binoculars_doodads.c with SF3 field offsets/constants (84->88); names from the SF2 SYPHON.MAP. */

void iInterfaceSetBinocularsDoodads(char *iface, int angle, int range)
{
    extern char sf_binoculars_format_8010a5f4[];
    extern int TextReplaceString(int, char *);
    char text[24];
    int string = *(int *)(iface + 0x58);
    if (string != -1) {
        angle = angle * 360 / 4096;
        if (angle < 0)
            angle += 360;
        sprintf(text, sf_binoculars_format_8010a5f4, angle, range);
        *(int *)(iface + 0x58) = TextReplaceString(string, text);
    }
}
