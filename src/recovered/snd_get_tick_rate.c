#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FAEB0); names from the SF2 SYPHON.MAP. */

int32_t snd_GetTickRate(void)
{
    extern int32_t gTickMode;
    switch (gTickMode) {
    case 0:
        return 120;
    case 1:
        return 60;
    case 2:
        return 50;
    }
    return 0;
}
