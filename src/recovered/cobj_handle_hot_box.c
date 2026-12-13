#include "sf3/recovered.h"

/* CobjHandleHotBox: SYPHON.MAP prototype name (opcode shape 0.982; the name is already used for 0x8009A0D0 by its
 * callers). Hot-box point query for one hot-box node: records the querying object, clears *hit, rejects the box when
 * the point is farther from the box centre (object +4) than the sum of its half sizes (object +0x34 >> 1) on any axis
 * or than the sum of the two largest half sizes on the largest axis, ignores a game-object node (type 2) of the
 * querying object itself, moves the point into the box frame (ApplyMatrixLV with the object's matrix at +0x14 plus its
 * translation) and sets *hit when the point lies inside the box [0, size] - unless the node's byte +8 is set, with a
 * 16-unit margin - posting message 0x18 for flagged (+6 bit 1) game-object nodes. Fresh C by claude match-main round
 * 10 after the SF1 CobjHandleHotBox counterpart (claude/sf1-match-main d8fe596): the SF1 prototype's static inline
 * hot-box helpers reduced to SF3's single box layout (the unrotated flag stays a written-but-never-read stack byte, as
 * in retail at 0x8009A2C0 sb zero,0x90(sp)). Field and helper names are authored. */

typedef struct SfHbVec { int32_t x, y, z, pad; } SfHbVec;
typedef struct SfHbMtx { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfHbMtx;
typedef struct SfHbBox { SfHbVec min; SfHbVec max; } SfHbBox;
typedef struct SfHbObj { uint8_t pad00[2]; int16_t id; SfHbVec center; SfHbMtx mtx; SfHbVec size; } SfHbObj;
typedef struct SfHbNode { SfHbObj *obj; uint8_t type; uint8_t unk05; uint8_t flags; uint8_t unk07; uint8_t no_margin; } SfHbNode;
typedef struct SfHbQuery { int32_t unk00; SfHbObj *last; SfHbVec point; SfHbObj *self; } SfHbQuery;

static inline void CobjHotBoxGetCenter(SfHbNode *node, SfHbVec *out) { *out = node->obj->center; }
static inline void CobjHotBoxGetHalfSize(SfHbNode *node, SfHbVec *size, SfHbVec *out)
{
    *size = node->obj->size;
    out->x = size->x >> 1;
    out->y = size->y >> 1;
    out->z = size->z >> 1;
}
static inline void CobjHotBoxIsUnrotated(SfHbNode *node, uint8_t *out) { *out = 0; }
static inline void CobjHotBoxGetInvMatrix(SfHbNode *node, SfHbMtx **out) { *out = &node->obj->mtx; }
static inline void CobjHotBoxGetBox(SfHbNode *node, SfHbBox *box)
{
    box->min.x = 0;
    box->min.y = 0;
    box->min.z = 0;
    box->max = node->obj->size;
}

int32_t CobjHandleHotBox(SfHbNode *node, SfHbQuery *q, uint8_t *hit)
{
    SfHbVec point;
    SfHbVec center;
    SfHbVec d;
    SfHbVec half;
    SfHbVec v;
    int32_t adx;
    int32_t ady;
    int32_t adz;
    int32_t sum;
    int32_t far;
    uint8_t type;

    q->last = q->self;
    *hit = 0;
    type = node->type;
    point = q->point;
    CobjHotBoxGetCenter(node, &center);
    d.x = center.x - point.x;
    adx = d.x >= 0 ? d.x : -d.x;
    d.y = center.y - point.y;
    ady = d.y >= 0 ? d.y : -d.y;
    d.z = center.z - point.z;
    adz = d.z >= 0 ? d.z : -d.z;
    CobjHotBoxGetHalfSize(node, &v, &half);
    sum = half.x + half.y + half.z;
    if (sum < adx || sum < ady || sum < adz)
        return 1;
    if (ady < adx) {
        far = adz;
        if (far < adx)
            far = adx;
    } else {
        far = adz;
        if (far < ady)
            far = ady;
    }
    if (half.x > half.y) {
        if (half.y < half.z)
            sum = half.x + half.z;
        else
            sum = half.y + half.x;
    } else if (half.x < half.z) {
        sum = half.y + half.z;
    } else {
        sum = half.y + half.x;
    }
    if (sum < far)
        return 1;
    if (type == 2 && node->obj == q->self)
        return 1;
    {
        SfHbMtx *m;
        SfHbBox box;
        uint8_t unrotated;

        CobjHotBoxIsUnrotated(node, &unrotated);
        if (!unrotated) {
            CobjHotBoxGetInvMatrix(node, &m);
            ApplyMatrixLV((const uint8_t *)m, (const uint32_t *)&point, (uint32_t *)&point);
            point.x += m->t[0];
            point.y += m->t[1];
            point.z += m->t[2];
        }
        CobjHotBoxGetBox(node, &box);
        if (point.x >= box.min.x && point.x <= box.max.x && point.y >= box.min.y && point.y <= box.max.y &&
            point.z >= box.min.z && point.z <= box.max.z) {
            if (node->no_margin || (point.x >= box.min.x + 16 && point.x <= box.max.x - 16 && point.y >= box.min.y + 16 &&
                                point.y <= box.max.y - 16 && point.z >= box.min.z + 16 && point.z <= box.max.z - 16)) {
                *hit = 1;
                if (type == 2 && (node->flags & 2))
                    SysPostMessage(0x18, 1, q->self->id, node->obj->id, 0, 0, 0, 0);
            }
        }
    }
    return 1;
}
