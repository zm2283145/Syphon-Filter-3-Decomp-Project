/* SF3 MAIN 0x800A2684 (1152 bytes). Aim/stance classifier ported from the SF2 round 27 exact C sf_func_8009FD28
 * (Syphon-Filter-2-Decomp-Project 6c20bdf8): same instruction shape; SF3 moves the player weapon kind to +0xE4,
 * renumbers the excluded weapon kinds (0x13/0x14 -> 0x1D/0x1E, 0x16/0x17 -> 0x1F/0x20) and relocates the globals. */
#include <stdint.h>

int32_t sf_func_800A2684(uint8_t *ctx)
{
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
    
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    extern uint8_t *gameObjectsInfo;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t sf_weaponAimTable_80132B7C[];
    uint8_t *gobj = *(uint8_t **)(ctx + 4);
    uint8_t *p = *(uint8_t **)(gobj + 0x10);
    uint8_t state = p[12];
    int32_t kind;
    int32_t skip;
    uint8_t *q;
    uint8_t *r;
    int32_t k;

    if (state == 7 || iBitArrayTestBits((uint32_t *)p, 13) || state == 9 || iBitArrayTestBits((uint32_t *)p, 10)
        || state == 12 || (*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 344) + 64) & 0x20)) {
        return 0;
    }
    if (state == 8 || state == 17) {
        if (iBitArrayTestBits((uint32_t *)p, 21)) {
            if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
                k = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
            } else {
                k = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
            }
            if (k != 0x1F && k != 0x20) {
                goto set1;
            }
        }
        if ((*(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10))[12] == 17) {
        set1:
            *(int32_t *)(ctx + 44) = 1;
            ctx[48] = 0;
        } else {
            *(int32_t *)(ctx + 44) = 0;
            ctx[48] = 0;
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        skip = 0;
        if (kind == 0 || kind == 0x1D || kind == 0x1E || sf_weaponAimTable_80132B7C[kind * 0x24] == 0 || kind == 0x1F || kind == 0x20) {
            skip = 1;
        }
        if (skip) {
            q = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (q[12] == 2 && !iBitArrayTestBits((uint32_t *)q, 1)) {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 1;
            }
        } else {
            r = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (r[13] == 2) {
                *(int32_t *)(ctx + 44) = 1;
                ctx[48] = 1;
            } else if (r[13] == 5) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 0;
                }
            } else if (r[13] == 3) {
                *(int32_t *)(ctx + 44) = 2;
                ctx[48] = 1;
            } else if (r[13] == 6) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 0;
                }
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            }
        }
    }
    if (iBitArrayTestBits(*(uint32_t **)(*(uint8_t **)(ctx + 4) + 0x10), 24) && *(int32_t *)(ctx + 44) == 1) {
        *(int32_t *)(ctx + 44) = 0;
    }
    return 1;
}
