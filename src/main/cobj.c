/* SF3 unit: cobj_info_add | iCobjInfoAdd */
#include "sf3/recovered.h"

typedef struct SfCobjInfoView {
    uint8_t pad_00[16];
    struct SfCobjInfoView *next_10;
} SfCobjInfoView;

uint32_t iCobjInfoAdd(SfCobjInfoView *info, SfCobjInfoView **list)
{
    SfCobjInfoView *node = *list;

    while (node != NULL && node != info) {
        node = node->next_10;
    }
    if (node == info) {
        return 0;
    }
    info->next_10 = *list;
    *list = info;
    return 1;
}

/* SF3 unit: cobj_add | iCobjAdd */
#include "sf3/recovered.h"

/* iCobjAdd: name from the SF2 prototype SYPHON.MAP (neighbour after iCobjInfoAdd, same 204-byte size and references as SF2 0x800927DC); copies a collision object record into a node from mCobjInfoUnusedList unless its owner is already listed. Assembler -G8 reproduces the load-delay nop before the gp store. */

/* mCobjInfoUnusedList is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfCobjNode {
    uint32_t owner_00;
    uint8_t pad_04[3];
    uint8_t pooled_07;
    uint8_t pad_08[8];
    struct SfCobjNode *next_10;
} SfCobjNode;

extern SfCobjNode *mCobjInfoUnusedList;
extern uint32_t iCobjInfoAdd(SfCobjNode *info, SfCobjNode **list);

uint32_t iCobjAdd(SfCobjNode *info, SfCobjNode **list)
{
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (mCobjInfoUnusedList == NULL)
        return 0;
    node = *list;
    while (node != NULL && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = mCobjInfoUnusedList;
    mCobjInfoUnusedList = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    iCobjInfoAdd(fresh, list);
    return 1;
}
/* SF3 unit: cobj_remove | iCobjRemove */
#include "sf3/recovered.h"

/* mCobjInfoUnusedList is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfCobjNodeView {
    uint32_t owner_00;
    uint8_t pad_04[3];
    uint8_t pooled_07;
    uint8_t pad_08[8];
    struct SfCobjNodeView *next_10;
} SfCobjNodeView;

extern SfCobjNodeView *mCobjInfoUnusedList;

uint32_t iCobjRemove(uint32_t owner, SfCobjNodeView **list)
{
    SfCobjNodeView *node;
    SfCobjNodeView *previous = NULL;

    for (node = *list; node != NULL; node = node->next_10) {
        if (node->owner_00 == owner) {
            break;
        }
        previous = node;
    }
    if (node == NULL) {
        return 0;
    }
    if (previous == NULL) {
        *list = node->next_10;
    } else {
        previous->next_10 = node->next_10;
    }
    if (node->pooled_07 == 1) {
        node->next_10 = mCobjInfoUnusedList;
        mCobjInfoUnusedList = node;
    } else {
        node->next_10 = NULL;
    }
    return 1;
}

/* SF3 unit: cobj_add_bullet_window_gobj | CobjAddBulletCollisionBoxGobj CobjAddWindowGobj */
#include "sf3/recovered.h"

/* CobjAddBulletCollisionBoxGobj/CobjAddWindowGobj: names and gCobjDummySector_Gobj from the SF2 SYPHON.MAP (same position after iCobjRemove). Started from SF2 main-b's WIP; the window flag is computed into a uint8_t local before the stores. Compiled with gcc-2.7.2-psx. */

int32_t CobjAddBulletCollisionBoxGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

int32_t CobjAddWindowGobj(SfAddress gobj, uint8_t box, SfAddress data, uint8_t window)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern int32_t iCobjAdd(void *info, uint8_t *list);
    struct {
        SfAddress gobj;
        uint8_t kind;
        uint8_t box;
        uint8_t flags;
        uint8_t pad;
        uint8_t used;
        uint8_t pad2[3];
        SfAddress data;
        SfAddress next;
    } info;
    info.gobj = gobj;
    info.box = box;
    { uint8_t f = (window != 0) << 1; info.kind = 2; info.flags = f; }
    info.pad = 0;
    info.data = data;
    info.used = 0;
    info.next = 0;
    iCobjAdd(&info, gCobjDummySector_Gobj + 0x30);
    return 1;
}
/* SF3 unit: collision_box_add | CobjAddCollisionBoxGobj */
#include "sf3/recovered.h"

int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner,uint32_t unused_1,uint32_t unused_2,uint8_t enable_bit_1,uint8_t enable_bit_2)
{
    (void)unused_1;
    (void)unused_2;
    if(enable_bit_1)SF_COBJ_FLAGS(owner)->flags_0b|=2u;
    if(enable_bit_2)SF_COBJ_FLAGS(owner)->flags_0b|=4u;
    return 1;
}

/* SF3 unit: collision_box_remove | CobjRemoveCollisionBoxGobj */
#include "sf3/recovered.h"

int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner)
{
    SF_COBJ_FLAGS(owner)->flags_0b&=0xf9u;
    return 1;
}

/* SF3 unit: cobj_remove_bullet_collision_box_gobj | CobjRemoveBulletCollisionBoxGobj */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_remove_wrappers.c, SF2 retail 0x8009761C); names from the SF2 SYPHON.MAP. */

int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

/* SF3 unit: cobj_remove_window_gobj | CobjRemoveWindowGobj */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_remove_wrappers.c, SF2 retail 0x80097644); names from the SF2 SYPHON.MAP. */

int32_t CobjRemoveWindowGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x30);
    return 1;
}

/* SF3 unit: cobj_init | CobjInit */
#include "sf3/recovered.h"

/* CobjInit: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x8009766C); symbols relocated to SF3 addresses. */

