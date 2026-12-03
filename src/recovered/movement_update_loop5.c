#include <stdint.h>
#include <stddef.h>

/* Movement-list walks in the style of the SF2-derived iMovementUpdateLoop1_01.
 * Names from the SF2 prototype SYPHON.MAP. */
void iMovementUpdateLoop5(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASBeforeDisplay(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASBeforeDisplay(gobj, movement);
        gobj = next;
    }
}

void iMovementUpdateLoop7(void)
{
    extern char *mMovementList;
    extern unsigned char movementGobjIsStopMovingAndRotating(char *);
    extern unsigned char imovementGobjIsFrozen(char *, char *);
    extern void MovementRemoveGobj(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(unsigned char *)(movement + 0x103)) {
            if (movementGobjIsStopMovingAndRotating(gobj) && !imovementGobjIsFrozen(gobj, movement))
                (*(unsigned char *)(movement + 0x104))++;
            else
                *(unsigned char *)(movement + 0x104) = 0;
            if (*(unsigned char *)(movement + 0x104) >= *(unsigned char *)(movement + 0x103))
                MovementRemoveGobj(gobj);
        }
        gobj = next;
    }
}

/* Positional counterpart of the prototype's iMovementUpdateLoop8 (it follows
 * Loop7); SF3 drops the multiplayer check. */
void iMovementUpdateLoop8(void)
{
    extern char *mMovementList;
    extern void BonesModScalesAndAngles(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *next = *(char **)(*(char **)(gobj + 12) + 0x18c);
        BonesModScalesAndAngles(gobj);
        gobj = next;
    }
}