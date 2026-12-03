#include "sf3/script.h"

/* SF3-only script condition; function and global names are guesses. */
extern uint32_t ssLevelFlags;

uint32_t ssLevelFlagIsSet(uint32_t flag)
{
    return (ssLevelFlags & (1 << flag)) != 0;
}
