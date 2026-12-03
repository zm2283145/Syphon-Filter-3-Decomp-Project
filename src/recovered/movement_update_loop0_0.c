#include <stdint.h>
#include <stddef.h>

/* Movement-list walks in the style of the SF2-derived iMovementUpdateLoop1_01.
 * Names from the SF2 prototype SYPHON.MAP. */
void iMovementUpdateLoop0_0(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateAfterDisplay(gobj);
        gobj = next;
    }
}

void iMovementUpdateLoop0_1(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASAfterDisplay(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASAfterDisplay(gobj, movement);
        gobj = next;
    }
}