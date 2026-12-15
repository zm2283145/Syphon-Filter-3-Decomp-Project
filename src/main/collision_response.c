/* SF3 unit: sf3_object_floor_quad | sf_func_800B9C64 */
#include "sf3/main_names.h"
/* SF3 MAIN 0x800B9C64 (1200 bytes). Builds a one-face 512x512 floor quad under an object for collision: if the
 * object's gobj passes the state-bit checks and it has a floor, the static face (normal 0,0x1000,0) is linked up and its four
 * vertices are placed +/-0x100 around the object's position at the floor height. Otherwise returns arg->ent->f28. */
typedef int int32_t; typedef short int16_t; typedef unsigned int uint32_t; typedef unsigned char uint8_t;
typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int32_t vx, vy, vz; } OFS;
typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;
typedef struct {
    int32_t f08;
    uint8_t *flag;
    SVECTOR *normal;
    SVECTOR n;
    int32_t count;
    SVECTOR *v[4];
} Poly;
typedef struct Face {
    struct Face *prev;
    struct Face *next;
    Poly p;
} Face;
typedef struct { uint8_t pad[0xF8]; int32_t y; } Floor;
typedef struct { VECTOR pos; uint8_t pad10[0x14]; int32_t f24; uint8_t pad28[0x12C]; uint32_t f154; Floor *floor; } Obj;
typedef struct { uint8_t pad[0x28]; void *f28; } Ent;
typedef struct { uint8_t pad[8]; Ent *ent; Obj *obj; uint32_t *gobj; } Arg;
extern Face D_80140958[];
extern SVECTOR D_80140988[][4];
extern uint8_t D_80122780[1];

void *iCollisionGobjGetFaceList(Arg *arg)
{
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            bits[word] |= mask;
        }
    }
    auto inline int32_t usable(Arg *arg);
    inline int32_t usable(Arg *arg)
    {
        int32_t ok;
        Obj *obj;
        ok = 0;
        if (((uint8_t *)arg->gobj)[12] == 4 || (testBit(arg->gobj, 0x17) && !testBit(arg->gobj, 0x10))) {
            obj = arg->obj;
            if ((obj->f154 & 0x80) && obj->f24 < 0x522D) return ok;
            if (testBit(arg->gobj, 1) && ((uint8_t *)arg->gobj)[12] != 6 && arg != 0 && obj != 0 && obj->floor != 0) ok = 1;
        }
        return ok;
    }
    VECTOR pos;
    OFS off;
    int32_t i, j;

    if (!usable(arg)) return arg->ent->f28;
    for (i = 0; i < 1; i++) {
        D_80140958[i].p.f08 = 0;
        D_80140958[i].p.count = 4;
        for (j = 0; j < 4; j++) D_80140958[i].p.v[j] = &D_80140988[i][j];
        D_80140958[i].p.normal = &D_80140958[i].p.n;
        D_80140958[i].p.flag = &D_80122780[i];
        D_80140958[i].p.normal->pad = 0;
        *D_80140958[i].p.flag = 0;
        setBit((uint32_t *)&D_80140958[i].p.n.pad, 15);
        D_80140958[i].prev = (i - 1 >= 0) ? &D_80140958[i - 1] : 0;
        D_80140958[i].next = (i + 1 < 1) ? &D_80140958[i + 1] : 0;
    }
    pos = arg->obj->pos;
    pos.vy = arg->obj->floor->y;
    off.vx = -0x100; off.vy = 0; off.vz = -0x100;
    D_80140958[0].p.v[0]->vx = pos.vx + off.vx;
    D_80140958[0].p.v[0]->vy = pos.vy + off.vy;
    D_80140958[0].p.v[0]->vz = pos.vz + off.vz;
    off.vx = -0x100; off.vy = 0; off.vz = 0x100;
    D_80140958[0].p.v[1]->vx = pos.vx + off.vx;
    D_80140958[0].p.v[1]->vy = pos.vy + off.vy;
    D_80140958[0].p.v[1]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = 0x100;
    D_80140958[0].p.v[2]->vx = pos.vx + off.vx;
    D_80140958[0].p.v[2]->vy = pos.vy + off.vy;
    D_80140958[0].p.v[2]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = -0x100;
    D_80140958[0].p.v[3]->vx = pos.vx + off.vx;
    D_80140958[0].p.v[3]->vy = pos.vy + off.vy;
    D_80140958[0].p.v[3]->vz = pos.vz + off.vz;
    D_80140958[0].p.normal->vx = 0;
    D_80140958[0].p.normal->vy = 0x1000;
    D_80140958[0].p.normal->vz = 0;
    return D_80140958;
}
/* SF3 unit: i_face_collision_first_pass_human | iFaceCollisionFirstPass_Human */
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

/* SF3 unit: collision_copy_anim_face | iCollisionCopy_tEGSAnimFace_To_tEGSFace */
#include "sf3/recovered.h"

/* iCollisionCopy_tEGSAnimFace_To_tEGSFace: SYPHON.MAP name (SF2 counterpart at the same position, same 372-byte size). Copies an animated face (vertex pointers + normal pointer) into a flat face, reversing the winding and negating the normal when flip is set. gcc-2.7.2-cdk; the unused 8-byte local reproduces the empty frame. */

