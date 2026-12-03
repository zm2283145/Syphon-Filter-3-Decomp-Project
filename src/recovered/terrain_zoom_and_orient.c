#include "sf3/recovered.h"

/* TerrainZoomAndOrient: SYPHON.MAP name by position (between TerrainZoom and TerrainFuckWithMyHead) with the same SF2 references (MovementGobjTeleport/MovementGobjRequestTeleport, movementExecuteResetFunction_ByDirection, iTerrainZoom - called twice in SF3). */

/* Names from the SF2 SYPHON.MAP (TerrainZoomAndOrient sits between TerrainZoom and TerrainFuckWithMyHead). */

void TerrainZoomAndOrient(SfAddress gobj, uint32_t x, uint32_t z, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), SfAddress gobj, uint32_t x, uint32_t z, uint32_t e);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);

    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom || force) {
        movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, x, z, 0);
    } else {
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, gobj, x, z, 0);
    }
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom) {
        iTerrainZoom(gobj, zoom);
        iTerrainZoom(gobj, zoom);
    }
}