int32_t CobjInit(void)
{
    typedef struct SfCiInfo { uint8_t data_00[20]; } SfCiInfo;
    typedef struct SfCiSector {
        SfAddress w_00;
        uint8_t pad_04[0x10];
        SfAddress w_14;
        uint8_t b_18;
        uint8_t b_19;
        uint8_t b_1a;
        uint8_t b_1b;
        uint8_t b_1c;
        uint8_t pad_1d[3];
        int32_t w_20;
        int32_t w_24;
        int32_t list_28[5];
        int32_t w_3c;
    } SfCiSector;
    typedef struct SfCiFace {
        uint8_t pad_00[8];
        int16_t *normal_08;
        int16_t normal_0c[4];
        int32_t count_14;
        int16_t *verts_18[4];
    } SfCiFace;
    extern SfCiInfo mCobjInfoAllocation[];
    extern uint8_t *mCobjInfoUnusedList;
    extern SfCiSector gCobjDummySector_RotBox;
    extern SfCiSector gCobjDummySector_Gobj;
    extern SfCiFace tempAnimFace;
    extern SfCiFace losAnimFace;
    extern int16_t tempAnimFaceVertices[4][4];
    extern SfCiSector *gTerrSector;
    extern int32_t gTerrSectorCount;
    int32_t iCobjInfoAdd(uint8_t *info, uint8_t **list);
    int32_t i;
    int32_t j;

    mCobjInfoUnusedList = 0;
    for (i = 1; i < 115; i++) {
        iCobjInfoAdd(mCobjInfoAllocation[i].data_00, &mCobjInfoUnusedList);
    }
    gCobjDummySector_RotBox.w_00 = 0;
    gCobjDummySector_RotBox.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_RotBox.list_28[i] = 0;
    }
    gCobjDummySector_Gobj.w_00 = 0;
    gCobjDummySector_Gobj.w_14 = 0;
    for (i = 4; i >= 0; i--) {
        gCobjDummySector_Gobj.list_28[i] = 0;
    }
    tempAnimFace.verts_18[0] = tempAnimFaceVertices[0];
    tempAnimFace.verts_18[1] = tempAnimFaceVertices[1];
    tempAnimFace.verts_18[2] = tempAnimFaceVertices[2];
    tempAnimFace.verts_18[3] = tempAnimFaceVertices[3];
    tempAnimFace.normal_08 = tempAnimFace.normal_0c;
    losAnimFace.normal_08 = losAnimFace.normal_0c;
    for (i = 0; i < gTerrSectorCount; i++) {
        gTerrSector[i].w_14 = gTerrSector[i].w_00;
        gTerrSector[i].b_18 = 3;
        gTerrSector[i].b_19 = 1;
        gTerrSector[i].b_1a = 0;
        gTerrSector[i].b_1b = 0;
        gTerrSector[i].w_20 = 0;
        gTerrSector[i].b_1c = 0;
        gTerrSector[i].w_24 = 0;
        for (j = 4; j >= 0; j--) {
            gTerrSector[i].list_28[j] = 0;
        }
    }
    return 1;
}

/* SF3 unit: cobj_handle_hot_box_xz | CobjHandleHotBoxXZ */
#include "sf3/recovered.h"

/* CobjHandleHotBoxXZ: SYPHON.MAP name (SF2 counterpart after CobjInit, same code apart from the player record stride: SF3 0x594). Reports whether the player's current sector flag byte (+317) for the hotbox's sector is set; always returns 1. */

typedef struct SfPlayerHotboxView {
    uint8_t pad_000[0xF8];
    uint8_t **sector_f8;
    uint8_t pad_0fc[0x594 - 0xFC];
} SfPlayerHotboxView;

extern SfPlayerHotboxView gPlayerHotboxInfo[] __asm__("gPlayerInfo");

int32_t CobjHandleHotBoxXZ(uint8_t **cobj, uint8_t *player, uint8_t *inside)
{
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(*cobj + 16) + 32);

    if (box == (uint8_t *)-1) {
        *inside = 0;
    } else {
        *inside = (*gPlayerHotboxInfo[*(int32_t *)(player + 32)].sector_f8 + *(int16_t *)(box + 2))[317] != 0;
    }
    return 1;
}
/* SF3 unit: cobj_handle_hot_box | CobjHandleHotBox */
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

/* SF3 unit: cobj_loop | CobjLoop */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t;

/* SF3 MAIN 0x8009A4AC (1112 bytes). CobjLoop: SF2 prototype SYPHON.MAP name. Fresh C from the SF3 disassembly:
 * walks the collision-object lists of the queried sector (bit-array visibility test, per-object callbacks). The
 * scratchpad-stack call uses a file-local SF_SCRATCHPAD_ASM_CALL2 inline-asm macro in the style of the established
 * sf3/scratchpad.h SF_SCRATCHPAD_* macros (allowed by user decision). Whole function rebuilds byte-exact. */
extern void EGSMiscMemset(void *p, int32_t v, int32_t n);
#define SF_SCRATCHPAD_ASM_CALL2(fn, a, b) \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t" \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)" \
                      : : "r" (a), "r" (b) \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24", \
                        "$25", "$31", "memory")

