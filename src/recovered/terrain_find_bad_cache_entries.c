#include "sf3/recovered.h"

/* FindBadCacheEntries: SYPHON.MAP name by position (after GameSysFuzzyDistPt2Pt) with the same SF2 references (gLevData, gNumTerrainDataBlocks, gTerrainCache, FindSectorInNewMap, DeactivateSector); deactivates cached sectors that are idle and not visible from the camera gobj's current sector. */

typedef struct SfTerrainCacheBlock {
    uint8_t pad_00[12];
    int32_t id_0c;
    int32_t pending_10;
} SfTerrainCacheBlock;

typedef struct SfLevSectors {
    uint8_t pad_00[144];
    struct { uint8_t data[16]; } sectors_90[1];
} SfLevSectors;

extern int32_t gNumTerrainDataBlocks;
extern SfTerrainCacheBlock *gTerrainCache;
extern uint8_t *gLevData[];
extern uint8_t **gPlayerCameraGobj[] __asm__("gPlayerInfo+0xF8");
extern uint8_t FindSectorInNewMap(int16_t sector, uint8_t *map, int32_t flag);
extern void DeactivateSector(int32_t sector);

void FindBadCacheEntries(void)
{
    int32_t current = *(int16_t *)(*gPlayerCameraGobj[0] + 416);
    uint8_t *map = (uint8_t *)255;
    int32_t i;

    if (current != -1) {
        map = (uint8_t *)&((SfLevSectors *)gLevData[0])->sectors_90[current];
    }
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        SfTerrainCacheBlock *blk = &gTerrainCache[i];
        int32_t pending = blk->pending_10;
        int32_t id = blk->id_0c;

        if (pending <= 0 && id != *(int16_t *)(*gPlayerCameraGobj[0] + 416)) {
            if (!FindSectorInNewMap(id, map, 1)) {
                DeactivateSector(id);
            }
        }
    }
}