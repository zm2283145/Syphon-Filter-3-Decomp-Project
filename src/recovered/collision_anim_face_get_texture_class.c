#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_gobj_accessors.c, SF2 retail 0x8008FAFC); names from the SF2 SYPHON.MAP. */

int32_t CollisionAnimFaceGetTextureClass(uint8_t *face)
{
    uint32_t bits;
    uint32_t tag, mask;
    int32_t idx, word;
    uint8_t *p;
    if ((int32_t)((((uint32_t)*(uint16_t *)(face + 0x12) << 18) >> 22) - 1) < 0 || *(int32_t *)face != 0) {
        bits = (uint32_t)(face + 0x12);
        tag = bits & 3;
        idx = 15;
        if (tag) {
            idx = tag * 8 + 15;
            bits &= ~3u;
        }
        word = idx >> 5;
        mask = 1u << (idx & 0x1f);
        if (((uint32_t *)bits)[word] & mask)
            return 0;
        p = *(uint8_t **)(face + 4);
        return *(*(int32_t *)(face + 0x14) == 4 ? p - 2 : p - 13) & 0x1F;
    }
    return 0;
}