int32_t CobjLoop(void *qv)
{
    typedef struct SfClObj { void *box_00; uint8_t b_04; uint8_t b_05; uint8_t b_06; uint8_t b_07; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(struct SfClObj *, int32_t, uint8_t *); struct SfClObj *next_10; } SfClObj;
    typedef uint8_t SfClResult;
    typedef struct { uint8_t *data_00; uint8_t pad_04[16]; int32_t w_14; uint8_t pad_18[16]; SfClObj *lists_28[5]; uint32_t lo_3c : 8; uint32_t active_3c : 1; uint32_t hi_3c : 23; } SfClSector;
    typedef struct { uint32_t flags_00; uint8_t pad_04[68]; } SfClBox;
    typedef struct SfClQuery { int16_t sector_00; uint8_t pad_02[2]; int32_t kind_04; uint8_t b_08; uint8_t pad_09[3]; void (*func_0c)(void *, void *, SfClResult *); uint8_t pad_10[136]; void (*func_98)(SfClObj *, void *, SfClResult *); uint8_t *gobj_9c; uint8_t pad_a0[16]; uint8_t *gobj_b0; } SfClQuery;
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define BIT_ARRAY_SET(ptr, idx) do { \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1u << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    } while (0)
    extern uint8_t *gLevData;
    extern SfClSector *gTerrSector;
    extern int32_t gTerrSectorCount;
    extern int32_t D_80121F7C;
    extern SfClSector gCobjDummySector_Gobj;
    extern SfClSector gCobjDummySector_RotBox;
    extern void EGSDisplayGetSectorRotBoxList(uint8_t *data, uint32_t *count, SfClBox **list);
    extern void HotboxCallback(SfClObj *info, int32_t kind, uint8_t *gobj);
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all);
    SfClQuery *q = qv;
    SfClResult res;
    uint32_t count;
    SfClBox *list;
    uint8_t *gobj;
    uint8_t *ids;
    uint32_t *hit;
    uint32_t *inside;
    SfClSector *sector;
    SfClObj *obj;
    int32_t i;
    uint32_t j;
    uint8_t rotbox;
    uint8_t done;
    int32_t kind;
    int32_t id;
    int32_t n;
    void (*fn)(SfClObj *, int32_t, uint8_t *);

    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        {
            int32_t word = bit >> 5;
            int32_t shift = bit & 0x1f;
            bits[word] |= 1 << shift;
        }
    }

    gobj = q->gobj_b0;
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 0x57C);
    hit = *(uint32_t **)(*(uint8_t **)(gobj + 32) + 0x578);
    EGSMiscMemset(inside, 0, D_80121F7C);
    if (q->sector_00 < 0)
        return 0;
    ids = gLevData + (q->sector_00 * 16 + 144);
    for (i = -3; ; i++) {
        switch (i) {
        default:
            if (i == -1) {
                n = q->sector_00;
                if (n < gTerrSectorCount && n >= 0)
                    sector = &gTerrSector[n];
                else
                    sector = 0;
            } else {
                n = ids[i];
                if (n < gTerrSectorCount)
                    sector = &gTerrSector[n];
                else
                    sector = 0;
            }
            break;
        case -2:
            sector = &gCobjDummySector_RotBox;
            break;
        case -3:
            sector = &gCobjDummySector_Gobj;
            break;
        }
        if (!sector)
            break;
        if (q->func_0c && sector->w_14)
            q->func_0c(&sector->w_14, &q->func_0c, &res);
        else
            res = 1;
        sector->active_3c = res != 0;
        if (!res)
            continue;
        {
        SfClObj info;
        rotbox = 0;
        j = 0;
        kind = q->kind_04;
        info.box_00 = 0;
        info.b_04 = 1;
        info.b_05 = 1;
        info.b_06 = 0;
        info.b_07 = 0;
        info.func_0c = 0;
        info.b_08 = 0;
        info.next_10 = 0;
        if (i >= -1 && (kind == 4 || kind == 0)) {
            rotbox = 1;
            EGSDisplayGetSectorRotBoxList(sector->data_00, &count, &list);
            obj = &info;
        } else {
            obj = sector->lists_28[kind];
        }
        while (obj) {
            done = 0;
            if (rotbox) {
                for (;;) {
                    uint32_t f;
                    if (j >= count) {
                        done = 1;
                        break;
                    }
                    info.box_00 = &list[j];
                    if (kind == 4 && ((f = list[j].flags_00) & 0xFF)) {
                        info.func_0c = HotboxCallback;
                        q->gobj_9c = q->gobj_b0;
                        id = (int32_t)f >> 20;
                        obj->b_08 = BIT_ARRAY_TEST(hit, id);
                        setBit(inside, id);
                        break;
                    }
                    j++;
                }
                if (done)
                    break;
            }
            if (q->func_98) {
                res = 0;
                q->func_98(obj, &q->func_98, &res);
                fn = obj->func_0c;
                if (fn && (res ? !obj->b_08 : obj->b_08 == 1))
                    fn(obj, q->kind_04, q->gobj_9c);
                if (res && q->b_08 == 1)
                    return 1;
            }
            if (rotbox)
                j++;
            else
                obj = obj->next_10;
        }
        }
    }
    SF_SCRATCHPAD_ASM_CALL2(iCobjForceExitFromHotboxesInActiveSectors, gobj, 1);
    return 1;
#undef BIT_ARRAY_TEST
#undef BIT_ARRAY_SET
}

/* SF3 unit: i_cobj_force_exit_from_hotboxes_in_active_sectors | iCobjForceExitFromHotboxesInActiveSectors */
#include "sf3/recovered.h"

/* iCobjForceExitFromHotboxesInActiveSectors 0x8009A904 (772 bytes): SF2 prototype SYPHON.MAP name;
 * CobjForceExitFromHotboxesInActiveSectors (0x8009AC08) calls it with all=0. Fresh C from the SF3
 * disassembly (copilot round 9). Walks the active sector and its neighbours and forces the gobj out of
 * every hotbox it is in. Keys: the sector dispatch is a nested if/else chain (retail's -1, default,
 * -2, -3 body order; a switch builds a compare tree), and the hotbox event is written through a
 * local pointer. Field names are guesses. */
typedef struct {
    uint8_t *box;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t hit;
    void (*callback)();
    int32_t data;
} SfCfeEvent;

typedef struct {
    uint8_t *gobj;
    uint8_t pad04[0xF4];
    uint8_t **camera;
    uint8_t padFC[0x594 - 0xFC];
} SfCfePlayer;

typedef struct {
    uint8_t pad00[0x90];
    uint8_t neighbours[1][16];
} SfCfeLev;

extern SfCfePlayer gPlayerInfo[];
extern uint8_t *gLevData;
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern uint8_t gCobjDummySector_RotBox[];
extern uint8_t gCobjDummySector_Gobj[];
extern void HotboxCallback();
extern void EGSDisplayGetSectorRotBoxList(int32_t *anim, uint32_t *count, uint8_t **boxes);
extern void iHotboxAddToQueue(int32_t *anim, uint8_t *box, uint8_t *gobj);

static inline uint8_t sfCfeBitTest(uint32_t *bits, int32_t index)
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

void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all)
{
    SfCfeEvent ev;
    SfCfeEvent *e;
    uint32_t count;
    uint8_t *boxes;
    int32_t player;
    int32_t sector;
    int32_t i;
    uint32_t j;
    uint8_t *s;
    uint8_t *nb;
    uint32_t *inside;
    uint32_t *exited;

    if (gobj != gPlayerInfo[0].gobj)
        player = gobj == gPlayerInfo[1].gobj ? 1 : -1;
    else
        player = 0;
    sector = *(int16_t *)(*gPlayerInfo[player].camera + 0x1A0);
    if (sector < 0)
        return;
    nb = ((SfCfeLev *)gLevData)->neighbours[sector];
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 0x20) + 0x578);
    exited = *(uint32_t **)(*(uint8_t **)(gobj + 0x20) + 0x57C);
    ev.box = 0;
    ev.b4 = 1;
    ev.b5 = 1;
    ev.b6 = 0;
    ev.b7 = 0;
    ev.callback = HotboxCallback;
    ev.hit = 0;
    ev.data = 0;
    for (i = -1;; i++) {
        if (i != -3) {
            if (i != -2) {
                if (i == -1) {
                    s = 0;
                    if (sector < gTerrSectorCount && sector >= 0)
                        s = gTerrSector + sector * 64;
                } else if (nb[i] < gTerrSectorCount)
                    s = gTerrSector + nb[i] * 64;
                else
                    s = 0;
            } else
                s = gCobjDummySector_RotBox;
        } else
            s = gCobjDummySector_Gobj;
        if (!s)
            return;
        if (all && (*(uint32_t *)(s + 0x3C) & 0x100))
            continue;
        EGSDisplayGetSectorRotBoxList(*(int32_t **)s, &count, &boxes);
        e = &ev;
        for (j = 0; j < count; j++) {
            uint8_t *box = boxes + j * 0x48;
            int32_t w = *(int32_t *)box;
            int32_t id;

            if (!(uint8_t)w)
                continue;
            id = w >> 20;
            if (!sfCfeBitTest(inside, id))
                continue;
            if (all && sfCfeBitTest(exited, id))
                continue;
            e->box = box;
            e->hit = 1;
            iHotboxAddToQueue(*(int32_t **)s, box, gobj);
        }
    }
}

