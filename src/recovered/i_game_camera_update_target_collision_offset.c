/* iGameCameraUpdateTargetCollisionOffset (SF3 US 0x80036390, 1660 bytes): game-camera target collision offset update.
 * Name: SF2 prototype SYPHON.MAP (disc4 0x80035488, 1,640 B; disc8_1 0x80035B10, 1,612 B) directly after GameCameraSetCollision
 * SF2 counterpart: SF2 0x80035944 (credited in SF2 claude-main with heavy forcing; not used here). SF3 calls the
 * 0x80036380 stub (sf_func_80036380) where SF2 calls its 0x80035860 helper (SF2 alias CameraAdjustMultiplayerCollision).
 * Fresh SF3 C (claude match-main rounds 17-19). FORCED MATCH (3 constructs, all marked FORCED below and listed in the
 * manifest row's forced_match): the CoBasis scheduling wrapper, the temp stack-slot union and the threshold vector write
 * through a 4-byte int. No register hints, asm statements, volatile or extra flags.
 * Notes: the per-mode table is read through the SfCoCam struct view (camera + mode*60 operand order); the pivot sign
 * tests are if/else statements.
 */
#include <stdint.h>

typedef struct SfCoVec { int32_t x, y, z, pad; } SfCoVec;
typedef struct SfCoSVec { int16_t x, y, z, pad; } SfCoSVec;
typedef struct SfCoMat { int16_t m[3][3]; int32_t t[3]; } SfCoMat;

extern void sf_func_80036380(uint8_t *camera);
extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *camera, int32_t flag);
extern void *memset(void *p, int c, unsigned int n);
extern void RotMatrixYXZ(SfCoSVec *r, SfCoMat *m);
extern uint8_t GameCameraCollide(uint8_t *camera, SfCoVec *origin, SfCoVec *ray, SfCoVec *direction, SfCoVec *target, uint8_t *collision);
extern void EGSGeometry_VectorToRotationMatrix(SfCoVec *v, int32_t mode, SfCoMat *m);
extern void ApplyTransposeMatrixLV(SfCoMat *m, SfCoVec *in, SfCoVec *out);
extern void ApplyMatrixLV(SfCoMat *m, SfCoVec *in, SfCoVec *out);
extern void CameraSetTarget(uint8_t *settings, uint8_t *target);

extern int abs(int);

typedef struct SfCoMode { int32_t kind; uint8_t pad[56]; } SfCoMode;

typedef struct SfCoCam { uint8_t pad[3684]; SfCoMode modes[8]; } SfCoCam;
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define VEC(p, n) (*(SfCoVec *)((p) + (n)))
#define SIGN(v) ((v) > 0 ? 1 : (v) >> 31)

/* FORCED: wrapper that exists only to change code generation - passing &matrix through an inline parameter makes the
 * hit block recompute the address like retail (the direct call EGSGeometry_VectorToRotationMatrix(axis, 0, &matrix)
 * CSEs it into a callee-saved register: 1664 bytes). */
static inline void CoBasis(SfCoVec *axis, SfCoMat *m)
{
    EGSGeometry_VectorToRotationMatrix(axis, 0, m);
}

