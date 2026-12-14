#include "sf3/recovered.h"

/* NPCTakeShot (SF3 retail MAIN 0x80086388, 1,376 bytes; SF2 0x8007FF3C; SYPHON.MAP name). Fresh C from the SF3 retail disassembly
   (claude match-ovl rounds 15-17, 21). Consumes a scheduled NPC shot: sniper-range and fire-rate gates, flinch/hold tests on the gobj
   bits, shot sound and first-seen, burst countdown and refire delay, round use, hit roll (sf_func_8004F2F8), shot message, gun flash,
   and on a hit DamageGOBJ with the weapon's near/far damage (1022 = -2) by range.
   FORCED (5 constructs, all in the near/far damage block, the SF2 matcher D iPlayerShoot recipe): the r register hint, the two (int16_t)
   casts on the bitfield loads, the single-use ext conversion temporary and the empty asm use of d; publisher r11 adds the goto unhurt
   into the far arm (with the '!=' far test). Best natural form 3 words off
   (r15 tsV: per-arm inline damage helper). */
void NPCTakeShot(uint8_t *npc, int32_t range)
{
    typedef struct {
        uint16_t flags;
        int8_t sound;
        uint8_t pad3[3];
        int16_t effect;
        unsigned :6, damage:10, farDamage:10, :6;
        uint32_t padc, color;
        uint8_t rest[16];
    } Item;
    typedef struct { uint32_t flags, :16, burst:5, :11; } Burst;
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *gLevData2;
    extern uint32_t gExeTick;
    extern Item gWeaponInfo[] __asm__("gWeaponInfoFlags");
    extern int32_t WeaponGetPlayerFireRate(int32_t weapon);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t position, int32_t volume);
    extern void NPCSetLOSFirstSeen(uint8_t *npc, int32_t seen);
    extern void WeaponSubRound(uint8_t *gobj, int32_t count);
    extern int32_t sf_func_8004F2F8(uint8_t *npc, int32_t a, int32_t b);
    extern void EGSAnimGunFlash2(uint8_t *anim, int32_t b, uint32_t color);
    extern void SysSoundSetShootingExciteLevel(void);
    extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);
    extern int rand(void);
    extern void CASRequestAction(int32_t, int32_t);
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define W(p, n) (*(uint32_t *)((p) + (n)))
#define H(p, n) (*(int16_t *)((p) + (n)))
#define ID(o) H(o, 2)
#define WEAPON(o) ((o) == gPlayerInfo || (o) == gPlayer2Info \
    ? (int32_t)W(PTR(o, 32), 228) : *(uint16_t *)(gameObjectsInfo + 76 * ID(o) + 36) & 63)
#define BIT_TEST(p, n) ({                              \
        uint32_t *bits_ = (uint32_t *)(p);             \
        int32_t index_ = (n);                          \
        int32_t word_;                                 \
        uint32_t mask_;                                \
        uint32_t tag_ = (uint32_t)bits_ & 3;           \
        if (tag_) {                                    \
            index_ += tag_ << 3;                       \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        }                                              \
        word_ = index_ >> 5;                           \
        mask_ = 1 << (index_ & 31);                    \
        bits_[word_] & mask_; })
    uint8_t *aim = PTR(npc, 20);
    uint8_t *state = PTR(npc, 28);
    uint8_t *weapon = PTR(state, 8);
    int32_t kind = WEAPON(npc);
    int32_t distance;
    int32_t hit;
    uint8_t *flags;

    if (kind == 24 && !(W(aim, 0) & 0x20000)) {
        EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)PTR(npc, 12), (int32_t *)(aim + 92), &distance);
        if (distance <= 640)
            return;
    }
    if (weapon[56] || !GameSysIsTime(W(PTR(PTR(npc, 28), 8), 28), WeaponGetPlayerFireRate(kind)))
        return;
    flags = PTR(npc, 16);
    if (BIT_TEST(flags, 29) && !(W(state, 4) & 0x20000000))
        return;
    if (!BIT_TEST(flags, 8) && H(PTR(npc, 24), 8) > 0 && flags) {
        CASRequestAction(ID(npc), 43);
        weapon[56] = 10;
        return;
    }
    W(PTR(PTR(npc, 28), 8), 28) = gExeTick;
    NPCSoundGobj(2, ID(npc), 0, 32000);
    if (!(W(aim, 0) & 0x80000) && H(PTR(npc, 24), 8) > 0)
        NPCSetLOSFirstSeen(npc, 1);
    ((Burst *)(weapon + 32))->burst--;
    if (((Burst *)(weapon + 32))->burst <= 0) {
        weapon[56] = WeaponGetPlayerFireRate(WEAPON(npc)) + (((rand() & 31) + 20) >> gLevData2[20]);
        W(state, 0) &= ~0x1000000;
    }
    WeaponSubRound(npc, 0);
    hit = sf_func_8004F2F8(npc, 0, 0);
    SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)ID(npc) | 0xf0000, 0, 0, 0);
    CASRequestAction(ID(npc), 22);
    EGSAnimGunFlash2(PTR(npc, 8), 2, gWeaponInfo[kind].color);
    SysSoundSetShootingExciteLevel();
    if (hit) {
        uint8_t *target = (uint8_t *)gGobjArray[H(PTR(npc, 20), 0)];
        int32_t damage;
        int32_t ext;
        int32_t d;
        register int32_t r asm("$2"); /* FORCED: register hint - r/damage in v0 */
        int32_t type;
        if (range > 1920)
            range = 1920;
        type = WEAPON(npc);
        if (range <= 960) {
            d = (int16_t)gWeaponInfo[type].damage; /* FORCED: no-op cast - keeps the bitfield extract out of d */
            if (d == 1022)
                goto unhurt; /* FORCED: goto into the far arm's else to share r = -2 (r = -2 in both arms / '== 1022' far test not exact) */
            damage = d;
        } else {
            d = (int16_t)gWeaponInfo[type].farDamage; /* FORCED: no-op cast */
            if (d != 1022) {
                r = d;
            } else {
            unhurt:
                r = -2;
            }
            damage = r;
        }
        ext = (int16_t)damage; /* FORCED: single-use temporary - places the asm below the sll/sra */
        __asm__ volatile ("" : : "r"(d)); /* FORCED: empty asm use - near d must not die in 'damage = d' */
        DamageGOBJ(ID(npc), ID(npc), ID(target), ext,
                   gWeaponInfo[*(uint16_t *)(gameObjectsInfo + 76 * ID(npc) + 36) & 63].effect);
    }
#undef BIT_TEST
#undef WEAPON
#undef ID
#undef H
#undef W
#undef PTR
}