/* SF3 unit: cobj_force_exit_from_hotboxes_in_active_sectors | CobjForceExitFromHotboxesInActiveSectors */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_remove_wrappers.c, SF2 retail 0x800983E8); names from the SF2 SYPHON.MAP. */

void CobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj)
{
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, int32_t all);
    iCobjForceExitFromHotboxesInActiveSectors(gobj, 0);
}

/* SF3 unit: anim_face_unit_normal | AnimFaceCalculateUnitNormal */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/anim_face_normal.c, SF2 retail 0x8009AE80); names from the SF2 SYPHON.MAP. */

void AnimFaceCalculateUnitNormal(uint8_t *face)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    extern void LOSVectorNormal(int32_t *in, int32_t *out);
    int32_t a[4];
    int32_t b[4];
    int32_t n[4];
    int16_t *normal = *(int16_t **)(face + 8);
    a[0] = (*(int16_t **)(face + 0x20))[0] - (*(int16_t **)(face + 0x1C))[0];
    a[1] = (*(int16_t **)(face + 0x20))[1] - (*(int16_t **)(face + 0x1C))[1];
    a[2] = (*(int16_t **)(face + 0x20))[2] - (*(int16_t **)(face + 0x1C))[2];
    b[0] = (*(int16_t **)(face + 0x18))[0] - (*(int16_t **)(face + 0x1C))[0];
    b[1] = (*(int16_t **)(face + 0x18))[1] - (*(int16_t **)(face + 0x1C))[1];
    b[2] = (*(int16_t **)(face + 0x18))[2] - (*(int16_t **)(face + 0x1C))[2];
    OuterProduct0(a, b, n);
    LOSVectorNormal(n, n);
    normal[0] = n[0];
    normal[1] = n[1];
    normal[2] = n[2];
}

/* SF3 unit: face_list | AddFaceToFaceList */
#include "sf3/recovered.h"

uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node)
{
    uint32_t head;
    node[0] = 0;
    head = *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40);
    node[1] = head;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40) = (uint32_t)(uintptr_t)node;
    head = node[1];
    if (head)
        *(uint32_t *)(uintptr_t)head = (uint32_t)(uintptr_t)node;
    return 1;
}

/* SF3 unit: face_list_calculate_human_box | iFaceListCalculateHumanBox */
#include "sf3/recovered.h"

/* iFaceListCalculateHumanBox: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x8009AFC8); symbols relocated to SF3 addresses. */

void iFaceListCalculateHumanBox(uint8_t *gobj, int32_t *box)
{
    typedef struct SfHumanBoxBones { int8_t frame[5]; } SfHumanBoxBones;
    extern SfHumanBoxBones iFaceListHumanBoxBones;
    SfHumanBoxBones bones = iFaceListHumanBoxBones;
    int32_t pos[3];
    uint8_t *model;
    const SfFrame *relative;
    int32_t i;

    model = *(uint8_t **)(gobj + 8);
    relative = *(const SfFrame **)(model + 12);
    box[0] = box[1] = -32;
    box[4] = box[5] = 32;
    box[2] = -19;
    box[6] = 19;
    for (i = 0; i < 5; i++) {
        EGSFrameGetPosition((*(const SfFrame ***)(model + 24))[bones.frame[i]], relative, (uint32_t *)pos);
        if (bones.frame[i] == 0) {
            pos[1] += 24;
        } else if (bones.frame[i] == 8 || bones.frame[i] == 2) {
            pos[2] += 32;
        }
        if (pos[0] < box[0]) {
            box[0] = pos[0];
        } else if (box[4] < pos[0]) {
            box[4] = pos[0];
        }
        if (pos[1] < box[1]) {
            box[1] = pos[1];
        } else if (box[5] < pos[1]) {
            box[5] = pos[1];
        }
        if (pos[2] < box[2]) {
            box[2] = pos[2];
        } else if (box[6] < pos[2]) {
            box[6] = pos[2];
        }
    }
}

/* SF3 unit: face_list_add_collision_box | iFaceListAddCollisionBox */
#include "sf3/recovered.h"

typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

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

extern uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node);

/* iFaceListAddCollisionBox (SF3 retail MAIN 0x8009DA98, 3640 bytes; SYPHON.MAP name). Ported to SF3 from the SF2 publisher's fresh C
   (SF2 MIT claude-main src/recovered/sf2_face_list_add_collision_box.c, SF2 0x8009B180, same 3640-byte body): the only SF3 change is the
   face-list table pointer, object->[32]->[288] (SF2 +264). SfCollisionBox and the inlined iCollisionSwap as in collision_get_box.c. */