typedef struct SfAnimFace {
    uint8_t pad_00[8];
    int16_t *normal_08;
    uint8_t pad_0c[8];
    int32_t count_14;
    int16_t *vertex_18[4];
} SfAnimFace;
typedef struct SfFaceVertex { int32_t x, y, z, pad; } SfFaceVertex;
typedef struct SfFace {
    int32_t count_00;
    SfFaceVertex vertex_04[4];
    int32_t normal_44[3];
    int32_t pad_50;
    uint8_t valid_54;
} SfFace;

void iCollisionCopy_tEGSAnimFace_To_tEGSFace(SfAnimFace *src, SfFace *dst, uint8_t flip)
{
    int32_t unused[2];
    int32_t i, j;

    dst->count_00 = src->count_14;
    if (!flip) {
        for (i = 0; i < src->count_14; i++) {
            dst->vertex_04[i].x = src->vertex_18[i][0];
            dst->vertex_04[i].y = src->vertex_18[i][1];
            dst->vertex_04[i].z = src->vertex_18[i][2];
        }
        dst->normal_44[0] = src->normal_08[0];
        dst->normal_44[1] = src->normal_08[1];
        dst->normal_44[2] = src->normal_08[2];
    } else {
        for (j = 0, i = src->count_14 - 1; i >= 0; j++, i--) {
            dst->vertex_04[i].x = src->vertex_18[j][0];
            dst->vertex_04[i].y = src->vertex_18[j][1];
            dst->vertex_04[i].z = src->vertex_18[j][2];
        }
        dst->normal_44[0] = -src->normal_08[0];
        dst->normal_44[1] = -src->normal_08[1];
        dst->normal_44[2] = -src->normal_08[2];
    }
    dst->valid_54 = 1;
}

/* SF3 unit: i_collision_add_face_to_list | iCollisionAddFaceToList */
#include "sf3/recovered.h"

/* iCollisionAddFaceToList: SYPHON.MAP name (SF2 claude/sf2-match-main 8531ddb twin, sf2_claude_main_r27.c, opcode
 * shape identical, unchanged; claude match-main round 10). Appends a collision face to the face list (at most 18):
 * unless the face's object (10-bit id field of the anim-face +18 halfword, minus 1) is a type-43 object whose gobj
 * type is excluded (tagged type bit 3 with kind 1, kind 8, or type bit 10), copies the anim face with
 * iCollisionCopy_tEGSAnimFace_To_tEGSFace, sets the face constants 6195/2162, the owning gobj (only when its +12
 * record exists and its +352 word is 0 - retail tests the record pointer before the gobj null test), the distance
 * (+60), the anim face, the optional offset vector (src +116 when src +56 bit 5) and the three flag bits at +164 (bit
 * 0 = src +56 bit 5; bit 1 = free face: no object or a nonzero first word, anim-face bit 15 clear and the referenced
 * word zero; bit 2 = anim-face bit 15), then counts it. Fresh C from the disassembly. Keys: the id field is extracted
 * with explicit shifts of the +18 halfword (retail lhu; sll 18; srl 22), the object index is re-read into its own
 * variable before the gGobjArray lookup, the bit-1 value is assigned straight from the && chain (gcc evaluates the
 * destination face first, as retail loads it before the tests), and the type tests are one || chain so the tag and
 * mask constant are shared. */
int32_t iCollisionAddFaceToList(uint8_t **faces, int32_t *count, uint8_t *src, uint8_t *gobj)
{
    #define V 1
    #if 1
    static inline int32_t sfAfBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; uint32_t tag = (uint32_t)bits & 3; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = idx >> 5; uint32_t mask = 1 << (idx & 0x1f); return (bits[word] & mask) != 0; } }
    #else
    #define sfAfBit(ptr, idx) ({ uint32_t *bits_ = (uint32_t *)(ptr); int32_t index_ = (idx); int32_t word_; uint32_t mask_; uint32_t tag_ = (uint32_t)bits_ & 3; if (tag_) { index_ += tag_ << 3; bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); } word_ = index_ >> 5; mask_ = 1 << (index_ & 0x1f); (bits_[word_] & mask_) != 0; })
    #endif
    typedef struct SfAfVec { int32_t v[4]; } SfAfVec;
    typedef struct SfAfInfo {
        int32_t word0;
        uint8_t *ref;
        uint8_t pad08[10];
        uint16_t f;
        int32_t kind;
    } SfAfInfo;
    typedef struct SfAfFace {
        uint8_t pad00[124];
        int32_t a;
        int32_t b;
        uint8_t pad84[4];
        uint8_t *gobj;
        int32_t dist;
        SfAfInfo *info;
        int32_t off[4];
        uint32_t b0 : 1;
        uint32_t b1 : 1;
        uint32_t b2 : 1;
    } SfAfFace;
    extern void iCollisionCopy_tEGSAnimFace_To_tEGSFace(SfAfInfo *info, SfAfFace *face, int32_t flag);
#define FACE ((SfAfFace *)faces[*count])
    typedef struct SfAfF { uint16_t lo : 4; uint16_t id : 10; uint16_t hi : 2; } SfAfF;
