#include "sf3/recovered.h"

/* iJoystickHandleLongJump: SYPHON.MAP name (SF2 claude/sf2-match-main d406acf twin, opcode shape identical; SF3
 * shifts: joystick record pointer +0xF4 (SF2 +0xDC), weapon field +0xE4 (SF2 +0xCC), taser weapon id 23 (SF2 18);
 * claude match-main round 9). long-jump request for a player at a grab edge: clears jump flag 8 (+0x18 of the jump
 * record at +0x20 -> +0xF4); when type bit 35 is set, control flag 0x40000 (+0x154) is set, the jump vector (+0x2C4)
 * is nonzero and the forward edge test passes, it takes the stick vector (when strafing and nonzero) or the frame
 * facing (y negated) as the direction, aligns it with the stored jump direction (+0x260, flipped when the XZ dot
 * product is negative) or tests it against the grab edge normal, and when the dot product reaches 0x800 flattens and
 * normalises it, stores it at +0x258, sets flag 8, releases the taser pause for weapon 23 (SF2 18) and requests action
 * 109. Fresh C; the direction and its dot product share one stack record (retail keeps the dot product in memory right
 * after the vector) */
void iJoystickHandleLongJump(uint8_t *gobj)
{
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
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec dir; int32_t dot; } SfLjDir;
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void sfNormal(SfLjVec *in, SfLjVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern int16_t particleTaserState;
    uint8_t *jmp = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 244);
    SfLjVec stick;
    SfLjDir jd;
    SfLjVec v;
    int32_t *edge;
    int16_t *f;
    uint8_t ok;

    *(uint32_t *)(jmp + 24) &= ~8;
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 35) && (*(uint32_t *)(*(uint8_t **)(gobj + 12) + 340) & 0x40000)
        && (*(int16_t *)(jmp + 708) != 0 || *(int16_t *)(jmp + 710) != 0 || *(int16_t *)(jmp + 712) != 0)
        && sfEdge(gobj, 3, 0)) {
        ok = 0;
        stick = *(SfLjVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 8);
        sfEdge(gobj, 3, 1);
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        if ((uint8_t)JoystickGobjIsStrafeKeyPressedAndInPureStrafe(gobj) && (stick.x != 0 || stick.y != 0 || stick.z != 0)) {
            jd.dir = stick;
        } else {
            f = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
            jd.dir.x = f[2];
            jd.dir.y = f[5];
            jd.dir.z = f[8];
            jd.dir.y = -jd.dir.y;
        }
        if (*(int16_t *)(jmp + 608) != 0 || *(int16_t *)(jmp + 610) != 0 || *(int16_t *)(jmp + 612) != 0) {
            v.x = *(int16_t *)(jmp + 608);
            v.y = *(int16_t *)(jmp + 610);
            v.z = *(int16_t *)(jmp + 612);
            
jd.dot = EGSMathFIXMul(jd.dir.x, v.x) + EGSMathFIXMul(jd.dir.z, v.z);

            jd.dir = v;
            if (jd.dot < 0) {
                jd.dot = -jd.dot;
                jd.dir.x = -jd.dir.x;
                jd.dir.y = -jd.dir.y;
                jd.dir.z = -jd.dir.z;
            }
            if (jd.dot >= 2048)
                goto edgetest;
        } else {
        edgetest:
            
jd.dot = EGSMathFIXMul(jd.dir.x, edge[8]) + EGSMathFIXMul(jd.dir.z, edge[10]);

            ok = jd.dot >= 2048;
        }
        if (ok) {
            if (jd.dir.y != 0) {
                jd.dir.y = 0;
                sfNormal(&jd.dir, &jd.dir);
            }
            *(uint32_t *)(jmp + 24) |= 8;
            *(int16_t *)(jmp + 600) = jd.dir.x;
            *(int16_t *)(jmp + 602) = jd.dir.y;
            *(int16_t *)(jmp + 604) = jd.dir.z;
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) == 23 && particleTaserState != 0)
                sf3_pause_object_mode((SfAddress)gobj, 0);
            sfAction(*(int16_t *)(gobj + 2), 109);
        }
    }
#undef BIT_ARRAY_TEST
}
