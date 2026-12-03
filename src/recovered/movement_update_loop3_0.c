#include <stdint.h>
#include <stddef.h>

/* Movement-list walks in the style of the SF2-derived iMovementUpdateLoop1_01.
 * Names from the SF2 prototype SYPHON.MAP; callees are bound in the same
 * call order as the prototype's iMovementUpdateLoop3_01. */
void iMovementUpdateLoop3_0(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (!*(char **)(movement + 0x160) && *(unsigned char *)(movement + 0x102) != 5)
            iMovementGobjUpdateCollisionAndTranslation(gobj, movement);
        gobj = next;
    }
}