#if V == 1
#define FID(i) (((uint32_t)(i)->f << 18) >> 22)
#elif V == 2
#define FID(i) ((uint32_t)((i)->f << 18) >> 22)
#else
#define FID(i) (((SfAfF *)&(i)->f)->id)
#endif
    SfAfInfo *info = *(SfAfInfo **)(src + 36);
    int32_t id = FID(info) - 1;
    uint8_t *type;
    uint8_t *g;
    int32_t k;

    if (id >= 0 && (gameObjectsInfo + id * 76)[42] == 43) {
        type = *(uint8_t **)(gobj + 16);
        if ((sfAfBit(type, 3) && type[12] == 1) || type[12] == 8 || sfAfBit(type, 10))
            return 0;
    }
    if (*count < 18) {
    iCollisionCopy_tEGSAnimFace_To_tEGSFace(info, FACE, (*(uint32_t *)(src + 56) >> 4) & 1);
    FACE->a = 6195;
    FACE->b = 2162;
    FACE->gobj = 0;
    k = FID(info) - 1;
    if (k >= 0) {
        g = ((uint8_t **)gGobjArray)[k];
        if (*(uint8_t **)(g + 12) && (g == 0 || *(int32_t *)(*(uint8_t **)(g + 12) + 352) == 0))
            FACE->gobj = g;
    }
    FACE->dist = *(int32_t *)(src + 60);
    FACE->info = info;
    if (*(uint32_t *)(src + 56) & 0x20) {
        *(SfAfVec *)FACE->off = *(SfAfVec *)(src + 116);
    } else {
        FACE->off[0] = 0;
        FACE->off[1] = 0;
        FACE->off[2] = 0;
    }
    FACE->b0 = (*(uint32_t *)(src + 56) >> 5) & 1;
    FACE->b1 = (id < 0 || info->word0 != 0) && !sfAfBit(&((uint8_t *)info)[18], 15) &&
               *(int32_t *)(info->ref - (info->kind == 4 ? 4 : 15)) == 0;
    FACE->b2 = sfAfBit(&((uint8_t *)info)[18], 15);
    (*count)++;
    return 1;
    }
    return 0;
#undef FACE
}

/* SF3 unit: collision_send_messages | iCollisionSendMessages */
#include "sf3/recovered.h"

/* iCollisionSendMessages (SYPHON.MAP name by position, SF2 prototype 0x800B25E0 with the same references) */

/* iCollisionSendMessages (SYPHON.MAP name by position: SF2 prototype 0x800B25E0 between iCollisionAddFaceToList and
 * iCollisionGobjGetCurrentMoveDir, same references - gGobjArray, gameObjectsInfo, EGSMathFIXMul, SysPostMessage,
 * the +-0xB4F000 facing limits). For each touched face (count at *count) whose owner id (face->info halfword +0x12,
 * bits 4..13, minus 1) is valid, flagged (bit 14 of the same word) and whose face flag +0xA4 bit 0 is set, posts a
 * collision message 24/4 (gobj id, owner id, hit side) once per run of faces with the same owner: humans (type 1/2)
 * get the side from the facing/normal dot product (1 back, 2 side, 3 front), type 7 objects only when moving into
 * the face, objects whose info type byte +0x2A is 43 never. Local names are authored. */

typedef struct { int32_t vx, vy, vz, pad; } SfMsgVector;


static inline uint8_t iBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

void iCollisionSendMessages(uint8_t **faces, int32_t *count, uint8_t *gobj)
{
    SfMsgVector facing;
    int32_t dot[2];
    SfMsgVector vel;
    int32_t dot2[2];
    uint8_t *face;
    uint8_t *info;
    uint8_t *obj;
    int16_t *m;
    int32_t i;
    int32_t id;
    int32_t prev;
    int32_t side;
    uint8_t ok;
    uint8_t sent;

    prev = -1;
    sent = 0;
    for (i = 0; i < *count; i++) {
        face = faces[i];
        info = *(uint8_t **)(face + 0x90);
        id = ((uint32_t)(*(uint16_t *)(info + 0x12) << 18) >> 22) - 1;
        if (id != prev) sent = 0;
        if (id >= 0 && !sent && iBitArrayTest((uint32_t *)(info + 0x12), 14) && (*(uint32_t *)(face + 0xA4) & 1)) {
            obj = (uint8_t *)gGobjArray[id];
            ok = 1;
            side = 1;
            if ((uint8_t)(obj[0x26] - 1) < 2) {
                m = *(int16_t **)(*(uint8_t **)(obj + 8) + 0xC);
                facing.vx = m[2];
                facing.vy = m[5];
                facing.vz = m[8];
                facing.vy = -facing.vy;
                {
                    int32_t *d_ = dot;
                    *d_ = facing.vx * *(int32_t *)(face + 0x44) + facing.vy * *(int32_t *)(face + 0x48) +
                          facing.vz * *(int32_t *)(face + 0x4C);
                }
                if (dot[0] > 0xB4EFFF) {
                    side = 1;
                } else if (dot[0] >= -0xB4F000) {
                    side = 2;
                } else {
                    side = 3;
                }
            } else if (obj[0x26] == 7) {
                vel = *(SfMsgVector *)(*(uint8_t **)(obj + 0xC) + 0x20);
                {
                    int32_t *d_ = dot2;
                    *d_ = EGSMathFIXMul(vel.vx, *(int32_t *)(face + 0x44)) + EGSMathFIXMul(vel.vy, *(int32_t *)(face + 0x48)) +
                          EGSMathFIXMul(vel.vz, *(int32_t *)(face + 0x4C));
                }
                if (dot2[0] <= 0x10000) ok = 0;
            } else {
                if (gameObjectsInfo[id * 76 + 0x2A] == 43) ok = 0;
            }
            if (ok) {
                SysPostMessage(24, 4, *(int16_t *)(gobj + 2), id, side, 0, 0, 0);
                sent = 1;
            }
        }
        prev = id;
    }
}
/* SF3 unit: collision_gobj_get_current_move_dir | iCollisionGobjGetCurrentMoveDir */
#include "sf3/recovered.h"

