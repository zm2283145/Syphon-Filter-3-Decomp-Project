#include "sf3/recovered.h"

void MovementGobjTeleport(void);
void movementExecuteResetFunction_ByDirection(void (*reset)(void), uint32_t a, uint32_t b, uint32_t c, uint32_t d);

void TerrainFuckWithMyHead(uint32_t a, uint32_t b, uint32_t c)
{
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, a, b, c, 0);
}
