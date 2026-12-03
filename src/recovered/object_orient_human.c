/* ObjectOrientHuman: name from the SF2 prototype SYPHON.MAP; argument meanings are guesses. */
#include <stdint.h>
typedef struct { int32_t vx, vy, vz, pad; } SVECTOR_; /* 16-byte rotation record (guess) */
extern void ObjectIDGetOrientation(int id, SVECTOR_ *rot);
extern void MovementGobjTeleport();
extern void movementExecuteResetFunction_ByDirection(void (*fn)(), void *gobj, int a, SVECTOR_ *rot, int b);

void ObjectOrientHuman(void *gobj, int16_t id)
{
    SVECTOR_ rot;
    ObjectIDGetOrientation(id, &rot);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, 0, &rot, 0);
}