/* iCollisionGobjGetCurrentMoveDir: name from the SF2 prototype SYPHON.MAP (same 232-byte size and call pattern as SF2 0x800B2924, after iCollisionGetIntersectSphere2Face); yaw difference between two collision vectors, rotated by the object orientation. */

/* Name from the SF2 prototype SYPHON.MAP (same 232-byte size and call pattern as SF2 0x800B2924).
   iCollisionZeroVector is a GUESSED name for the all-zero 16-byte constant at 0x8010E1BC. */
typedef struct SfMoveVector {
    int32_t vx, vy, vz, pad;
} SfMoveVector;

extern const SfMoveVector iCollisionZeroVector;
extern int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles);
extern void EGSGeometry_VectorRotateYXZ(SfMoveVector *angles, SfMoveVector *vector, SfMoveVector *out);

void iCollisionGobjGetCurrentMoveDir(uint8_t *gobj, SfMoveVector *out)
{
    SfMoveVector from;
    SfMoveVector to;
    SfMoveVector dir;
    SfMoveVector angles;
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x158);
    int16_t *rot;

    dir = iCollisionZeroVector;
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x18), &from.vx);
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x08), &to.vx);
    dir.vy = (-from.vy + to.vy) & 0xFFF;
    if (dir.vy > 2048)
        dir.vy -= 4096;
    rot = *(int16_t **)(*(uint8_t **)(gobj + 0x08) + 0x0c);
    angles.vx = rot[2];
    angles.vy = rot[5];
    angles.vz = rot[8];
    angles.vy = -angles.vy;
    EGSGeometry_VectorRotateYXZ(&angles, &dir, out);
}
/* SF3 unit: i_collision_wall_separated_out_to_fit_on_stack | iCollisionWall_SeparatedOutToFitOnStack */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800BB2AC: iCollisionWall_SeparatedOutToFitOnStack (1,872 bytes), ported unchanged from SF2 main c7c3889 except the SF3
 * player-record offset (+244, SF2 +220). FORCED: keeps SF2's PS1 register bindings (dot product, tag), one empty asm barrier with a
 * memory clobber (alignment tag before the mode load) and the byte-offset accessor macros; the natural form is 401 words off
 * without the barrier and 4 words off without the dot-product bindings.
 */
/* The wrapper supplies the current direction and removes inactive faces afterwards. */
void iCollisionWall_SeparatedOutToFitOnStack(uint8_t **faces, int32_t *count, uint8_t *obj, int32_t *direction)
{
    /* FORCED: SF2 register bindings (dot product, tag), one empty asm barrier and byte-offset macros kept; see header. */
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern uint8_t *D_8012A574, *D_8012AAD0;
    extern const Vec iCollisionZeroVector;
    extern void OuterProduct0(void *, void *, void *);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define STATE PTR(obj,16)
#define FLAGS (*(uint32_t *)(PTR(obj,12)+340))
    /* Include the byte offset of the flag array in the aligned word index. */
#define TEST(n) ({ \
    uint32_t *words = (uint32_t *)STATE; \
    int bit = (n); \
    uint32_t tag = (uintptr_t)words & 3; \
    int word; \
    uint32_t mask; \
    if (tag) { \
        bit += tag << 3; \
        words = (uint32_t *)((uintptr_t)words & ~3u); \
    } \
    word = bit >> 5; \
    mask = 1u << (bit & 31); \
    (words[word] & mask) != 0; \
})
#define DOT_XZ(a,b) { \
    register int vx __asm__("$3") = (a).x; \
    register int nx __asm__("$2") = (b).x; \
    register int x __asm__("$4") = vx * nx; \
    register int z __asm__("$2") = (a).z * (b).z; \
    dot[0] = x + z; \
}
#define NORMALIZE(v) GTEMath_VectorNormal((uint32_t *)&v,(uint32_t *)&v)
#define SIGN(x) ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
    Vec move, fallback, best, normal;
    int32_t dot[2];
    Vec cross, other;
    uint8_t *info = PTR(PTR(obj,12),344);
    uint8_t *player;
    uint8_t narrow, left, right;
    int limit;
    uint8_t check, alternate, previous, blocked;
    int lowest, i;

    if (obj != D_8012A574 && obj != D_8012AAD0)
        return;
    player = PTR(PTR(obj,32),244);
    narrow = TEST(36);
    left = 0;
    right = 0;
    limit = -3956;
    lowest = 0;
    if (narrow)
        limit = -4033;
    best = iCollisionZeroVector;
    {
        uint8_t *state = STATE;
        register uint32_t tag __asm__("$2") = (uintptr_t)state & 3;
        /* Keep the alignment calculation before the mode load on PsyQ. */
        __asm__ ("" : "=r"(tag) : "0"(tag) : "memory");
        check = 0;
        if (state[12] == 1) {
            uint32_t *words = (uint32_t *)state;
            int bit = 3;
            int word;
            uint32_t mask;
            if (tag) {
                bit += tag << 3;
                words = (uint32_t *)((uintptr_t)words & ~3u);
            }
            word = bit >> 5;
            mask = 1u << (bit & 31);
            if (words[word] & mask)
                check = 1;
        }
    }
    blocked = 0;
    alternate = STATE[12] == 2;
    previous = (FLAGS >> 27) & 1;
    FLAGS &= ~0x02000000;
    FLAGS &= ~0x04000000;
    if ((uint32_t)(STATE[12]-1) >= 2 || TEST(12) || TEST(32) || (W(player,24) & 8))
        return;
    fallback.x = H(player,716);
    fallback.y = H(player,718);
    fallback.z = H(player,720);
    move.x = H(player,708);
    move.y = H(player,710);
    move.z = H(player,712);
    if (!move.x && !move.y && !move.z)
        move = fallback;
    for (i = 0; i < *count; ++i) {
        uint8_t *face = faces[i];
        int y = W(face,72);
        if ((y < 0 ? -y : y) >= 2896)
            continue;
        normal = *(Vec *)(face + 68);
        if (normal.y) {
            normal.y = 0;
            NORMALIZE(normal);
        }
        normal.y = 0;
        NORMALIZE(normal);
        DOT_XZ(move, normal);
        dot[0] /= 4096;
        if (dot[0] < 0) {
            OuterProduct0(&move, &normal, &cross);
            if (cross.y < 0)
                left = 1;
            else if (cross.y > 0)
                right = 1;
            if ((W(face,164) & 4) && !alternate)
                blocked = 1;
            if (dot[0] < lowest) {
                lowest = dot[0];
                best = normal;
            }
            if (dot[0] < 0 && previous && (W(face,164) & 2)) {
                blocked = 1;
                FLAGS |= 0x02000000;
            }
        }
    }
    if (left && right)
        FLAGS |= 0x02000000;
    else if (lowest < limit) {
        if (check && !W(player,472)) {
            DOT_XZ(fallback, best);
            dot[0] /= 4096;
            if (dot[0] < limit)
                FLAGS |= 0x02000000;
        } else
            FLAGS |= 0x02000000;
    }
    if (!(FLAGS & 0x02000000)) {
        OuterProduct0(&move, &best, &cross);
        OuterProduct0(direction, &best, &other);
        if (cross.y && other.y && lowest >= limit) {
            int sign = SIGN(cross.y);
            int otherSign = SIGN(other.y);
            if (sign != otherSign)
                FLAGS |= 0x02000000;
        }
    }
    if (!(FLAGS & 0x02000000)) {
        if (lowest < 0) {
            H(player,700) = best.x;
            H(player,702) = best.y;
            H(player,704) = best.z;
            FLAGS |= 0x04000000;
        }
    } else if (narrow)
        FLAGS &= ~0x02000000;
    else {
        H(player,700) = 0;
        H(player,702) = 0;
        H(player,704) = 0;
        if (W(info,56) != 6 && W(info,56) != 9 && W(info,56) != 10 && blocked) {
            W(info,56) = 6;
            player[529] = 1;
        }
    }
    if (!blocked)
        FLAGS &= ~0x02000000;
