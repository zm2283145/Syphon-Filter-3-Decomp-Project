#include <stdint.h>
#include <stddef.h>

/* Movement-list walks in the style of the SF2-derived iMovementUpdateLoop1_01.
 * Names from the SF2 prototype SYPHON.MAP. */
void iMovementUpdateLoop1_1(void)
{
    extern char *mMovementList;
    extern void EGSFrameUpdateHierarchy(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *frame = *(char **)(*(char **)(gobj + 8) + 12);
        char *next = *(char **)(*(char **)(gobj + 12) + 0x18c);
        if (*(char **)(frame + 0x20))
            EGSFrameUpdateHierarchy(frame);
        gobj = next;
    }
}

void iMovementUpdateLoop1_2(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateExtendedBodyInfo(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateExtendedBodyInfo(gobj);
        *(unsigned int *)(movement + 0x104) &= ~0x400u;
        gobj = next;
    }
}

void iMovementUpdateLoop2(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateBeforeCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateBeforeCollision(gobj);
        gobj = next;
    }
}