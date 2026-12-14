#include "sf3/recovered.h"

/* Adapted from Claude's SF2 NPCIQ port (MIT, see LICENSE).
 * FORCED: register bindings and empty constraints preserve mask lifetimes,
 * the tagged byte displacement and the order of the two snapshot reads.
 * SF3 also requests NPCSurrender's action 86 on level 6. */
void NPCIQ(uint8_t *actor)
{
    extern int32_t sf_func_8007DC4C(uint8_t *);
    extern void NPCSetAwarenessLevel(uint8_t *, int32_t, int32_t);
    extern void NPCRecordPlayerSighting(uint8_t *);
    extern uint32_t ObjectNightVisionGetState(void);
    extern int32_t npcGetThreatFromPC(int16_t *);
    extern int32_t npcRequestKneelRelease(int16_t *);
    extern void NPCSetLOSFirstSeen(uint8_t *, int32_t);
    extern void doShootingLogic(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern uint8_t npcPCInvisibleFlag, npcGrenadeLandedCheck;
    extern int16_t bossSafeThreshold;
    extern uint8_t *gPlayerInfo;
    uint8_t *npc = actor;
    uint8_t *state, *weapon;
    int32_t alert;
    struct {
        uint32_t first, second;
    } snapshot;
    uint32_t mode;
    int32_t courage;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
/* Later decisions use the entry flags, not the live words changed by helpers. */
#define SNAP_MASK(field, mask, reg) ({ \
    register uint32_t maskValue __asm__(reg) = (mask); \
    uint32_t bits; \
    KEEP(maskValue); \
    bits = snapshot.field; \
    bits & maskValue; \
})
/* An unaligned flag pointer encodes its byte displacement in the low bits. */
#define TEST_FLAG(test, n) do { \
    uintptr_t word = (uintptr_t)PTR(npc, 16); \
    register int32_t remainder __asm__("$2") = word & 3; \
    int32_t bit; \
    uint32_t one; \
    bit = n; \
    if (remainder) { \
        remainder *= 8; \
        KEEP(remainder); \
        bit = remainder + n; \
        word &= ~3U; \
    } \
    remainder = bit >> 5; \
    bit &= 31; \
    one = 1; \
    remainder = (uint32_t)remainder << 2; \
    remainder = *(uint32_t *)(remainder + word); \
    one <<= bit; \
    test = remainder & one; \
} while (0)

    state = PTR(npc, 28);
    weapon = PTR(state, 8);
    KEEP(weapon);
    {
        uint32_t first = U32(state, 0);
        uint32_t second = U32(state, 4);
        snapshot.first = first;
        snapshot.second = second;
    }
    if (U32(weapon, 48) == 46 && !weapon[54]) {
        uint32_t flag;
        TEST_FLAG(flag, 10);
        if (!flag)
            U32(weapon, 48) = 0;
    }
    if (!(snapshot.first & 0x100))
        sf_func_8007DC4C(npc);
    {
        register uint32_t initial __asm__("$2") = snapshot.first;
        uint32_t invisible;
        alert = initial >> 6;
        invisible = npcPCInvisibleFlag;
        alert &= 1;
        if (invisible)
            U32(state, 4) &= ~0x00200000U;
    }
    {
        register uint32_t requestMask __asm__("$3") = 0x08000000;
        KEEP(requestMask);
        mode = U32(state, 4);
        requestMask |= 0x400;
        if ((mode & requestMask) == requestMask) {
            if (!U32(PTR(npc, 12), 388))
                CASRequestAction(S16(npc, 2), 114);
            else
                U32(state, 4) = mode & ~0x08000000U;
        }
    }
    if (U32(state, 4) & 0x00200000) {
        uint32_t awareness = U32(state, 12);
        uint32_t alertMode;
        alertMode = awareness & 0x30;
        if (!alertMode) {
            __asm__ volatile ("" : : : "$3");
            NPCSetAwarenessLevel(npc, 2, 0);
            if ((U32(state, 12) & 0x30) && state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (alertMode == 16) {
            NPCSetAwarenessLevel(npc, 2, 0);
        } else {
            NPCRecordPlayerSighting(npc);
        }
        if (!(snapshot.second & 0x1000) && (U32(state, 12) & 0x30)) {
            uint32_t kind = U32(weapon, 36);
            uint32_t temp;
            temp = kind & 0xf0;
            if (temp == 96 || temp == 64) {
                SysPostMessage(1, 2, 0xffff, 0xffff, U16(npc, 2) | 0xe0000, 0, 0, 0);
                U32(state, 4) |= 0x1000U;
            }
        }
        U32(state, 4) &= ~0x00200000U;
        if ((int8_t)weapon[57] < 0)
            U32(weapon, 36) &= ~0xf0U;
    }
    if (!(U32(state, 12) & 0x30) && alert) {
        NPCSetAwarenessLevel(npc, 2, 1);
        if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
            U32(state, 0) |= 0x80000U;
    }
    if ((U32(state, 12) & 0x30) == 16) {
        if (alert) {
            NPCSetAwarenessLevel(npc, 2, 1);
            if (state[18] != weapon[60] && !SNAP_MASK(first, 0x800000, "$3"))
                U32(state, 0) |= 0x80000U;
        } else if (--U16(weapon, 42) == 0 && !(snapshot.first & 0x100) &&
                   !ObjectNightVisionGetState() && !SNAP_MASK(second, 0x1000000, "$3")) {
            NPCRecordPlayerSighting(npc);
        }
    }
    mode = U32(state, 12);
    if ((mode & 0x30) == 32) {
        uint32_t mask = 0x02000000;
        uint32_t flags;
        uint32_t forced;
        KEEP(mask);
        flags = snapshot.first;
        forced = flags & mask;
        if (forced) {
            register uint32_t kneelMask __asm__("$2") = 0x20000;
            uint32_t kneel;
            kneel = flags & kneelMask;
            if (kneel && npcGetThreatFromPC((int16_t *)npc) > bossSafeThreshold) {
                U32(state, 0) &= ~0x20000U;
                U32(weapon, 36) &= ~0x1f0000U;
                npcRequestKneelRelease((int16_t *)npc);
                weapon[56] = 0;
                U32(weapon, 36) |= 0x1f0000U;
            }
        } else if ((U32(PTR(npc, 20), 0) & 0x80000) &&
                   (mode & 15) != 3 && !SNAP_MASK(second, 0x10000, "$3")) {
            if (--U16(weapon, 42) == 0 && !(snapshot.first & 0x100))
                NPCSetAwarenessLevel(npc, 1, 4);
        } else if (alert && (PTR(npc, 8)[8] & 0x40)) {
            NPCSetLOSFirstSeen(npc, 1);
        }
        if (!(snapshot.first & 0x2000))
            doShootingLogic(npc, S16(PTR(npc, 20), 62));
        if (sf3_level_index[0] == 6 && (U32(state, 0) & 0x100000))
            CASRequestAction(S16(npc, 2), 86);
    }
    if (state[23] || SNAP_MASK(first, 0x800000, "$3"))
        return;
    U32(state, 0) &= ~0x10000U;
    if (snapshot.first & 0x04000000) {
        if (S16(state, 14) < 512) {
            U32(state, 0) |= 0x10000U;
            state[23] = 40;
        }
        U32(state, 0) &= ~0x04000000U;
    }
    if ((U32(state, 0) & 0x10340) != 64)
        return;
    {
        uint32_t finalMode = U32(state, 12);
        if (!(finalMode & 0x30) || npcGrenadeLandedCheck)
            return;
        if (!(U16(gameObjectsInfo + S16(npc, 2) * 76, 36) & 63))
            return;
        courage = state[19];
        if ((uint32_t)courage <= 50)
            return;
        {
            register uint32_t tactic __asm__("$3") = finalMode & 15;
            if (tactic == 1)
                return;
        }
        if (weapon[54])
            return;
    }
    if (S16(PTR(npc, 20), 62) < 80 && (snapshot.first & 0x800) &&
        S16(state, 14) >= (100 - courage) * 32)
        return;
    if (S16(PTR(gPlayerInfo, 24), 8) <= 0)
        return;
    if (!SNAP_MASK(first, 0x10000, "$3")) {
        uint32_t flag;
        TEST_FLAG(flag, 3);
        if (flag && !U32(weapon, 48)) {
            CASRequestAction(S16(npc, 2), 76);
            U32(weapon, 48) = 76;
        }
    }
    state[23] = 40;
    U32(state, 0) |= 0x10000U;
#undef TEST_FLAG
#undef SNAP_MASK
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}
