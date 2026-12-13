/* SF3 MAIN 0x80051C4C (772 bytes). JoystickGobjAlterHipMotion: SF2 prototype SYPHON.MAP name by position (just
 * after JoystickGobjShouldCollideWithEdges). For a player gobj (gPlayerInfo / player-2 record) it scales the stick
 * value at +8: with joystick mode (+0xF4 block +0x1EC) 2 or more it negates it unless fast-walking back, or doubles and
 * negates it when type bit 2 is set; otherwise it takes 3/4 for type bit 0x24 or 3/2 for movement byte 1 with bit 2.
 * Then, for movement byte 1 with bit 3 and no bit 0x24, it limits the hip speed (+0x20C) by
 * (0x155555 - |vy|) / 341 of the +0xC record's +0xA0 vector (clamped at zero against the clear bit-test result)
 * and multiplies the stick by it with EGSMathFIXMul. Fresh C from the SF3 disassembly. Keys: abs() folds to the
 * single abssi2 pattern, the result is a copy of the limit, and one documented local register hint (no
 * instructions) keeps the limit read in $9 to fix the leftover allocation order. */
#include <stdint.h>

typedef struct {
    int32_t vx;
    int32_t vy;
    int32_t vz;
    int32_t pad;
} SfHipVec;

extern uint8_t *gPlayerInfo;
extern uint8_t *sf_gPlayer2Info;
extern uint8_t JoystickGobjIsInFastWalkBack(uint8_t *gobj);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);

#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })

void JoystickGobjAlterHipMotion(uint8_t *gobj, uint8_t *stick)
{
    uint8_t *joy;
    uint8_t *type;
    int32_t bit;
    int32_t lim;
    register int32_t max __asm__("$9");
    int32_t a;
    SfHipVec v;

    if (gobj != gPlayerInfo && gobj != sf_gPlayer2Info)
        return;
    joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf4);
    if (*(uint32_t *)(joy + 0x1ec) >= 2) {
        if (!JoystickGobjIsInFastWalkBack(gobj))
            *(int32_t *)(stick + 8) = -*(int32_t *)(stick + 8);
        else if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 0x10), 2))
            *(int32_t *)(stick + 8) = -(*(int32_t *)(stick + 8) * 2);
    } else {
        uint8_t *cur = *(uint8_t **)(gobj + 0x10);

        if (BIT_ARRAY_TEST(cur, 0x24))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 4;
        else if (cur[0xc] == 1 && BIT_ARRAY_TEST(cur, 2))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 2;
    }
    type = *(uint8_t **)(gobj + 0x10);
    bit = BIT_ARRAY_TEST(type, 0x24);
    if (!bit && type[0xc] == 1 && BIT_ARRAY_TEST(type, 3)) {
        max = *(int32_t *)(joy + 0x20c);
        v = *(SfHipVec *)(*(uint8_t **)(gobj + 0xc) + 0xa0);
        lim = (0x155555 - __builtin_abs(v.vy)) / 341;
        lim &= -(lim > bit);
        a = max;
        if (lim < a)
            a = lim;
        *(int32_t *)(stick + 8) = EGSMathFIXMul(*(int32_t *)(stick + 8), a);
    }
}
