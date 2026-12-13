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