void iGameCameraUpdateTargetCollisionOffset(uint8_t *camera)
{
    SfCoVec origin, base, target, ray, direction, rotation;
    SfCoMat matrix;
    /* FORCED: stack-slot union - the int work vector and the two short angle vectors share one 16-byte frame slot
     * (sp+152) as in retail; separate locals give a different frame. */
    union { SfCoVec v; struct { SfCoSVec angles, scratch; } s; } temp;
    uint8_t collision[8];
    SfCoVec previous, next, delta, pivot;
    int32_t threshold;
    uint8_t *settings;
    int32_t mode;
    uint8_t hit;
    int32_t s;
    SfCoVec *axis;

    settings = PTR(camera, 164);
    if (WORD(settings, 328) == 0)
        base.x = WORD(settings, 384);
    else
        base = VEC(settings, 384);
    target = base;
    camera[4761] = 0;
    WORD(PTR(camera, 164), 1304) = 1;
    sf_func_80036380(camera);
    if (camera[4760] != 0) {
        mode = WORD(camera, 308);
        if (mode != 6 && mode != 17 && mode != 5) {
            if (((SfCoCam *)camera)->modes[mode].kind == 5)
                origin = VEC(PTR(camera, 156), 144);
            else
                origin = VEC(PTR(camera, 156), 4);
            origin.y += iGameCameraGetAdditionalYOffsetDuringHang(camera, 1);
            ray.x = target.x - origin.x;
            ray.y = target.y - origin.y;
            ray.z = target.z - origin.z;
            settings = PTR(camera, 164);
            if (WORD(settings, 2272) == 0)
                rotation.x = WORD(settings, 2328);
            else
                rotation = VEC(settings, 2328);
            memset(&temp.s.scratch, 0, sizeof(SfCoSVec));
            temp.s.scratch.x = rotation.x;
            temp.s.scratch.y = rotation.y;
            temp.s.scratch.z = rotation.z;
            temp.s.angles = temp.s.scratch;
            RotMatrixYXZ(&temp.s.angles, &matrix);
            direction.x = matrix.m[0][2];
            direction.y = matrix.m[1][2];
            direction.z = matrix.m[2][2];
            hit = GameCameraCollide(camera, &origin, &ray, &direction, &target, collision);
            if (ray.x || ray.y || ray.z)
                axis = &ray;
            else
                axis = &direction;
            CoBasis(axis, &matrix);
            previous = VEC(camera, 4780);
            if (hit) {
                camera[4761] = 1;
                temp.v.x = target.x - base.x;
                temp.v.y = target.y - base.y;
                temp.v.z = target.z - base.z;
                ApplyTransposeMatrixLV(&matrix, &temp.v, &next);
                if (collision[0]) {
                    int32_t dy, py;

                    settings = PTR(camera, 164);
                    if (WORD(settings, 1300) == 0)
                        pivot.x = WORD(settings, 1308);
                    else
                        pivot = VEC(settings, 1308);
                    dy = (target.y - base.y) / 16;
                    py = (target.y - pivot.y) / 16;
                    if (py != 0) {
                        int32_t sdy, spy;

                        if (dy > 0)
                            sdy = 1;
                        else
                            sdy = dy >> 31;
                        if (py > 0)
                            spy = 1;
                        else
                            spy = py >> 31;
                        if (sdy == spy)
                            WORD(PTR(camera, 164), 1304) = 0;
                    }
                }
            } else {
                next.x = 0;
                next.y = 0;
                next.z = 0;
            }
            delta.x = next.x - previous.x;
            delta.y = next.y - previous.y;
            delta.z = next.z - previous.z;
            settings = PTR(camera, 164);
            if (WORD(settings, 1948) == 0)
                threshold = WORD(settings, 2004);
            else
                /* FORCED: write through a mismatched type - retail copies the whole 16-byte tagged vector into the
                 * 4-byte threshold slot (sp+240), overrunning into the s0/s1 save slots; a real vector local changes the frame. */
                *(SfCoVec *)&threshold = VEC(settings, 2004);
            if (threshold >= 352 && camera[4762] == 0) {
                if (abs(next.x) < abs(previous.x) && abs(delta.x) > 16) {
                    s = SIGN(delta.x);
                    delta.x = s * 16;
                }
                if (abs(next.y) < abs(previous.y) && abs(delta.y) > 16) {
                    s = SIGN(delta.y);
                    delta.y = s * 16;
                }
                if (abs(next.z) < abs(previous.z) && abs(delta.z) > 16) {
                    s = SIGN(delta.z);
                    delta.z = s * 16;
                }
            }
            VEC(camera, 4780).x += delta.x;
            VEC(camera, 4780).y += delta.y;
            VEC(camera, 4780).z += delta.z;
            ApplyMatrixLV(&matrix, &VEC(camera, 4780), &temp.v);
            target.x = base.x + temp.v.x;
            target.y = base.y + temp.v.y;
            target.z = base.z + temp.v.z;
        }
    }
    previous.x = 1;
    previous.y = 1;
    previous.z = 1;
    VEC(camera, 176) = target;
    VEC(camera, 196) = previous;
    camera[212] = 0;
    CameraSetTarget(PTR(camera, 164) + 1296, camera + 168);
}