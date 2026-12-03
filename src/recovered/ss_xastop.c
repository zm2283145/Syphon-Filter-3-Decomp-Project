#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_misc_commands.c, SF2 retail 0x800B26A0); names from the SF2 SYPHON.MAP. */

void ssXAStop(void)
{
    extern void SysStopXA(void);
    SysStopXA();
}
