#include "sf3/recovered.h"

/* SF3-only script condition between ssHARD and ssNpcIsDown: returns the script byte flag at
 * 0x80122049 (sdata, next to ssLinkedGobjActive). Names are best guesses (no SF2/SF1 counterpart;
 * the 12-byte SF2 prototype SysSoundGetStereoFlag masks the same but SF3's real
 * SysSoundGetStereoFlag is at 0x8008F4A0 beside SysSoundSetStereoFlag). */
extern uint8_t ssScriptFlag;

uint32_t ssScriptFlagIsSet(void)
{
    return ssScriptFlag;
}