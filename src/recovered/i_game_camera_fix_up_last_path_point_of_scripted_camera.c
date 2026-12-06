#include "sf3/recovered.h"

/* SF3 MAIN 0x8003879C (1080 bytes). iGameCameraFixUpLastPathPointOfScriptedCamera: SF2 prototype SYPHON.MAP name
 * (PSRM0135.10, 0x80037AF0). Port of SF2 iGameCameraFixUpLastPathPointOfScriptedCamera (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main 96394ab, src/recovered/sf2_claude_main_r16.c, SF2 0x80037954,
 * 1080 bytes, all opcodes equal) with the SF3 layout shift only: the gobj sub-object camera pointer is at +0xF8 (SF2
 * +0xE0); the default vector and the collision callee carry SF3 address names (D_8010C1A8, func_800B7E14). for a
 * scripted camera on obj: frame position (y negated), default frame offset and the lead offset (+0x144) transformed by
 * the gobj frame, rotation from the camera angles (+0x154 plus the gobj yaw) applied to (0,0,-distance), collision of
 * the resulting eye/target segment (GameCameraCollide), then the hit point is written into the last point of the start
 * path (type 0x4C) and the target point into the last point of the end path (type 0x4D). The SVECTOR/RotMatrixYXZ step
 * is a file-scope static inline helper written on the function's header line (keeps retail's frame); the path info
 * pointer is copied to a local before the stores. Fresh C */
static inline void sfRot(int32_t *rr, int16_t *mm) { struct { int16_t x, y, z, pad; } sv, t; extern void RotMatrixYXZ(); memset(&t, 0, 8); t.x = rr[0]; t.y = rr[1]; t.z = rr[2]; sv = t; RotMatrixYXZ(&sv, mm); } void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *obj, int16_t *start, int16_t *end)
{
    typedef struct SfCamVec { int32_t x, y, z, pad; } SfCamVec;
    typedef struct SfCamSVec { int16_t x, y, z, pad; } SfCamSVec;
    typedef struct SfCamMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCamMatrix;
    typedef struct SfCamPathInfo { int32_t count; int16_t (*points)[4]; } SfCamPathInfo;
    extern SfCamVec D_8010C1A8;
    extern void GameCameraGobjGetDefaultFrameOffset(uint8_t *cam, uint8_t *obj, SfCamVec *out);
    extern void sfTransform(SfCamVec *in, uint8_t *frame, int32_t flag, SfCamVec *out) __asm__("EGSFrameTransformVector");
    extern void RotMatrixYXZ(SfCamSVec *r, SfCamMatrix *m);
    extern void sfApply(SfCamMatrix *m, SfCamVec *in, SfCamVec *out) __asm__("ApplyMatrixLV");
    extern void sfNormal(SfCamVec *in, SfCamVec *out) __asm__("GTEMath_VectorNormal");
    extern void GameCameraCollide(uint8_t *cam, SfCamVec *a, SfCamVec *b, SfCamVec *dir, SfCamVec *hit, int32_t *out) __asm__("func_800B7E14");
    extern void LevelGetPathInfo(int16_t id, int32_t *which, SfCamPathInfo **out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(obj + 0x20) + 0xf8);
    SfCamVec hit;
    SfCamVec tgt;
    SfCamVec pos;
    SfCamVec off;
    SfCamVec q;
    SfCamVec r;
    SfCamVec unused[2];
    SfCamVec a;
    SfCamMatrix m;
    SfCamVec off2;
    SfCamVec b;
    uint8_t *frame;


    if (obj != 0) {
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0xc);
        pos.x = *(int32_t *)(frame + 0x14);
        pos.y = *(int32_t *)(frame + 0x18);
        pos.z = *(int32_t *)(frame + 0x1c);
        pos.y = -pos.y;
        GameCameraGobjGetDefaultFrameOffset(cam, obj, &off);
        off2.x = off.x + *(int32_t *)(cam + 0x144);
        off2.y = off.y + *(int32_t *)(cam + 0x148);
        off2.z = off.z + *(int32_t *)(cam + 0x14c);
        sfTransform(&off, frame, 0, &off);
        sfTransform(&off2, frame, 0, &off2);
        q = *(SfCamVec *)(*(uint8_t **)(obj + 0xc) + 0x80);
        r = *(SfCamVec *)(cam + 0x154);
        r.y += q.y;
        sfRot(&r.x, &m.m[0][0]);
        {
        SfCamVec v;
        SfCamVec dir;
        int32_t out;
        int32_t which;
        SfCamPathInfo *info;
        SfCamPathInfo *pi;
        int32_t n;
        v = D_8010C1A8;
        v.z = -*(int32_t *)(cam + 0x164);
        sfApply(&m, &v, &v);
        a.x = pos.x + off.x;
        a.y = pos.y + off.y;
        a.z = pos.z + off.z;
        b.x = pos.x + off2.x;
        b.y = pos.y + off2.y;
        b.z = pos.z + off2.z;
        hit.x = b.x + v.x;
        hit.y = b.y + v.y;
        hit.z = b.z + v.z;
        tgt = b;
        b.x = hit.x - a.x;
        b.y = hit.y - a.y;
        b.z = hit.z - a.z;
        dir.x = tgt.x - hit.x;
        dir.y = tgt.y - hit.y;
        dir.z = tgt.z - hit.z;
        sfNormal(&dir, &dir);
        GameCameraCollide(cam, &a, &b, &dir, &hit, &out);
        info = 0;
        if (start != 0) {
            if (gameObjectsInfo[start[1] * 76 + 0x2a] == 0x4c) {
                LevelGetPathInfo(start[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = hit.x;
                        pi->points[n][1] = hit.y;
                        pi->points[n][2] = hit.z;
                    }
                }
            }
        }
        if (end != 0) {
            if (gameObjectsInfo[end[1] * 76 + 0x2a] == 0x4d) {
                LevelGetPathInfo(end[1], &which, &info);
                pi = info;
                if (pi != 0) {
                    n = pi->count - 1;
                    if (n >= 0) {
                        pi->points[n][0] = tgt.x;
                        pi->points[n][1] = tgt.y;
                        pi->points[n][2] = tgt.z;
                    }
                }
            }
        }
        }
    }
}
