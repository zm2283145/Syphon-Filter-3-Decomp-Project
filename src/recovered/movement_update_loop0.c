#include <stdint.h>
#include <stddef.h>

/* Same list walk as the SF2-derived iMovementUpdateLoop1_01; names from the
 * SF2 prototype SYPHON.MAP (the identical Loop1_001/Loop8 bodies exist once
 * here; the first, Loop0, is named). */
void iMovementUpdateLoop0(void)
{
    extern char *mMovementList;
    extern unsigned char gMultiPlayerFlag[]; /* incomplete type: absolute addressing */
    extern void BonesModUndo(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (!gMultiPlayerFlag[0])
            BonesModUndo(gobj);
        gobj = next;
    }
}