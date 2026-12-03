#include "sf3/recovered.h"

/* StreamVramPage: SYPHON.MAP name by position (before SectorActivated) and identical SF2 references (gVRAMMap, CdPosToInt, VramSwap, gTextureCache, StreamRequest, SysLoadTextureCacheOverlay); SF3 adds the 12-sector case for page 29 of the first half. */

typedef struct SfVramPageEntry {
    uint32_t data_00;
    uint8_t loc_04[4];
    uint32_t data_08;
    uint32_t data_0c;
} SfVramPageEntry;

extern SfVramPageEntry gVRAMMap[][33];
extern SfAddress gTextureCache;
extern void VramSwap(SfStreamRequestView *request);

void StreamVramPage(int32_t page, int32_t half)
{
    int32_t sectors = 16;

    if (page == 29 && half == 0) {
        sectors = 12;
    }
    StreamRequest(gTextureCache, CdPosToInt(gVRAMMap[half][page].loc_04), sectors, 0, VramSwap, page + half * 32);
    SysLoadTextureCacheOverlay(0, 0);
}