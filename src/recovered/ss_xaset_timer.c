#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B26C0); names from the SF2 SYPHON.MAP. */

void ssXASetTimer(uint32_t frames)
{
    SysXASetFrameCB((uint16_t)frames);
}
