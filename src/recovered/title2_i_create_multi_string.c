/* SF3 retail BIN/TITLE2.OVL +0x806C: iCreateMultiString. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round108.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char MenuFormat_8015124C[];
    extern int32_t MenuCallee_800F3170(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += MenuCallee_800F3170(buffer, MenuFormat_8015124C, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}
