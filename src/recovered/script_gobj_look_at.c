#include "sf3/script.h"
void MovementGobjTeleport(void);
void movementExecuteResetFunction_ByXZLookAtGobj(void (*reset)(void), SfAddress gobj, uint32_t mode, SfAddress target, uint32_t extra);
void ssGobjLookAt(int16_t index, int16_t target) 
{
    SfAddress g = SS_GOBJ(index);
    SfAddress t = SS_GOBJ(target);

    movementExecuteResetFunction_ByXZLookAtGobj(MovementGobjTeleport, g, 0, t, 0);
}

