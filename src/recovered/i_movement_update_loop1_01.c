#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_movement_update_loop1_01.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iMovementUpdateLoop1_01(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateRotation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateRotation(gobj, movement);
        gobj = next;
    }
}
