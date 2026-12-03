#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_validate_hmd.c; names from the SF2 SYPHON.MAP. */

int ValidateHMD(int index)
{
    SfAddress gobj = gGobjArray[index];
    int valid = 0;
    if (gobj != 0)
        valid = *(int *)(gobj + 12) != 0;
    return valid;
}
