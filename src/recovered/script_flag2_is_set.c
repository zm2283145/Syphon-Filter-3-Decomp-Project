#include "sf3/recovered.h"

/* SF3-only script condition between ssHARD and ssScriptFlagIsSet: returns the byte at 0x80122278.
 * Function and global names are guesses; the unsized declaration keeps absolute (lui) addressing. */
extern uint8_t ssScriptFlag2[];

uint32_t ssScriptFlag2IsSet(void)
{
    return ssScriptFlag2[0];
}