#include "sf3/recovered.h"

void MovementGobjDetachFromParent(SfAddress gobj);
void CollisionGobjSetModeGrab(SfAddress gobj, uint32_t grab);

void CollisionGobjReleaseModeGrabCAS(int16_t index)
{
    SfAddress gobj = gGobjArray[index];

    MovementGobjDetachFromParent(gobj);
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x104u) |= 0x200;
    CollisionGobjSetModeGrab(gobj, 0);
}
