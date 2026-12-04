#include "sf3/recovered.h"

/* iTerrainZoom: SYPHON.MAP name by position (between GSDeleteAnim and TerrainZoom; TerrainZoom calls it). SF3 drops SF2's EGSDebugAssert and calls FindBadCacheEntries (0x800A466C, SYPHON.MAP position) when no terrain sector is current. Callee names GabeSector/TerrainUpdateActivation by SYPHON.MAP order and SF2 references; gPlayerInfo+0xF8 is the camera gobj slot (SF2 gPlayerInfo+0xE0). */

extern uint8_t **gPlayerCameraGobj[] __asm__("gPlayerInfo+0xF8");
extern void SniperSetMode(void *gobj, int32_t mode);
extern void DeactivateCurrentTerrain(void);
extern void FindBadCacheEntries(void);
extern void GabeSector(int32_t sector);
extern void TerrainUpdateActivation(int32_t flag);
extern void StreamSynchronous(void);

void iTerrainZoom(void *gobj, int32_t sector)
{
    int32_t current;

    SniperSetMode(gobj, 0);
    current = *(int16_t *)(*gPlayerCameraGobj[0] + 416);
    if (current != sector) {
        if (current != -1) {
            DeactivateCurrentTerrain();
        } else {
            FindBadCacheEntries();
        }
        GabeSector(sector);
        TerrainUpdateActivation(1);
    }
    StreamSynchronous();
}