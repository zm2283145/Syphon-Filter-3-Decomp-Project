/* SF3 MAIN 0x8004D8A4 (1232 bytes). ValidateTarget: ported from the SF2 round 29 exact C (Syphon-Filter-2-Decomp-Project
 * 0bc67b4f, SF2 0x8004C394); same instruction shape in SF3 with the SF3 field relocations (object data +0xE0 -> +0xF8,
 * lock byte +0x548 -> +0x580). */
#include "sf2/recovered.h"

/* ValidateTarget: Checks whether a candidate object can be targeted by the player: range, facing angle, visibility and weapon limits, optionally rejecting the current target. */
uint8_t ValidateTarget(uint8_t *obj, int32_t idx, uint8_t flag)
{
    typedef struct { int32_t w[4]; } SfVtQuad;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void EGSGeometry_VectorGetXZAngleFromZAxis(int32_t *dir, int32_t *angle);
    extern uint8_t TargetViewConeCheck(int32_t id, SfVtQuad *from, int32_t *dir, int32_t range, int32_t cone, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *dist);
    extern uint32_t EGSDisplayGetFuzzyFoggedOutDistance(void);
    uint8_t *tgt = ((uint8_t **)gGobjArray)[idx];
    uint8_t result = 0;
    uint8_t isp;
    int32_t pos[3];
    SfVtQuad from;
    int32_t dir[3];
    int32_t v[3];
    struct { int16_t m[9]; int16_t pad; int32_t t[3]; } mat;
    int32_t angle;
    int32_t dist;
    int32_t cone;
    int32_t *pv;

    if (!(**(uint32_t **)(tgt + 20) & 0x10000))
        return 0;
    if (tgt[39] & 2)
        return 0;
    from = **(SfVtQuad **)(obj + 12);
    {
        uint8_t *vp = *(uint8_t **)(*(uint8_t **)(tgt + 8) + 12);
        pos[0] = *(int32_t *)(vp + 20);
        pos[1] = *(int32_t *)(vp + 24);
        pos[2] = *(int32_t *)(vp + 28);
        pos[1] = -pos[1];
    }
    if (**(int32_t **)(tgt + 8) == 0)
        return 0;
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        int16_t *src = ***(int16_t ****)(*(uint8_t **)(obj + 32) + 248);
        mat.m[0] = src[0];
        mat.m[1] = -src[1];
        mat.m[2] = src[2];
        mat.m[3] = -src[3];
        mat.m[4] = src[4];
        mat.m[5] = -src[5];
        mat.m[6] = src[6];
        mat.m[7] = -src[7];
        mat.m[8] = src[8];
        v[0] = mat.m[0];
        v[1] = mat.m[3];
        v[2] = mat.m[6];
        pv = v;
        if (v[1]) {
            v[1] = 0;
            GTEMath_VectorNormal((uint32_t *)pv, (uint32_t *)pv);
        }
        dir[0] = -v[2];
        dir[1] = 0;
        dir[2] = v[0];
    } else {
        uint32_t *bits = *(uint32_t **)(obj + 16);
        int32_t index = 20;
        int32_t word;
        uint32_t mask;
        if ((uint32_t)bits & 3) {
            index += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        if (bits[word] & mask) {
            int16_t *r = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
            dir[0] = r[2];
            dir[1] = r[5];
            dir[2] = r[8];
            dir[1] = -dir[1];
        } else {
            EGSFrameGetOrientation(*(const SfFrame **)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 24) + 56), 0, (SfVector3Words12 *)dir);
            dir[0] = -dir[0];
            dir[1] = -dir[1];
            dir[2] = -dir[2];
        }
    }
    dir[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(dir, &angle);
    if (obj == gPlayerInfo || obj == sf_gPlayer2Info) {
        isp = (*(uint8_t **)(obj + 32))[0x580];
        if (*(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0 && !isp) {
            **(uint32_t **)(tgt + 20) &= ~0x10000;
            result = 0;
        } else if (isp || (**(uint32_t **)(tgt + 20) & 0x100000) || gMultiPlayerFlag) {
        cone = 625;
        if (isp)
            cone = 2048;
        if (!flag)
            cone = 4096;
        result = TargetViewConeCheck(*(int16_t *)(obj + 2), &from, dir, 32000, cone, pos);
        if (isp && !result)
            result = 3;
        } else
            result = 0;
    }
    if (gMultiPlayerFlag) {
        EGSGeometry_GetFuzzyXZDistancePoint2Point(*(void **)(gPlayerInfo + 12), *(void **)(sf_gPlayer2Info + 12), &dist);
        if (EGSDisplayGetFuzzyFoggedOutDistance() < dist || *(int16_t *)(*(uint8_t **)(tgt + 24) + 8) <= 0) {
            **(uint32_t **)(obj + 20) &= ~0x800000;
        } else if ((**(uint32_t **)(tgt + 20) & 0x400000) || (**(uint32_t **)(obj + 20) & 0x20000)) {
            **(uint32_t **)(obj + 20) |= 0x800000;
        } else if (**(uint32_t **)(obj + 20) & 0x800000) {
            if (dist > 1600)
                **(uint32_t **)(obj + 20) &= ~0x800000;
        }
    }
    return result;
}
