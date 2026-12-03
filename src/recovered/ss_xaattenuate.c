#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B2694); names from the SF2 SYPHON.MAP. */

void ssXAAttenuate(uint32_t value)
{
    extern int16_t ssXAAttenuation;
    ssXAAttenuation = value;
}
