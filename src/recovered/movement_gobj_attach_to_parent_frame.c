#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern void EGSFrameAddNode(char *frame);
extern void MovementGobjReset(char *gobj);
extern void movementExecuteResetFunction_ByMatrix(void (*reset)(char *), char *gobj, int matrix);

void MovementGobjAttachToParentFrame(char *gobj)
{
    EGSFrameAddNode(*(char **)(*(char **)(gobj + 8) + 12));
    if (*(char **)(gobj + 12))
        movementExecuteResetFunction_ByMatrix(MovementGobjReset, gobj, 0);
}