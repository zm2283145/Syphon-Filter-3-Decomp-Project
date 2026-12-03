#include "sf3/recovered.h"

/* DeactivateSector: name from the SF2 prototype SYPHON.MAP (neighbour after GSDeactivateGameObject, same 256-byte size as SF2 0x8009E564; globals from the same MAP refs); marks a sector's terrain cache blocks inactive/free, flushes stream requests and deletes the sector animation. */

typedef struct SfTerrainCacheBlock {
    int32_t opaque_00;
    uint8_t *owner_04;
    int32_t opaque_08;
    int32_t index_0c;
    int32_t time_10;
} SfTerrainCacheBlock;

typedef struct SfTerrSector64 { uint8_t *data_00; uint8_t opaque_04[60]; } SfTerrSector64;
extern SfTerrSector64 *gTerrSector;
extern int32_t gNumTerrainDataBlocks;
extern int32_t gTUTime;
extern SfTerrainCacheBlock *gTerrainCache;
extern int32_t gTerrainCacheInactiveBlocks;
extern int32_t gTerrainCacheFreeBlocks;
extern void GSDeleteAnim(uint8_t *anim);

void DeactivateSector(int32_t index)
{
    uint8_t *sector = gTerrSector[index].data_00;
    int32_t i;
    uint8_t *data;

    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].owner_04 == sector) {
            if (gTerrainCache[i].time_10 == 0) {
                gTerrainCache[i].time_10 = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (gTerrainCache[i].time_10 < 0) {
                gTerrainCache[i].owner_04 = 0;
                gTerrainCache[i].index_0c = -1;
                gTerrainCache[i].time_10 = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    data = *(uint8_t **)(sector + 0x10);
    if (*(int32_t *)(data + 0x20) >> 24 == -128)
        *(int32_t *)(data + 0x20) &= 0x7FFFFFFF;
    GSDeleteAnim(sector);
}