#undef PTR
#undef W
#undef H
#undef STATE
#undef FLAGS
#undef TEST
#undef DOT_XZ
#undef NORMALIZE
#undef SIGN
}

/* SF3 unit: collision_wall | iCollisionWall */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/collision_wall.c, SF2 retail 0x800B8844); names from the SF2 SYPHON.MAP. */

void iCollisionWall(uint8_t **faces, int32_t *count, uint8_t *gobj)
{
    extern void iCollisionGobjGetCurrentMoveDir(uint8_t *gobj, int32_t *direction);
    extern void iCollisionWall_SeparatedOutToFitOnStack(uint8_t **faces, int32_t *count, uint8_t *gobj, int32_t *direction);
    extern void iCollisionRemoveFaceFromListAndDecrementIndex(uint8_t **faces, int32_t *index, int32_t *count);
    int32_t direction[4];
    int32_t i;
    iCollisionGobjGetCurrentMoveDir(gobj, direction);
    iCollisionWall_SeparatedOutToFitOnStack(faces, count, gobj, direction);
    for (i = 0; i < *count; i++) {
        if (!(*(uint32_t *)(faces[i] + 0xA4) & 1)) {
            iCollisionRemoveFaceFromListAndDecrementIndex(faces, &i, count);
        }
    }
}

/* SF3 unit: player_collision_wall | PlayerCollisionWithWall */
#include "sf3/recovered.h"

void iCollisionWall(SfAddress face, SfAddress edges, SfAddress gobj);

void PlayerCollisionWithWall(SfAddress gobj)
{
    SfAddress wall = *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0xcu) + 0x160u) + 0x120u);

    if (wall != 0) {
        iCollisionWall(*(SfAddress *)(uintptr_t)(wall + 0x168u), wall + 0x164u, gobj);
    }
}

/* SF3 unit: collision_remove_face_from_list | iCollisionRemoveFaceFromListAndDecrementIndex */
#include "sf3/recovered.h"

/* iCollisionRemoveFaceFromListAndDecrementIndex: name from the SF2 prototype SYPHON.MAP (neighbour after PlayerCollisionWithWall, same 268-byte size as SF2 0x800B31D8); swaps the face with the last list entry through an inlined generic swap and decrements count and index. */

/* Name from the SF2 prototype SYPHON.MAP (same 268-byte size as SF2 0x800B31D8, neighbour after
   PlayerCollisionWithWall). Body is a generic element swap (unit chosen from the alignment). */
static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}

void iCollisionRemoveFaceFromListAndDecrementIndex(void **list, int32_t *index, int32_t *count)
{
    --*count;
    iCollisionSwap(&list[*index], &list[*count], 4);
    --*index;
}
/* SF3 unit: collision_tally_position_adjustments | iCollisionTallyUpPositionAdjustments */
#include "sf3/recovered.h"

