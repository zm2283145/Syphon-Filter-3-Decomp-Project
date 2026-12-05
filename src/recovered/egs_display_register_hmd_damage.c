/* EGSDisplayRegisterHMDDamage: ported from SF2 src/recovered/sf2_sweep_round5.c (sf_func_800162A8, SF2 0x800162A8, 592 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from SF2 SYPHON.MAP by position and size (0x250 bytes between EGSDisplayRegisterHMD and InitPointSources in both). */
#include "sf2/recovered.h"

int32_t EGSDisplayRegisterHMDDamage(uint8_t *obj, int32_t bone, uint32_t *in, uint32_t *out, uint8_t anim) {
    extern void GsSetProjection(int32_t);
    extern uint32_t EGSDisplayFindAnimBoneVertexNearAndFacing(uint8_t *, int32_t, uint32_t *, uint32_t *);
    extern uint32_t EGSDisplayFindHMDBoneNormalFacing(uint8_t *, int32_t, uint32_t *, uint8_t *);
    uint8_t *hmd;
    int32_t *list;
    uint8_t *ent;
    uint8_t *mat;
    uint32_t r;
    uint32_t t;
    int32_t i;
    int32_t j;
    int32_t n;
    int32_t k;
    
    hmd = *(uint8_t **)(*(uint8_t **)(obj + 0x10) + 0x20);
    list = *(int32_t **)(hmd + 0x10);
    for (i = 0; i < gCameraID; i++) {
        uint8_t *cam = gCameraArray + i * 0x1E0;
        if (obj == *(uint8_t **)(cam + 0x9C)) {
            list = (int32_t *)(cam + 0x134);
        }
    }
    GsSetProjection(300);
    if (list != 0) {
        for (i = 0; i < list[0]; i++) {
            ent = (uint8_t *)list[1] + i * 0x3C;
            if (*(int32_t *)(ent + 4) == *(int32_t *)(obj + 0x18)) {
                mat = ((uint8_t **)*(int32_t *)(ent + 4))[bone];
                if (anim) {
                    t = EGSDisplayFindAnimBoneVertexNearAndFacing(obj, bone, in, out);
                } else {
                    t = EGSDisplayFindHMDBoneNormalFacing(hmd, bone, in, obj);
                }
                if (t == 0) {
                    return 0;
                }
                j = 0;
                n = *(int32_t *)(ent + 0xC);
                r = t;
                if (!anim) {
                    ApplyMatrixLV(mat, in, out);
                    out[0] += *(int32_t *)(mat + 0x14);
                    out[1] += *(int32_t *)(mat + 0x18);
                    out[2] += *(int32_t *)(mat + 0x1C);
                    out[1] = -out[1];
                }
                if (n == 10) {
                    return 0;
                }
                for (; j < n; j++) {
                    if (r == ((uint32_t *)(ent + 0x10))[j]) {
                        return 0;
                    }
                    if (r < ((uint32_t *)(ent + 0x10))[j]) {
                        break;
                    }
                }
                for (k = n; j < k; k--) {
                    ((uint32_t *)(ent + 0x10))[k] = ((uint32_t *)(ent + 0x10))[k - 1];
                }
                ((uint32_t *)(ent + 0x10))[j] = r;
                *(int32_t *)(ent + 0xC) += 1;
                return 1;
            }
        }
    }
    return 0;
}
