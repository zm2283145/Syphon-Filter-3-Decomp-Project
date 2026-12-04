/* SF3 retail BIN/INIT.OVL +0x9F98. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void FixupTerrain(void)
{
    extern int32_t gTerrSectorCount;
    extern uint8_t gCameraArray[];
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern uint8_t *gTerrSector;
    extern void SectorActivated(int32_t index);
    extern void DeactivateCurrentTerrain(void);
    uint8_t *cameras = gCameraArray;
    int32_t i;
    for (i = 0; i < gTerrSectorCount; i++) {
        (cameras + i)[317] = 0;
    }
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        uint8_t *block = gTerrainCache + i * 20;
        uint8_t *sector = (uint8_t *)(uintptr_t)*(SfAddress *)(block + 4);
        int32_t mode = *(int32_t *)(block + 16);
        int32_t index = *(int32_t *)(block + 12);
        if (mode == 0 && *(SfAddress *)(uintptr_t)(*(SfAddress *)(sector + 16) + 32) == 0) {
            SectorActivated(index);
        }
        if (mode >= 2) {
            uint8_t *data = (uint8_t *)(uintptr_t)*(SfAddress *)(sector + 16);
            if (*(SfAddress *)(data + 32) == 0) {
                *(SfAddress *)(data + 32) = *(SfAddress *)(gTerrSector + index * 64 + 4) & 0x7FFFFFFF;
            }
        }
    }
    DeactivateCurrentTerrain();
}
