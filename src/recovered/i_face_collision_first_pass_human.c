/* SF3 MAIN 0x800BA114, 1984 bytes (0x7C0): iFaceCollisionFirstPass_Human.
 * Name and size align with SF2 SYPHON.MAP 0x800B1890 iFaceCollisionFirstPass_Human; fresh C.
 * Sibling of iFaceCollisionFirstPass_Camera (0x800B78EC): marks faces whose bounds
 * overlap the box (bit 2), plus bit 8 when any vertex is at/below `top` and bit 4
 * when any vertex is at/above `bottom`. Faces owned by a moving gobj (index field)
 * are tested against the box shifted by -(gobj->c->pos / 4096).
 * Frame layout: retail shares sp+0x50 between the shift vector and the vertex
 * array, so both are sibling-block locals; the tri/quad tests are the same GNU
 * nested `auto inline` helpers as the Camera sibling. The face index uses the
 * repo's (uint32_t)(x << 18) >> 22 idiom for the 10-bit field.
 */
#include "sf3/recovered.h"

typedef struct { int32_t x, y, z, pad; } CamBoxVec;
typedef struct { CamBoxVec min, max; } CamBox;
typedef struct { int16_t vx, vy, vz, pad; } CamFaceVert;
typedef struct {
    uint8_t pad0[0x12];
    uint16_t flags; /* bits 4..13: 1-based gobj index (0 = static) */
    int32_t type;
    CamFaceVert *v[4];
} CamPoly;
typedef struct CamFace {
    uint8_t pad0[4];
    struct CamFace *next;
    CamPoly poly;
} CamFace;


void iFaceCollisionFirstPass_Human(CamBox *src, CamFace *list, int32_t top, int32_t bottom)
{
    CamFace *face;
    CamBox box;
    CamBox moved;
    CamBox *b;
    int32_t prev;
    int32_t idx;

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
    prev = -1;
    box = *src;
    b = &box;
    for (face = list; face != NULL; face = face->next) {
        CamPoly *poly;
        uint16_t *flags;

        poly = &face->poly;
        flags = &poly->flags;
        idx = ((uint32_t)(*flags << 18) >> 22) - 1;
        if (idx != prev) {
            b = &box;
            if (idx >= 0) {
                uint8_t *g = (uint8_t *)gGobjArray[idx];
                if (*(uint8_t **)(g + 0xC) != NULL) {
                    CamBoxVec off;

                    moved = box;
                    off = *(CamBoxVec *)(*(uint8_t **)(g + 0xC) + 0x10);
                    off.x /= 4096;
                    off.y /= 4096;
                    off.z /= 4096;
                    off.x = -off.x;
                    off.y = -off.y;
                    off.z = -off.z;
                    iCollisionAugmentBox(&off.x, (uint32_t *)&moved);
                    b = &moved;
                }
            }
        }
        prev = idx;
        {
            CamFaceVert *v[4];
            uint8_t hit;

            v[0] = poly->v[0];
            v[1] = poly->v[1];
            v[2] = poly->v[2];
            if (poly->type == 3)
                hit = iTriInBox(b, v);
            else if (poly->type == 4) {
                v[3] = poly->v[3];
                hit = iQuadInBox(b, v);
            } else
                hit = 0;
            if (hit) {
                CamFaceVert **p;
                int32_t type;

                type = poly->type;
                *flags |= 2;
                p = poly->v;
                if (!(top < poly->v[0]->vy && top < poly->v[1]->vy && top < poly->v[2]->vy
                      && (type != 4 || top < poly->v[3]->vy)))
                    *flags |= 8;
                if (!(p[0]->vy < bottom && p[1]->vy < bottom && p[2]->vy < bottom
                      && (type != 4 || p[3]->vy < bottom)))
                    *flags |= 4;
            }
        }
    }
}
