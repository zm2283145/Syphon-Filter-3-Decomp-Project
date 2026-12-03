#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_target_acquire_next.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int TargetAcquireNext(char *target)
{
    extern int FindTarget(char *);
    int found = FindTarget(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}