/* iCollisionTallyUpPositionAdjustments: SYPHON.MAP name (SF2 counterpart at the same position, same 464-byte size). Averages the per-object position adjustments: (max+min)/3 on X/Z and /4 on Y, starting from the 16-byte zero vector iCollisionZeroVector (guessed name). */

typedef struct SfTallyVector { int32_t x, y, z, pad; } SfTallyVector;

void iCollisionTallyUpPositionAdjustments(uint8_t **objects, int32_t *count, SfTallyVector *out)
{
    extern const SfTallyVector iCollisionZeroVector;
    SfTallyVector high = iCollisionZeroVector;
    SfTallyVector low = iCollisionZeroVector;
    SfTallyVector adjust;
    int32_t i;

    for (i = 0; i < *count; i++) {
        adjust = *(SfTallyVector *)(objects[i] + 0x94);
        if (adjust.x > high.x)
            high.x = adjust.x;
        if (adjust.x < low.x)
            low.x = adjust.x;
        if (adjust.y > high.y)
            high.y = adjust.y;
        if (adjust.y < low.y)
            low.y = adjust.y;
        if (adjust.z > high.z)
            high.z = adjust.z;
        if (adjust.z < low.z)
            low.z = adjust.z;
    }
    out->x = high.x + low.x;
    out->y = high.y + low.y;
    out->z = high.z + low.z;
    out->x /= 3;
    out->y /= 4;
    out->z /= 3;
}

/* SF3 unit: friendly_init | FriendlyInit */
#include "sf3/recovered.h"

extern uint32_t sf3_friendly_word;

void FriendlyInit(void)
{
    sf3_friendly_word = 0;
}

/* SF3 unit: collision_fake_faces | CollisionClearFakeFaces */
#include "sf3/recovered.h"

/* Preincrement retains the count reload before the loop counter advances. */
void CollisionClearFakeFaces(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *storage =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x120);
    int32_t *count = (int32_t *)(storage + 0x1f78);
    const uint8_t *list_owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    SfAddress *head = (SfAddress *)(list_owner + 0x28);
    int32_t index;
    for (index = -1; *count > ++index;) {
        SfAddress *link = head;
        SfAddress node = *link;
        if (node) {
            SfAddress wanted = (SfAddress)((uintptr_t)count + 4
                                          + (uint32_t)index * 48);
            while (node && node != wanted) {
                link = (SfAddress *)((uintptr_t)node + 4);
                node = *link;
            }
            if (node) {
                *link = *(const SfAddress *)((uintptr_t)node + 4);
            }
        }
    }
    *count = 0;
}

/* SF3 unit: collision_gobj_add_fake_face | CollisionGobjAddFakeFace */
#include "sf3/recovered.h"

/* CollisionGobjAddFakeFace: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800B8F24); symbols relocated to SF3 addresses. */

void CollisionGobjAddFakeFace(uint8_t *gobj, void *face_, uint8_t *link, uint8_t flags)
{
    typedef struct SfFakeFaceSrc {
        int32_t count;
        int32_t v[4][4];
        int32_t normal[3];
    } SfFakeFaceSrc;
    typedef struct SfFakeAnimFace {
        SfAddress link_00;
        uint8_t *tex_04;
        int16_t *normal_08;
        int16_t normal_0c[4];
        int32_t count_14;
        int16_t *verts_18[4];
    } SfFakeAnimFace;
    typedef struct SfFakeFace {
        struct SfFakeFace *prev_00;
        struct SfFakeFace *next_04;
        SfFakeAnimFace face_08;
    } SfFakeFace;
    typedef struct SfFakeBits {
        uint16_t low : 4;
        uint16_t id : 10;
        uint16_t high : 2;
    } SfFakeBits;
    typedef struct SfFakePool {
        int32_t count;
        SfFakeFace faces[30];
    } SfFakePool;
#define face ((SfFakeFaceSrc *)face_)
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })
    SfFakePool *pool = (SfFakePool *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 288) + 8056);
    SfFakeFace *fake;
    SfFakeAnimFace *af;
    int32_t i;

    if (pool->count < 30) {
        fake = &pool->faces[pool->count];
        af = &fake->face_08;
        af->count_14 = face->count;
        for (i = 0; i < face->count; i++) {
            af->verts_18[i][0] = face->v[i][0];
            af->verts_18[i][1] = face->v[i][1];
            af->verts_18[i][2] = face->v[i][2];
            af->verts_18[i][3] = 0;
        }
        af->normal_0c[0] = face->normal[0];
        af->normal_0c[1] = face->normal[1];
        af->normal_0c[2] = face->normal[2];
        af->normal_0c[3] = 0;
        af->normal_08 = af->normal_0c;
        *af->tex_04 = flags;
        BIT_ARRAY_SET(&fake->face_08.normal_0c[3], 15);
        if (link) {
            fake->face_08.normal_0c[3] = (fake->face_08.normal_0c[3] & 0xC00F) | (((*(int16_t *)(link + 2) + 1) & 0x3FF) * 16);
        } else {
            ((SfFakeBits *)&fake->face_08.normal_0c[3])->id = 0;
        }
        if (link) {
            fake->face_08.link_00 = *(SfAddress *)(link + 8);
        } else {
            fake->face_08.link_00 = 0;
        }
        fake->prev_00 = 0;
        fake->next_04 = *(SfFakeFace **)(*(uint8_t **)(gobj + 8) + 40);
        *(SfFakeFace **)(*(uint8_t **)(gobj + 8) + 40) = fake;
        if (fake->next_04) {
            fake->next_04->prev_00 = fake;
        }
        pool->count++;
    }
