#include "sf3/recovered.h"

/* SF3 MAIN 0x800B78EC (1320 bytes). iFaceCollisionFirstPass_Camera: SF2 prototype SYPHON.MAP name
 * (SF2 0x800AF2C0, same 0x528 size, just before GameCameraCollide as in the SF3 layout). Walks the face list,
 * flagging tris and quads whose vertices touch the camera box. The two in-box tests are nested auto inline
 * helpers (SF1 technique), which reproduce retail's inlining. Fresh C from the SF3 disassembly; whole
 * function rebuilds byte-exact against SF3 retail; copilot sweep round 16. */

typedef struct { int32_t x, y, z, pad; } CamBoxVec;
typedef struct { CamBoxVec min, max; } CamBox;
typedef struct { int16_t vx, vy, vz, pad; } CamFaceVert;
typedef struct CamFace {
    uint8_t pad0[4];
    struct CamFace *next;
    uint8_t pad8[0x12];
    uint16_t flags;
    int32_t type;
    CamFaceVert *v[4];
} CamFace;

void iFaceCollisionFirstPass_Camera(CamBox *src, CamFace *list)
{
    CamFace *face;
    CamBox box;
    CamFaceVert *v[4];
    CamBox *b;

    auto inline int16_t iTriInBox(CamBox *b, CamFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz)
            return 0;
        return 1;
    }
    auto inline int16_t iQuadInBox(CamBox *b, CamFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y && p[3]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy && b->max.y < p[3]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x && p[3]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx && b->max.x < p[3]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z && p[3]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz && b->max.z < p[3]->vz)
            return 0;
        return 1;
    }

    box = *src;
    for (face = list; face != NULL; face = face->next) {
        uint16_t *flags;
        uint8_t hit;

        b = &box;
        v[0] = face->v[0];
        v[1] = face->v[1];
        v[2] = face->v[2];
        flags = &face->flags;
        if (face->type == 3) {
            hit = iTriInBox(b, v);
        } else if (face->type == 4) {
            v[3] = face->v[3];
            hit = iQuadInBox(b, v);
        } else {
            hit = 0;
        }
        if (hit)
            *flags |= 2;
    }
}
