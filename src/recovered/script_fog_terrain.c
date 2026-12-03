#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP has two identical 28-byte setters, ssFogTerrain
 * (gTerrainFog = gp+0x20) and ssFogObjects (gObjectFog = gp+0x1c). SF3 keeps
 * one; it stores to gp+0x20, so it is named ssFogTerrain/gTerrainFog. */
extern uint32_t gTerrainFog;

void ssFogTerrain(uint16_t near, uint32_t far)
{
    gTerrainFog = (far << 16) | near;
}
