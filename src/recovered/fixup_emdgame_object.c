#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_zoom.c, SF2 retail 0x800A3A00); names from the SF2 SYPHON.MAP. */

void FixupEMDGameObject(uint8_t *data, uint8_t *sector)
{
    typedef struct { int16_t a; int16_t id; uint32_t ptrs[33]; uint32_t pad; uint8_t *pages[4]; } SfEMD;
    extern void EGSDisplayGetSectorBox(uint8_t *, int32_t);
    SfEMD *emd = (SfEMD *)data;
    uint32_t v;
    uint32_t page;
    int32_t i;
    if (emd->id != -1) {
        emd->id = -1;
        for (i = 3; i >= 0; i--)
            emd->pages[i] = (uint8_t *)emd + i * 0x4000;
        for (i = 0; i < 33; i++) {
            v = emd->ptrs[i];
            page = v >> 14;
            if (v != (uint32_t)-1 && v != 0 && (int32_t)v > 0)
                emd->ptrs[i] = (uint32_t)emd->pages[page] + (v & 0x3FFF);
        }
    }
    EGSDisplayGetSectorBox((uint8_t *)emd, *(int32_t *)(sector + 0x10));
}