#undef face
#undef BIT_ARRAY_SET
}

/* SF3 unit: face_list_negate_y | iFaceListNegateY */
#include "sf3/recovered.h"

/* iFaceListNegateY: SYPHON.MAP name (SF2 counterpart after CollisionGobjAddFakeFace, same size 320, same numNegated / negatedList globals). Restores (negate == 0) or negates the Y of every face of the list's nodes, tracking negated faces with flag 0x8000. Shared face/flags locals at function scope and a block-local count give retail's register allocation. */

typedef struct SfNegFace {
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t flags;
} SfNegFace;

typedef struct SfNegNode {
    uint32_t pad_00;
    struct SfNegNode *next;
    uint32_t pad_08[2];
    SfNegFace *origin;
    uint32_t pad_14[2];
    int32_t count;
    SfNegFace *faces[1];
} SfNegNode;

extern int32_t numNegated;
extern SfNegFace *negatedList[];

void iFaceListNegateY(uint8_t *list, uint8_t negate)
{
    SfNegNode *node = *(SfNegNode **)(list + 40);
    SfNegFace *face;
    int32_t i;
    int32_t n;
    uint16_t flags;

    if (!negate) {
        int32_t count = numNegated;
        for (i = 0; i < count; i++) {
            face = negatedList[i];
            face->y = -face->y;
            flags = face->flags;
            face->flags = flags & 0x7FFF;
        }
        numNegated = 0;
        while (node != NULL) {
            node->origin->y = -node->origin->y;
            node = node->next;
        }
    } else {
        while (node != NULL) {
            n = node->count;
            for (i = 0; i < n; i++) {
                face = node->faces[i];
                flags = face->flags;
                if (!(flags & 0x8000)) {
                    face->y = -face->y;
                    negatedList[numNegated++] = face;
                    face->flags = flags | 0x8000;
                }
            }
            node->origin->y = -node->origin->y;
            node = node->next;
        }
    }
}
/* SF3 unit: face_list_transform_emd | iFacelistTransformEmdGameObjectFaces */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/face_list_transform_emd.c,
 * blob 43b54f7f2ee9e4e1f0a3e537b73b16d7748602fc.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
typedef int32_t FacePointerInt;
#define SF_FACE_REG(reg) __asm__(reg)
#define SF_FACE_STORE_ORDER() __asm__ volatile("" : : : "memory")
#else
typedef intptr_t FacePointerInt;
#define SF_FACE_REG(reg)
#define SF_FACE_STORE_ORDER() ((void)0)
#endif

/* Transform the two face lists in model groups. A vertex marked 0x8000
 * already has an output entry for this group. Indices in the temporary
 * table are measured in four-byte words from the first input vertex. */
