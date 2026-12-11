#include "sf3/recovered.h"

int32_t EGSDisplayCalculateHMDTerrainLighting(uint8_t *node, uint8_t *obj, int16_t *out)
{
    typedef struct {
        uint8_t prefix[16];
        int16_t coords[4];
        int32_t count;
        int32_t sums[3];
        int32_t pad[2];
    } SfLightAcc;
    extern void EGSDisplayPointColor(void *light, SfLightAcc *acc);
    SfLightAcc acc;
    int32_t pos[4];
    uint8_t *m;
    int32_t *b;
    int32_t n;
    /* Retail keeps a zero in $s2 across the light walk but returns a literal 0; the $18 hint and
     * the empty asm use on the divide path reproduce that and emit no instructions. */
    register int32_t ret __asm__("$18") = 0;

    m = *(uint8_t **)(obj + 0xC);
    acc.coords[0] = *(int32_t *)(m + 0x14);
    acc.coords[1] = *(int32_t *)(m + 0x18);
    acc.coords[2] = *(int32_t *)(m + 0x1C);
    acc.sums[2] = 0;
    acc.sums[1] = 0;
    acc.sums[0] = 0;
    acc.count = 0;
    EGSFrameGetPosition(*(SfFrame **)(obj + 0xC), 0, (uint32_t *)pos);
    for (; node != 0; node = *(uint8_t **)(node + 8)) {
        b = *(int32_t **)(*(uint8_t **)node + 0x10);
        if ((b[10] & 0x1000000) && pos[0] > b[0] && pos[0] < b[4] && pos[2] > b[2] && pos[2] < b[6])
            EGSDisplayPointColor((void *)b[8], &acc);
    }
    n = acc.count;
    if (n != 0) {
        out[0] = (acc.sums[0] / n) << 4;
        out[1] = (acc.sums[1] / n) << 4;
        out[2] = (acc.sums[2] / n) << 4;
        __asm__("" : : "r"(ret));
        return 0;
    }
    out[2] = 0;
    out[1] = 0;
    out[0] = 0;
    return 0;
}
