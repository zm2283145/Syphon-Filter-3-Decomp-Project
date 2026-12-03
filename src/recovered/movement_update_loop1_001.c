#include <stdint.h>
#include <stddef.h>

/* Movement-list walks in the style of the SF2-derived iMovementUpdateLoop1_01.
 * Names from the SF2 prototype SYPHON.MAP. */
void iMovementUpdateLoop1_001(void)
{
    extern char *mMovementList;
    extern void BonesModLengths(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *next = *(char **)(*(char **)(gobj + 12) + 0x18c);
        BonesModLengths(gobj);
        gobj = next;
    }
}