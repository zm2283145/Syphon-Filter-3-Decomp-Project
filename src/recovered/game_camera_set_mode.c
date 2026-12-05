/* GameCameraSetMode: ported from SF2 src/recovered/sf2_sweep_round10.c (SF2 0x8003270C, 1044 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x800331D4 twin; body unchanged. */
#include "sf2/recovered.h"

/* GameCameraSetMode: Sets the game camera mode: finds and handles a matching fixed camera, applies the mode parameters and updates the camera frame matrix. */
void GameCameraSetMode(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, int32_t *pos, int16_t *mtx, uint8_t *cam, uint8_t flag, uint8_t a8)
{
    typedef struct { int32_t x, y, z; } SfVec;
    typedef struct { int16_t m[3][3]; int16_t pad; SfVec t; } SfMat;
    typedef struct { int32_t id; SfMat mat; } SfFixedCam;
    typedef struct { uint32_t flags; uint8_t pad[220]; } SfCamMode;
    typedef struct { int32_t mode; int32_t pad[3]; int32_t f16; int32_t f20; int32_t pad2[9]; } SfCamEnt;
    typedef struct {
        SfMat **frame;
        uint8_t pad4[216];
        int32_t f220, f224;
        uint8_t pad228[4];
        SfMat *cur;
        uint8_t pad236[36];
        SfMat mat;
        int32_t f304;
        uint8_t pad308[8];
        uint8_t state[48];
        SfCamMode modes[14];
        uint8_t pad3500[180];
        SfCamEnt ent[8];
    } SfCam;
    extern uint8_t iGameCameraHandleFixedCam(uint8_t *ctx, uint8_t *flag, int32_t idx, SfMat *mtx, uint8_t **cam);
    extern uint8_t iGameCameraSetModeParams(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, SfMat *mtx, uint8_t a8);
    extern uint8_t SetOrClearState(uint8_t *state, int32_t kind, int32_t idx, uint8_t flag, int32_t *out);
    extern void EGSFrameSetMatrix(SfMat *dst, int32_t a1, SfMat *src);
    extern void sf_func_80031A78(uint8_t *ctx, int32_t mode, uint8_t flag, uint8_t a8);
#define CTX ((SfCam *)ctx)
#define POS ((SfVec *)pos)
#define MTX ((SfMat *)mtx)
    SfVec vec;
    SfMat mat;
    int32_t out;
    uint32_t w;
    uint8_t b0;
    uint8_t b1;
    uint8_t ok;
    SfMat *src;
    SfMat *dst;

    w = CTX->modes[CTX->ent[idx].mode].flags;
    b0 = w & 1;
    b1 = (w >> 1) & 1;
    if (idx == 0 && !flag)
        return;
    if (b0 || b1) {
        if (b0) {
            if (flag && pos == 0) {
                src = *CTX->frame;
                vec.x = src->t.x;
                vec.y = src->t.y;
                vec.z = src->t.z;
                vec.y = -vec.y;
                pos = (int32_t *)&vec;
            }
            if (pos) {
                mat.t.x = POS->x;
                mat.t.y = POS->y;
                mat.t.z = POS->z;
                mtx = (int16_t *)&mat;
            }
        } else {
            if (flag && mtx == 0) {
                src = *CTX->frame;
                mat.m[0][0] = src->m[0][0];
                mat.m[0][1] = -src->m[0][1];
                mat.m[0][2] = src->m[0][2];
                mat.m[1][0] = -src->m[1][0];
                mat.m[1][1] = src->m[1][1];
                mat.m[1][2] = -src->m[1][2];
                mat.m[2][0] = src->m[2][0];
                mat.m[2][1] = -src->m[2][1];
                mat.m[2][2] = src->m[2][2];
                mat.t.x = src->t.x;
                mat.t.y = -src->t.y;
                mat.t.z = src->t.z;
                mtx = (int16_t *)&mat;
            }
        }
        if (!iGameCameraHandleFixedCam(ctx, &flag, idx, MTX, &cam))
            return;
        if (cam)
            mtx = (int16_t *)(cam + 4);
    }
    if (flag)
        ok = iGameCameraSetModeParams(ctx, idx, a2, a3, MTX, a8);
    else
        ok = 0;
    if (!SetOrClearState(CTX->state, 18, idx, flag, &out)) {
        if (!ok)
            return;
        if (out != idx)
            return;
    }
    if (!flag) {
        cam = iGameCameraFindFirstFixedCamWithMatchingCameraMode((const uint8_t *)ctx, out);
        mtx = 0;
        if (cam)
            mtx = (int16_t *)(cam + 4);
        iGameCameraSetModeParams(ctx, out, a2, a3, MTX, a8);
    }
    if (mtx) {
        dst = &CTX->mat;
        if (CTX->f304 == 0) {
            dst->m[0][0] = MTX->m[0][0];
            dst->m[0][1] = -MTX->m[0][1];
            dst->m[0][2] = MTX->m[0][2];
            dst->m[1][0] = -MTX->m[1][0];
            dst->m[1][1] = MTX->m[1][1];
            dst->m[1][2] = -MTX->m[1][2];
            dst->m[2][0] = MTX->m[2][0];
            dst->m[2][1] = -MTX->m[2][1];
            dst->m[2][2] = MTX->m[2][2];
            dst->t.x = MTX->t.x;
            dst->t.y = -MTX->t.y;
            dst->t.z = MTX->t.z;
        } else
            EGSFrameSetMatrix(dst, 0, MTX);
        CTX->cur = &CTX->mat;
    }
    CTX->f220 = CTX->ent[out].f16;
    CTX->f224 = CTX->ent[out].f20;
    sf_func_80031A78(ctx, out, flag, a8);
#undef CTX
#undef POS
#undef MTX
}