/* iFaceListAddCollisionBox: Adds a collision box for a game object to the object's face list (at most 14 boxes, table at object->[32]->[264] + 3040): takes the model box (Y flipped, min/max Y swapped through the inlined iCollisionSwap) or, for human states 1/2, iFaceListCalculateHumanBox; builds the gobj matrix with the Y row/column negated, its transposed axes, and the eighteen EGSMathFIXMul axis*extent products; then either (simple == 0) the eight corners from corner + i*dx + j*dy + k*dz and the six face normals straight from the axes, or (simple != 0) eight hand-placed corners and AnimFaceCalculateUnitNormal on each face; finally each face gets its gobj index (bits 4..13), bit 14 = set, the mark byte (255 when mirror and ny >= 2896), Y-flipped vertices/normal, and AddFaceToFaceList. KEYS: --expand-div (div-by-zero break of the inlined swap); separate x/y/z vertex-loop counters; corner and box sums written vector-wise; '*= -1' flips (lh); inline merge setter for the gobj index and an inline set/clear helper for bit 14 (address evaluated once). */
typedef struct SfFlSVec { int16_t x, y, z, pad; } SfFlSVec; typedef struct SfFlVec { int32_t x, y, z, pad; } SfFlVec; typedef struct SfFlFace { int32_t w0; uint8_t *mark; SfFlSVec *normalp; int16_t nx, ny, nz; uint16_t flags; int32_t count; SfFlSVec *v[4]; } SfFlFace; typedef struct SfFlBoxFace { uint8_t pad00[8]; SfFlFace face; } SfFlBoxFace; typedef struct SfFlTable { int32_t count; SfFlBoxFace faces[14][3][2]; SfFlSVec verts[14][2][2][2]; } SfFlTable; typedef struct SfFlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfFlMatrix; static inline void SfFlBitAssign(uint16_t *flags, int32_t index, uint8_t on) { if (on) { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1u << (bit & 0x1f); bits[word] |= mask; } else { uint32_t *bits = (uint32_t *)flags; int32_t bit = index; int32_t word; uint32_t mask; uint32_t tag = (uint32_t)bits & 3; if (tag) { bit += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = bit >> 5; mask = 1u << (bit & 0x1f); bits[word] &= ~mask; } } static inline void SfFlSetGobjIndex(SfFlFace *face, int32_t index) { face->flags = (face->flags & 0xc00f) | ((index & 1023) << 4); }

void iFaceListAddCollisionBox(uint8_t *gobj, uint8_t *object, uint32_t set_word,
                              uint32_t mirror_word, uint32_t simple_word)
{
    uint8_t set = (uint8_t)set_word;
    uint8_t mirror = (uint8_t)mirror_word;
    uint8_t simple = (uint8_t)simple_word;
    extern void iFaceListCalculateHumanBox(uint8_t *gobj, SfCollisionBox *box);
    extern void AnimFaceCalculateUnitNormal(SfFlFace *face);
    SfCollisionBox box;
    SfFlMatrix mat;
    SfFlVec ax[3];
    SfFlVec lo[3];
    SfFlVec hi[3];
    SfFlVec origin;
    SfFlVec corner;
    SfFlVec d[3];
    SfFlVec *axes[3];
    SfFlTable *table;
    SfFlMatrix *m;
    SfFlBoxFace *f;
    SfFlSVec *v;
    int32_t i;
    int32_t j;
    int32_t k;
    int32_t x;
    int32_t y;
    int32_t z;

    table = (SfFlTable *)(*(uint8_t **)(*(uint8_t **)(object + 32) + 288) + 3040);
    if (table->count >= 14) {
        return;
    }
    if (gobj[38] != 1 && gobj[38] != 2) {
        box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 16);
        iCollisionSwap(&box.min[1], &box.max[1], 4);
        box.min[1] = -box.min[1];
        box.max[1] = -box.max[1];
    } else {
        iFaceListCalculateHumanBox(gobj, &box);
    }
    m = *(SfFlMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    mat.m[0][0] = m->m[0][0];
    mat.m[0][1] = -m->m[0][1];
    mat.m[0][2] = m->m[0][2];
    mat.m[1][0] = -m->m[1][0];
    mat.m[1][1] = m->m[1][1];
    mat.m[1][2] = -m->m[1][2];
    mat.m[2][0] = m->m[2][0];
    mat.m[2][1] = -m->m[2][1];
    mat.m[2][2] = m->m[2][2];
    mat.t[0] = m->t[0];
    mat.t[1] = -m->t[1];
    mat.t[2] = m->t[2];
    ax[0].x = mat.m[0][0];
    ax[0].y = mat.m[1][0];
    ax[0].z = mat.m[2][0];
    ax[1].x = mat.m[0][1];
    ax[1].y = mat.m[1][1];
    ax[1].z = mat.m[2][1];
    ax[2].x = mat.m[0][2];
    ax[2].y = mat.m[1][2];
    ax[2].z = mat.m[2][2];
    lo[0].x = EGSMathFIXMul(ax[0].x, box.min[0]);
    lo[0].y = EGSMathFIXMul(ax[0].y, box.min[0]);
    lo[0].z = EGSMathFIXMul(ax[0].z, box.min[0]);
    lo[1].x = EGSMathFIXMul(ax[1].x, box.min[1]);
    lo[1].y = EGSMathFIXMul(ax[1].y, box.min[1]);
    lo[1].z = EGSMathFIXMul(ax[1].z, box.min[1]);
    lo[2].x = EGSMathFIXMul(ax[2].x, box.min[2]);
    lo[2].y = EGSMathFIXMul(ax[2].y, box.min[2]);
    lo[2].z = EGSMathFIXMul(ax[2].z, box.min[2]);
    hi[0].x = EGSMathFIXMul(ax[0].x, box.max[0]);
    hi[0].y = EGSMathFIXMul(ax[0].y, box.max[0]);
    hi[0].z = EGSMathFIXMul(ax[0].z, box.max[0]);
    hi[1].x = EGSMathFIXMul(ax[1].x, box.max[1]);
    hi[1].y = EGSMathFIXMul(ax[1].y, box.max[1]);
    hi[1].z = EGSMathFIXMul(ax[1].z, box.max[1]);
    hi[2].x = EGSMathFIXMul(ax[2].x, box.max[2]);
    hi[2].y = EGSMathFIXMul(ax[2].y, box.max[2]);
    hi[2].z = EGSMathFIXMul(ax[2].z, box.max[2]);
    origin.x = mat.t[0];
    origin.y = mat.t[1];
    origin.z = mat.t[2];
    if (!simple) {
        corner.x = origin.x + lo[0].x;
        corner.y = origin.y + lo[0].y;
        corner.z = origin.z + lo[0].z;
        corner.x += lo[1].x;
        corner.y += lo[1].y;
        corner.z += lo[1].z;
        corner.x += lo[2].x;
        corner.y += lo[2].y;
        corner.z += lo[2].z;
        d[0].x = hi[0].x - lo[0].x;
        d[0].y = hi[0].y - lo[0].y;
        d[0].z = hi[0].z - lo[0].z;
        d[1].x = hi[1].x - lo[1].x;
        d[1].y = hi[1].y - lo[1].y;
        d[1].z = hi[1].z - lo[1].z;
        d[2].x = hi[2].x - lo[2].x;
        d[2].y = hi[2].y - lo[2].y;
        d[2].z = hi[2].z - lo[2].z;
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    v = &table->verts[table->count][x][y][z];
                    v->x = corner.x;
                    v->y = corner.y;
                    v->z = corner.z;
                    if (x == 1) {
                        v->x += d[0].x;
                        v->y += d[0].y;
                        v->z += d[0].z;
                    }
                    if (y == 1) {
                        v->x += d[1].x;
                        v->y += d[1].y;
                        v->z += d[1].z;
                    }
                    if (z == 1) {
                        v->x += d[2].x;
                        v->y += d[2].y;
                        v->z += d[2].z;
                    }
                    v->pad = 0;
                }
            }
        }
        /* FORCED (publisher r10): pointer array used only to index the normals; ax[i].x directly is not exact. */
        axes[0] = &ax[0];
        axes[1] = &ax[1];
        axes[2] = &ax[2];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                f = &table->faces[table->count][i][j];
                if (j == 0) {
                    f->face.nx = -axes[i]->x;
                    f->face.ny = -axes[i]->y;
                    f->face.nz = -axes[i]->z;
                } else {
                    f->face.nx = axes[i]->x;
                    f->face.ny = axes[i]->y;
                    f->face.nz = axes[i]->z;
                }
            }
        }
    } else {
        {
            SfFlSVec *w = &table->verts[table->count][0][0][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][0][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][0];

            w->x = origin.x + lo[0].x;
            w->y = origin.y + lo[0].y;
            w->z = origin.z + lo[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][0][1][1];

            w->x = origin.x + hi[2].x;
            w->y = origin.y + hi[2].y;
            w->z = origin.z + hi[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][0][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += lo[1].x;
            w->y += lo[1].y;
            w->z += lo[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][0];

            w->x = origin.x + lo[2].x;
            w->y = origin.y + lo[2].y;
            w->z = origin.z + lo[2].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        {
            SfFlSVec *w = &table->verts[table->count][1][1][1];

            w->x = origin.x + hi[0].x;
            w->y = origin.y + hi[0].y;
            w->z = origin.z + hi[0].z;
            w->x += hi[1].x;
            w->y += hi[1].y;
            w->z += hi[1].z;
        }
        for (x = 0; x < 2; x++) {
            for (y = 0; y < 2; y++) {
                for (z = 0; z < 2; z++) {
                    /* FORCED: single-use pointer local (plain 'table->verts[..][x][y][z].pad = 0' strength-reduces the z index:
                       3632 bytes; reusing the 'v' pointer variable shifts the address registers: 4 words). */
                    SfFlSVec *p = &table->verts[table->count][x][y][z];

                    p->pad = 0;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 2; j++) {
                AnimFaceCalculateUnitNormal(&table->faces[table->count][i][j].face);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlBoxFace *bf = &table->faces[table->count][i][j];

            bf->face.flags = 0;
            SfFlSetGobjIndex(&bf->face, *(int16_t *)(gobj + 2) + 1);
            bf->face.w0 = 0;
            SfFlBitAssign(&bf->face.flags, 14, set);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            SfFlFace *face;

            face = &table->faces[table->count][i][j].face;
            if (mirror && face->ny >= 2896) {
                *face->mark = 255;
            } else {
                *face->mark = 0;
            }
            for (k = 0; k < face->count; k++) {
                face->v[k]->y *= -1;
            }
            face->ny *= -1;
            AddFaceToFaceList(object, (uint32_t *)&table->faces[table->count][i][j]);
        }
    }
    table->count++;
}

/* SF3 unit: get_fuzzy_distance | GetFuzzyDistancePoint2Point */
#include "sf3/recovered.h"

int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

/* SF3 unit: gobj_collide_loop | GobjCollideLoop */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8009E95C: GobjCollideLoop (1,932 bytes), adapted from SF2 main c7c3889 (SF2 1,864 bytes, shape 0.90).
 * SF3 changes: player record +288 (SF2 +264); a new skip of the object whose id equals D_80122046 on level 11
 * (sf_level_index_8012E2C4); the replace path re-derives the object-info row; callee-saved bindings follow SF3 (object s5, node s4).
 * FORCED: SF2 register bindings and empty asm barriers, byte-offset macros, plus one extra empty asm memory barrier. Without the
 * forcing the build is 1,912 bytes / 415 words off. Linked .text is 1,936: 4 trailing alignment bytes are unowned.
 */
void GobjCollideLoop(uint8_t *input)
{
    /* FORCED: SF2 register bindings, empty asm barriers and byte-offset macros kept, plus one extra empty asm memory barrier
     * in the replace path (retail recomputes the object-info row there); see header. */
#define I16(p, n) (*(int16_t *)((uint8_t *)(p) + (n)))
#define U16(p, n) (*(uint16_t *)((uint8_t *)(p) + (n)))
#define I32(p, n) (*(int32_t *)((uint8_t *)(p) + (n)))
#define U32(p, n) (*(uint32_t *)((uint8_t *)(p) + (n)))
#define PTR(p, n) (*(uint8_t **)((uint8_t *)(p) + (n)))
#define TEST(state, n)                                                                                       \
    ({                                                                                                       \
        uint32_t *words = (uint32_t *)(state);                                                               \
        int bit = (n);                                                                                       \
        uint32_t tag = (uintptr_t)words & 3;                                                                 \
        int word;                                                                                            \
        uint32_t bits;                                                                                       \
        register uint32_t mask __asm__("$3");                                                                \
        if (tag) {                                                                                           \
            bit += tag << 3;                                                                                 \
            words = (uint32_t *)((uintptr_t)words & ~3u);                                                    \
        }                                                                                                    \
        word = bit >> 5;                                                                                     \
        bit &= 31;                                                                                           \
        bits = words[word];                                                                                  \
        __asm__ volatile("" : : "r"(bits));                                                                  \
        one = 1;                                                                                             \
        mask = one << bit;                                                                                   \
        (bits & mask) != 0;                                                                                  \
    })
#define POINT(out, frame)                                                                                    \
    do {                                                                                                     \
        uint8_t *point_frame = (frame);                                                                      \
        int32_t y, z;                                                                                        \
        (out).x = I32(point_frame, 20);                                                                      \
        y = I32(point_frame, 24);                                                                            \
        (out).y = y;                                                                                         \
        z = I32(point_frame, 28);                                                                            \
        (out).y = -y;                                                                                        \
        (out).z = z;                                                                                         \
    } while (0)
    typedef struct {
        int32_t x, y, z;
        uint32_t spare;
    } ContactPoint;
    typedef union {
        ContactPoint halves[2];
        int32_t bounds[8];
    } ContactBox;
    typedef struct {
        int16_t rotation[10];
        int32_t x, y, z;
    } ContactFrame;
    extern void GsSetProjection(int32_t);
    extern void EGSDisplaySetAlternateViewpoint(ContactFrame *);
    extern void InitBxv(uint8_t *);
    extern void iFaceListAddCollisionBox(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);
    extern int32_t ParticleFireGetRadius(int32_t);
    extern uint8_t CollisionHumanSphere2Cylinder(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t CollisionHumanSphere2Box(uint8_t *, int32_t, int32_t, uint8_t *);
    extern uint8_t *contactList, *specialModel;
    extern uint16_t specialContact;
    extern ContactFrame contactFrame;
    extern int32_t contactMode;
    extern void *contactScratch, *contactModeBase;
    extern uint8_t contactScratchBase[];
    extern int32_t contactRayX, contactRayY, contactRayZ;
    extern int32_t contactDirX, contactDirY, contactDirZ;
    extern uint8_t *contactObjectInfo;
    extern int16_t sf_level_index_8012E2C4, D_80122046;
    extern uint8_t contactClassParams[];
    extern unsigned int D_8011F1DC[2];
    extern ContactBox contactReplacementBounds;
    struct {
        ContactPoint origin, position;
        ContactBox saved, replacement;
        uint8_t *owner_model;
    } scratch;
    register uint8_t *object __asm__("$21") = input;
    register uint8_t *node __asm__("$20");
    register uint32_t kind;
    register uint32_t grow;
    uint8_t *model;
    uint8_t *other;
    uint8_t *radius;
    register ContactBox *box;
    register uint32_t flags;
    register uint8_t *physics __asm__("$3");
    register uint8_t *owner __asm__("$9");
    register uint32_t one __asm__("$9");
    register uint8_t *info;
    register uint32_t replace __asm__("$8");
    uint32_t saved_replace;
    uint32_t mode;
    int32_t hit, active;
    uint32_t status;

    __asm__("" : "=r"(object) : "0"(object));
    physics = PTR(object, 12);
    node = contactList;
    owner = PTR(object, 8);
    status = U32(physics, 340);
    scratch.owner_model = owner;
    U32(physics, 340) = status & 0xdfffffffU;
    I32(PTR(PTR(object, 32), 288), 3040) = 0;
    GsSetProjection(50);
    POINT(scratch.origin, PTR(PTR(object, 8), 12));
    physics = PTR(object, 12);
    owner = scratch.owner_model;
    __asm__("" : "=r"(owner), "=r"(physics) : "0"(owner), "1"(physics));
    scratch.origin.x = I16(physics, 264);
    scratch.origin.y = I16(physics, 266);
    scratch.origin.z = I16(physics, 268);
    contactFrame = *(ContactFrame *)PTR(owner, 12);
    contactFrame.y = -17 - scratch.origin.y;
    EGSDisplaySetAlternateViewpoint(&contactFrame);
    {
        register uint8_t *base __asm__("$2") = contactScratchBase;
        int32_t *address = &contactMode;
        __asm__("" : "=r"(address) : "0"(address));
        contactScratch = base;
        *address = 3;
        contactModeBase = (void *)((uintptr_t)address - 8u);
    }
    {
        int32_t dx, dy, dz;
        dx = contactFrame.rotation[2];
        contactRayX = contactFrame.x;
        dy = contactFrame.rotation[5];
        contactRayY = contactFrame.y;
        contactRayZ = contactFrame.z;
        dz = contactFrame.rotation[8];
        __asm__ volatile("" : : "r"(dx));
        contactRayY = -contactRayY;
        contactDirX = dx;
        contactDirY = dy;
        contactDirZ = dz;
        contactDirY = -dy;
    }

    while (node) {
        uint8_t local_flags;
        int32_t *from, *to;
        model = PTR(node, 0);
        owner = scratch.owner_model;
        local_flags = model[11];
        box = (ContactBox *)PTR(model, 16);
        flags = local_flags;
        radius = (uint8_t *)box + 48;
        if (model == owner)
            goto next;
        __asm__("" : "=r"(box) : "0"(box));
        if (!(flags & 6))
            goto next;
        if ((U32(box, 40) & 0x01000000) && (local_flags & 0x40))
            goto next;
        if (I32(radius, 68) == -1)
            InitBxv(PTR(model, 16));
        owner = scratch.owner_model;
        POINT(scratch.origin, PTR(owner, 12));
        {
            uint8_t *frame = PTR(model, 12);
            int32_t y, z;
            from = &scratch.origin.x;
            to = &scratch.position.x;
            scratch.position.x = I32(frame, 20);
            y = I32(frame, 24);
            scratch.position.y = y;
            z = I32(frame, 28);
            scratch.position.y = -y;
            scratch.position.z = z;
        }
        if (GetFuzzyDistancePoint2Point(from, to) > I16(radius, 10) + 344)
            goto next;
        other = (uint8_t *)(uintptr_t)gGobjArray[U16(model, 20) & 1023];
        {
            uintptr_t index;
            uintptr_t table;
            uintptr_t sum;
            index = (uintptr_t)(I16(other, 2) * 76);
            table = (uintptr_t)contactObjectInfo;
            sum = index + table;
            info = (uint8_t *)sum;
        }
        kind = info[42];
        if (sf_level_index_8012E2C4 == 11 && I16(other, 2) == D_80122046)
            goto next;
        if (flags & 2) {
            mode = other[38];
            {
                register uint32_t swap __asm__("$3") = mode - 1 < 2;
                uint32_t expand = mode == 13;
                __asm__("" : "=r"(swap), "=r"(expand) : "0"(swap), "1"(expand));
                grow = expand;
                replace = swap;
                __asm__("" : "=r"(grow) : "0"(grow));
            }
            if ((uint8_t)grow) {
                box->bounds[4] += 16;
                box->bounds[6] += 16;
                box->bounds[0] -= 16;
                box->bounds[2] -= 16;
            } else if ((uint8_t)replace) {
                uint8_t *form;
                __asm__ volatile("" : : : "memory");
                form = PTR(contactClassParams, (U16(I16(other, 2) * 76 + (uintptr_t)contactObjectInfo, 36) & 63) * 36);
                scratch.replacement.halves[0] = contactReplacementBounds.halves[0];
                scratch.replacement.halves[1] = contactReplacementBounds.halves[1];
                scratch.saved = *box;
                *box = scratch.replacement;
                if (form) {
                    if (TEST(U32(other, 16), 8))
                        box->bounds[6] = I16(PTR(form, 32), 18) + 16;
                }
            }
            active = 0;
            if (TEST(D_8011F1DC, other[38]) || kind == 117)
                active = 1;
            {
                register uint32_t restore __asm__("$17") = (uint8_t)replace;
                __asm__("" : "=r"(restore) : "0"(restore));
                iFaceListAddCollisionBox(other, object, flags & 4, active, restore);
                saved_replace = restore;
            }
            if ((uint8_t)grow) {
                box->bounds[4] -= 16;
                box->bounds[6] -= 16;
                box->bounds[0] += 16;
                box->bounds[2] += 16;
            } else if (saved_replace) {
                *box = scratch.saved;
            }
            if ((uint8_t)grow) {
                if (model == specialModel) {
                    register int set __asm__("$9") = 1;
                    specialContact = set;
                } else {
                    register uint8_t set __asm__("$9") = 1;
                    model[22] = set;
                }
            }
        }
        if ((flags & 4) && (!(flags & 2) || kind == 43)) {
            if (kind - 26 < 2 || kind - 28 < 2) {
                int32_t radius = ParticleFireGetRadius(I16(other, 2));
                hit = CollisionHumanSphere2Cylinder(object, 24, radius, other);
            } else {
                hit = CollisionHumanSphere2Box(object, 24, 0, other);
            }
            if ((uint8_t)hit)
                SysPostMessage(24, 1, I16(object, 2), I16(other, 2), 0, 0, 0, 0);
        }
        if (other[38] == 12 && CollisionHumanSphere2Box(object, 48, 64, other))
            U32(PTR(object, 12), 340) |= 0x20000000U;
    next:
        node = PTR(node, 8);
    }
#undef TEST
#undef POINT
#undef PTR
#undef U32
#undef I32
#undef U16
#undef I16
}

/* SF3 unit: human_sphere | CollisionGetHumanSphereCenter */
#include "sf3/recovered.h"

void CollisionGetHumanSphereCenter(const uint8_t *gobj, int32_t y_offset,
                                   int32_t *center)
{
    const uint8_t *collision = (const uint8_t *)(uintptr_t)
                               *(const SfAddress *)(gobj + 0x0c);
    int32_t adjusted;
    center[0] = *(const int16_t *)(collision + 0x108);
    center[1] = *(const int16_t *)(collision + 0x10a);
    adjusted = *(volatile int32_t *)&center[1] + y_offset;
    center[2] = *(const int16_t *)(collision + 0x10c);
    center[1] = adjusted;
}

/* SF3 unit: collision_get_box | CollisionGetBox CollisionHumanSphere2Cylinder */
#include "sf3/recovered.h"

/* CollisionGetBox / CollisionHumanSphere2Cylinder: SYPHON.MAP names (SF2 counterparts at the same position, both 324 bytes; Sphere2Cylinder calls CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox as in SF2). CollisionGetBox copies the model box, flips Y and swaps min/max Y through the engine's inlined generic swap; the cylinder radius falls back to the largest box extent via a max helper. */

typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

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



void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box)
{
    *box = **(SfCollisionBox **)(*(uint8_t **)(gobj + 8) + 0x10);
    box->min[1] = -box->min[1];
    box->max[1] = -box->max[1];
    iCollisionSwap(&box->min[1], &box->max[1], 4);
}

static inline int32_t iCollisionMax(int32_t a, int32_t b)
{
    if (a < b)
        a = b;
    return a;
}

int32_t CollisionHumanSphere2Cylinder(uint8_t *human, int32_t radius, int32_t cylinder_radius, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    int32_t r;
    int32_t hit = 0;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    if (center.y >= box.min[1] - radius && center.y <= box.max[1] + radius) {
        r = cylinder_radius;
        if (r < 0)
            r = iCollisionMax(iCollisionMax(iCollisionMax(-box.min[0], box.max[0]), -box.min[2]), box.max[2]);
        if (center.x * center.x + center.z * center.z <= (r + radius) * (r + radius))
            hit = 1;
    }    return hit;
}
/* SF3 unit: collision_human_sphere_box | CollisionHumanSphere2Box */
#include "sf3/recovered.h"

/* CollisionHumanSphere2Box: SYPHON.MAP name by position (after CollisionHumanSphere2Cylinder) with the same SF2 callees. The in-box flag is written through a pointer by an inlined helper, which keeps it in a stack byte as in retail. */

/* CollisionHumanSphere2Box: SYPHON.MAP name by position (after CollisionHumanSphere2Cylinder) with the same SF2
 * callees (CollisionGetHumanSphereCenter, EGSFrameTransformPoint, CollisionGetBox): tests the human sphere center,
 * in the gobj's frame, against the gobj's box grown by radius + extra. */
typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

extern void CollisionGetBox(uint8_t *gobj, SfCollisionBox *box);

static inline void iCollisionIsPointInBox(int32_t *point, SfCollisionBox *box, int32_t grow, uint8_t *inside)
{
    if (point[0] >= box->min[0] - grow && box->max[0] + grow >= point[0]
        && point[1] >= box->min[1] - grow && box->max[1] + grow >= point[1]
        && point[2] >= box->min[2] - grow && box->max[2] + grow >= point[2]) {
        *inside = 1;
    } else {
        *inside = 0;
    }
}

uint8_t CollisionHumanSphere2Box(uint8_t *human, int32_t radius, int32_t extra, uint8_t *gobj)
{
    typedef struct SfSphereCenter { int32_t x, y, z, pad; } SfSphereCenter;
    SfSphereCenter center;
    SfCollisionBox box;
    uint8_t inside;

    CollisionGetHumanSphereCenter(human, radius, &center.x);
    EGSFrameTransformPoint((uint32_t *)&center, 0, *(const SfFrame **)(*(uint8_t **)(gobj + 8) + 12), (uint32_t *)&center);
    CollisionGetBox(gobj, &box);
    iCollisionIsPointInBox(&center.x, &box, radius + extra, &inside);
    return inside;
}
/* SF3 unit: matrix_180_around_y_cobj_copy | MATRIX_180_AROUND_Y_cobj_copy */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CB58); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP MATRIX_180_AROUND_Y (header copy compiled into the collision code); suffix authored. */
void MATRIX_180_AROUND_Y_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[1][0];
    m[4] = v[1][1];
    m[7] = v[1][2];
    m[2] = v[2][0];
    m[5] = v[2][1];
    m[8] = v[2][2];
}

/* SF3 unit: ruarm_matrix_transform_after_get_cobj_copy | RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CC50); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: ruarm_matrix_transform_before_set_cobj_copy | RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CD44); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP RUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

/* SF3 unit: luarm_matrix_transform_after_get_cobj_copy | LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CE3C); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_AFTER_GET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

/* SF3 unit: luarm_matrix_transform_before_set_cobj_copy | LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_matrix_copies.c, SF2 retail 0x8009CF34); names from the SF2 SYPHON.MAP. */

/* Static duplicate of SYPHON.MAP LUARM_MATRIX_TRANSFORM_BEFORE_SET (header copy compiled into the collision code); suffix authored. */
void LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

