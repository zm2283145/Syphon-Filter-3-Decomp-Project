#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_teleport.c, SF2 retail 0x800A3860); names from the SF2 SYPHON.MAP. */

void TerrainZoom(SfAddress gobj, uint32_t rotation, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void SysStopXA(void);
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByRotation(void (*function)(void), SfAddress gobj, uint32_t rotation, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    int32_t changed = *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xF8) + 0x1A0) != zoom;
    if (changed) {
        SysStopXA();
    }
    if (changed || force) {
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, gobj, rotation, 0);
    } else {
        movementExecuteResetFunction_ByRotation(MovementGobjRequestTeleport, gobj, rotation, 0);
    }
    if (changed) {
        iTerrainZoom(gobj, zoom);
    }
}
