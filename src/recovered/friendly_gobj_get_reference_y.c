#include "sf3/recovered.h"

/* SF3 MAIN 0x800AC2C4 (900 bytes). FriendlyGobjGetReferenceY: SF2 prototype SYPHON.MAP name (0x800A444C, opcode-shape
 * ratio 0.989, unique best). Own SF3 reconstruction from the retail code. Returns a reference height for a friendly
 * gobj: for type-8 objects in states 1-2 with an active animation (+0x28 flag 0x400000) whose target record (+0x160 of
 * the sub-object, kind 1) has a bone index 8 or 2, the negated bone y minus 209; otherwise the larger of two
 * (identical, as in retail) reads of bone 8's negated y minus 209. For other types it takes the sub-object point
 * (+0x108..+0x10C, y minus 6) and the floor (+0x106): unless no bit-array flag 12/15/23 is set, the type is not 4/10,
 * the sub-object flag 0x80 is clear, the floor is valid and within 64 units and there is no kind-1 target record, it
 * returns the point y (flag set) or the sub-object position y minus 105; else it returns the floor. BIT_TEST is the
 * bit-array macro used by the published GameCameraUpdateLeadAndWatchOffsets. */
typedef struct { int32_t x, y, z, pad; } SfRefVec;
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t flag)
{
    #define BIT_TEST(ptr, idx) ({ \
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
            (bits_[word_] & mask_) != 0; \
        })
    SfRefVec a;
    SfRefVec b;
    SfRefVec c;
    uint8_t *info;
    uint8_t *st;
    uint8_t *anim;
    uint8_t **bones;
    uint8_t *bone;
    uint8_t *q;
    int32_t idx;
    int32_t type;
    int32_t floor;
    uint8_t *t;
    uint8_t *bone2;
    uint8_t *bone3;

    info = (gobj != 0 && *(uint8_t **)(gobj + 0xC) != 0 && *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) != 0) ? *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) : 0;
    type = (*(uint8_t **)(gobj + 0x10))[0xC];
    if (type == 8) {
        if ((uint8_t)(gobj[0x26] - 1) < 2) {
            anim = *(uint8_t **)(gobj + 8);
            if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x400000) && *(uint8_t **)(gobj + 0xC) != 0 &&
                !(anim[8] & 0x10) && (bones = *(uint8_t ***)(anim + 0x18)) != 0 && info != 0 && info[0] == 1 &&
                (q = *(uint8_t **)(info + 0x118)) != 0) {
                idx = (int8_t)q[0x31];
                if (idx == type || idx == 2) {
                    bone = bones[idx];
                    a.x = *(int32_t *)(bone + 0x14);
                    a.y = *(int32_t *)(bone + 0x18);
                    a.z = *(int32_t *)(bone + 0x1C);
                    a.y = -a.y;
                    return a.y - 209;
                }
            }
        }
        bone2 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        b.x = *(int32_t *)(bone2 + 0x14);
        b.y = *(int32_t *)(bone2 + 0x18);
        b.z = *(int32_t *)(bone2 + 0x1C);
        b.y = -b.y;
        bone3 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        c.x = *(int32_t *)(bone3 + 0x14);
        c.y = *(int32_t *)(bone3 + 0x18);
        c.z = *(int32_t *)(bone3 + 0x1C);
        c.y = -c.y;
        return (b.y >= c.y ? b.y : c.y) - 209;
    }
    t = *(uint8_t **)(gobj + 0xC);
    floor = *(int16_t *)(t + 0x106);
    a.x = *(int16_t *)(t + 0x108);
    a.y = *(int16_t *)(t + 0x10A);
    a.z = *(int16_t *)(t + 0x10C);
    a.y -= 6;
    st = *(uint8_t **)(gobj + 0x10);
    if (BIT_TEST(st, 12) || BIT_TEST(st, 15) || st[0xC] == 4 || st[0xC] == 10 || BIT_TEST(st, 23) ||
        (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x80) || floor < -0x7FFE || a.y - floor > 0x40 ||
        (info != 0 && info[0] == 1)) {
        if (flag)
            return a.y;
        b = **(SfRefVec **)(gobj + 0xC);
        return b.y - 105;
    }
    return floor;
    #undef BIT_TEST
}
