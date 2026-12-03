#include <stdint.h>
#include <stddef.h>

/* Runs work on the scratchpad stack (0x1F8003DC), saving the caller's SP at
 * 0x1F8003FC, as retail does. Names from the SF2 prototype SYPHON.MAP. */
#define SCRATCHPAD_CALL(call)                                                \
    do {                                                                     \
        __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                          "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at"); \
        call;                                                                \
        __asm__ volatile ("lui $29, 0x1f80\n\tlw $29, 1020($29)");           \
    } while (0)

void iMovementUpdateLoop4(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionLowestFrame(char *);
    extern void FriendlyGobjUpdateAfterCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160)) {
            SCRATCHPAD_CALL(iMovementGobjUpdateCollisionLowestFrame(gobj));
            FriendlyGobjUpdateAfterCollision(gobj);
        }
        gobj = next;
    }
}