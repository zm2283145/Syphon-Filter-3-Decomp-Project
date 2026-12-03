#include "sf3/script.h"

/* SF3-only script command; function and global names are guesses. */
extern int16_t ssLinkedGobjA;
extern int16_t ssLinkedGobjB;
extern uint8_t ssLinkedGobjActive;

void ssLinkedGobjOp(uint16_t operation)
{
    if (operation == 0) {
        ssLinkedGobjActive = 1;
        SysPostMessage(16, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
        SysPostMessage(16, 5, ssLinkedGobjB, ssLinkedGobjB, 0, 0, 0, 0);
        SysPostMessage(9, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
    } else if (operation == 1) {
        ssLinkedGobjActive = 0;
    } else if (operation == 2) {
        SysPostMessage(6, 5, ssLinkedGobjA, ssLinkedGobjA, 0, 0, 0, 0);
    }
}