void iFacelistTransformEmdGameObjectFaces(uint8_t *obj)
{
    typedef struct {
        int16_t x, y, z, flags;
    } Vertex;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t m[9], pad;
        int32_t t[3];
    } Matrix;
    typedef struct {
        uint8_t pad[11];
        uint8_t flags;
        Matrix *matrix;
        int32_t unknown;
        int16_t id;
    } Model;
    typedef struct Face {
        int32_t prev;
        struct Face *next;
        Model *model;
        int32_t texture;
        Vertex *normal;
        int16_t local[4];
        int32_t count;
        Vertex *vertices[0]; /* Variable-length tail. */
    } Face;
    enum { TAG_FROM_MODEL = offsetof(Face, local) + 3 * sizeof(int16_t) - offsetof(Face, model) };
    extern void PushMatrix(void), PopMatrix(void);
    extern void SetRotMatrix(Matrix *), SetTransMatrix(Matrix *);
    extern void RotTransSV(Vertex *, Vertex *, int32_t *);
    extern Vec *ApplyRotMatrix(Vertex *, Vec *);
    struct {
        Matrix m;
        int16_t indices[256];
    } work;
    int32_t flag[2];
    Vec rotated;
    uint8_t *base = *(uint8_t **)(obj + 8);
    Vertex *output = (Vertex *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 288) + 0x28fc);
    int32_t total;
    uint32_t pass;
    total = 0;
    PushMatrix();
    for (pass = 0; pass < 2; pass++) {
        uint8_t *list = pass ? **(uint8_t ***)(*(uint8_t **)(obj + 32) + 248) + 424 : base;
        Face **head = (Face **)(list + 40);
        Face *f = *head;
        Face *prev = 0;
        while (f) {
            Model *model = f->model;
            if (model) {
                Matrix *src = model->matrix;
                Vertex *start = f->vertices[0];
                int32_t first, used;
                int32_t k;
                Matrix *mat = &work.m;
                /* The two passes through the sign conversion are both
                 * present in retail, including the overwritten stores. */
                work.m.m[0] = src->m[0];
                work.m.m[1] = -src->m[1];
                work.m.m[2] = src->m[2];
                work.m.m[3] = -src->m[3];
                work.m.m[4] = src->m[4];
                work.m.m[5] = -src->m[5];
                work.m.m[6] = src->m[6];
                work.m.m[7] = -src->m[7];
                work.m.m[8] = src->m[8];
                work.m.t[0] = src->t[0];
                work.m.t[1] = -src->t[1];
                work.m.t[2] = src->t[2];
                work.m.m[1] = -work.m.m[1];
                work.m.m[3] = -work.m.m[3];
                work.m.m[5] = -work.m.m[5];
                work.m.m[7] = -work.m.m[7];
                work.m.t[1] = -work.m.t[1];
                SetRotMatrix(mat);
                SetTransMatrix(mat);
                first = total;
                used = 0;
                while (f->model == model) {
                    Model **slot = &f->model;
                    register int32_t count SF_FACE_REG("$23") = f->count;
                    Vertex *normal = f->normal;
                    Face *next = f->next;
                    Vertex **p;
                    Vertex **vertices = f->vertices;
                    if (count > 0) {
                        p = vertices;
                        do {
                            if (total >= 255)
                                goto done;
                            if (!((*p)->flags & 0x8000)) {
                                register Vertex *dest = output + total;
                                RotTransSV(*p, dest, flag);
                                work.indices[used] = (int32_t *)*p - (int32_t *)start;
                                used++;
                                output[total].flags = (*p)->flags;
                                (*p)->flags |= 0x8000;
                                *p = output + total++;
                            } else {
                                int32_t k;
                                for (k = 0; k < used; k++)
                                    if ((Vertex *)((int32_t *)start + work.indices[k]) == *p)
                                        break;
                                *p = output + (first + k);
                            }
                        } while ((FacePointerInt)++p < count * (FacePointerInt)sizeof(*p) + (FacePointerInt)vertices);
                    }
                    ApplyRotMatrix(normal, &rotated);
                    normal->x = rotated.x;
                    normal->y = rotated.y;
                    SF_FACE_STORE_ORDER();
                    normal->z = *(uint16_t *)&rotated.z;
                    normal->flags = 0;
                    (*(int16_t *)((uint8_t *)slot + TAG_FROM_MODEL)) =
                        ((*(int16_t *)((uint8_t *)slot + TAG_FROM_MODEL)) & 0xc00f) |
                        ((((model->id & 1023) + 1) & 1023) << 4);
                    {
                        register int16_t *tag = (int16_t *)((uint8_t *)slot + TAG_FROM_MODEL);
                        if (model->flags & 4) {
                            uint32_t *flagWords = (uint32_t *)tag;
                            int32_t bitIndex = 14;
                            int32_t wordIndex;
                            uint32_t bitMask;
                            uint32_t byteOffset = (uintptr_t)flagWords & 3;
                            if (byteOffset) {
                                bitIndex += byteOffset << 3;
                                flagWords = (uint32_t *)((uintptr_t)flagWords & ~(uintptr_t)3u);
                            }
                            wordIndex = bitIndex >> 5;
                            bitMask = 1u << (bitIndex & 0x1f);
                            flagWords[wordIndex] |= bitMask;
                        }
                    }
                    if (prev) {
                        prev->next = next;
                        f->next = *head;
                        *head = f;
                    } else
                        prev = f;
                    f = next;
                }
                /* Clear the temporary markers on the original vertices. */
                for (k = 0; k < used; k++) {
                    register int32_t offset = work.indices[k] * 4;
                    ((Vertex *)((uintptr_t)start + offset))->flags &= 0x7fff;
                }
            } else {
                prev = f;
                f = f->next;
            }
        }
    }
done:
    PopMatrix();
}

/* SF3 unit: face_list_prepare | iFaceListCollectGameObjectPolys iFaceListPrepare iFaceListRevert */
#include "sf3/recovered.h"

/* iFaceListCollectGameObjectPolys / iFaceListPrepare / iFaceListRevert: names from the SF2 SYPHON.MAP counterparts (same order and sizes 148/236/236; callees GetSp, iFaceListNegateY, iFacelistTransformEmdGameObjectFaces, GobjCollideLoop named from the same MAP). The calls run on the scratchpad stack unless GetSp() says the stack is already there; the switch uses the shared sequences of sf3/scratchpad.h with the call inside the asm block (arguments evaluated into registers first). Compiled with gcc-2.7.2-psx. */
#include "sf3/scratchpad.h"

extern int32_t GetSp(void);
extern void iFaceListNegateY(uint8_t *list, int32_t mode);
extern void iFacelistTransformEmdGameObjectFaces(uint8_t *gobj);
extern void GobjCollideLoop(uint8_t *gobj);

/* Two-argument call on the scratchpad stack, built from the shared ENTER/LEAVE sequences in
   sf3/scratchpad.h: the arguments are evaluated into registers before the stack switch. */
#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL2(fn, a, b)                                      \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"        \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                 \
                      : : "r" (a), "r" (b)                                   \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL2(fn, a, b) fn(a, b)
#endif

#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL1(fn, a)                                         \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tjal " #fn "\n\t"                       \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                          \
                      : : "r" (a)                                            \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL1(fn, a) fn(a)
#endif

void iFaceListCollectGameObjectPolys(uint8_t *gobj)
{
    if (gobj) {
        if (GetSp() > 0) {
            iFacelistTransformEmdGameObjectFaces(gobj);
        } else {
            FACE_SCRATCHPAD_CALL1(iFacelistTransformEmdGameObjectFaces, gobj);
        }
        FACE_SCRATCHPAD_CALL1(GobjCollideLoop, gobj);
    }
    SF_LOAD_DELAY_NOP();
}
void iFaceListPrepare(uint8_t *gobj)
{
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf8)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 1);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 1);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 1);
        } else {
                FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 1);
        }
    }
    SF_LOAD_DELAY_NOP();
}
void iFaceListRevert(uint8_t *gobj)
{
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf8)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 0);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 0);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 0);
        } else {
                FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 0);
        }
    }
    SF_LOAD_DELAY_NOP();
}
