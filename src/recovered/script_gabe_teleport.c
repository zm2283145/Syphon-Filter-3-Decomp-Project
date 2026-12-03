#include "sf3/script.h"

void ObjectTeleportPlayer(SfAddress player, uint32_t point, uint32_t angle, uint32_t flag);

void ssGabeTeleport(uint16_t point, uint32_t angle)
{
    ObjectTeleportPlayer(gPlayerInfo, point, angle, 1);
}
