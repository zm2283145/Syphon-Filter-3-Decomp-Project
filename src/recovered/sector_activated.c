#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_zoom.c, SF2 retail 0x800A21B4); names from the SF2 SYPHON.MAP. */

void SectorActivated(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t gTexturePageMap[][32];
    extern void StreamVramPage(int32_t, uint32_t);
    extern void GSAddAnim(uint8_t *);
    extern void HotboxInit(uint8_t *);
    uint8_t *sector = gTerrSector + (index << 6);
    uint8_t *terr = *(uint8_t **)(sector + 0);
    uint8_t *data = *(uint8_t **)(sector + 4);
    uint32_t pages = *(uint32_t *)(data + 0x88);
    uint32_t clut;
    uint8_t *map;
    int32_t i;
    *(uint8_t **)(*(uint8_t **)(terr + 0x10) + 0x20) = data;
    if (!(*(uint32_t *)(*(uint8_t **)(terr + 0x10) + 0x28) & 0x08000000))
        *(int16_t *)(data + 2) = index;
    clut = data[0] >> 4;
    for (i = 0; i < 32; i++, pages >>= 1) {
        if ((pages & 1) && gTexturePageMap[clut][i] == 0)
            StreamVramPage(i, clut);
    }
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (index & 0xFFFF) | 0x250000, 0, 0, 0);
    if (sector[0x3C] == 0)
        GSAddAnim(terr);
    HotboxInit(terr);
}
