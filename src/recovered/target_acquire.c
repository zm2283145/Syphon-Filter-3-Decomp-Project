/* SF3 MAIN 0x8004ED90 (1384 bytes). TargetAcquire: ported from the SF2 round 29 exact C (Syphon-Filter-2-Decomp-Project
 * 0bc67b4f, SF2 0x8004D878); same instruction shape in SF3 with the SF3 field relocations (object data +0xE0 -> +0xF8,
 * +0xCC -> +0xE4, lock byte +0x548 -> +0x580) and the SF3 weapon ids (19/22 -> 29/31). */
#include "sf2/recovered.h"

/* TargetAcquire: Acquires or cycles the player target according to the request mode, keeping the current target while it stays valid and calling FindTarget otherwise. */
void TargetAcquire(uint8_t *obj, int32_t mode)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[][36];
    extern int16_t FindTarget(uint8_t *obj);
    extern int16_t TargetAcquireNext(uint8_t *obj);
    extern uint8_t ValidateTarget(uint8_t *obj, int32_t idx, uint8_t flag);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void iTargetCameraUpdate(uint8_t *obj);
    extern void NPCChangingTarget(int32_t id, int32_t target, int32_t old);
    extern void func_8004CF0C(int32_t id);
#define SF_TA_BIT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
#define SF_TA_NOAIM(g) ({ \
        int32_t weapon_; \
        int32_t skip_; \
        if ((g) == gPlayerInfo || (g) == sf_gPlayer2Info) \
            weapon_ = *(int32_t *)(*(uint8_t **)((g) + 32) + 228); \
        else \
            weapon_ = *(uint16_t *)(gameObjectsInfo + *(int16_t *)((g) + 2) * 76 + 36) & 0x3F; \
        skip_ = 0; \
        if (weapon_ == 0 || (uint32_t)(weapon_ - 29) < 2 || gWeaponInfo[weapon_][12] == 0 || (uint32_t)(weapon_ - 31) < 2) \
            skip_ = 1; \
        skip_; \
    })
    int16_t *tgt = *(int16_t **)(obj + 20);
    int32_t old = *tgt;
    uint8_t locked;

    if (obj[38] == 2) {
        *tgt = FindTarget(obj);
    } else {
        locked = (*(uint8_t **)(obj + 32))[0x580];
        if (mode == 0 || (old < 0 && mode != 2)) {
            if (locked && old >= 0) {
                if (!ValidateTarget(obj, old, 0))
                    *tgt = -1;
            } else {
                *tgt = FindTarget(obj);
            }
        } else if (mode == 1) {
            *tgt = TargetAcquireNext(obj);
            *(uint32_t *)tgt |= 0x80000;
        } else if (mode == 2) {
            *tgt = -1;
            (*(uint8_t **)(obj + 32))[0x580] = 0;
        }
        if (gMultiPlayerFlag
            && ((SF_TA_BIT(*(void **)(obj + 16), 25)
                 && !((*(uint8_t **)(obj + 32))[0x580] && **(int16_t **)(obj + 20) >= 0 && (**(uint32_t **)(obj + 20) & 0x800000))
                 && (*(int32_t *)(*(uint8_t **)(obj + 32) + 16) & 7) == 4)
                || SF_TA_NOAIM(obj))) {
            CASRequestAction(*(int16_t *)(obj + 2), 44);
        } else if (SF_TA_NOAIM(obj)) {
            CASRequestAction(*(int16_t *)(obj + 2), 45);
        } else if (!SF_TA_BIT(*(void **)(obj + 16), 25)) {
            if (**(int16_t **)(obj + 20) >= 0 && ValidateTarget(obj, *tgt, 0)) {
                if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 248) + 308) == 17) {
                    CASRequestAction(*(int16_t *)(obj + 2), 44);
                    *tgt = -1;
                    (*(uint8_t **)(obj + 32))[0x580] = 0;
                } else if (!gMultiPlayerFlag || (**(uint32_t **)(obj + 20) & 0x20000)) {
                    CASRequestAction(*(int16_t *)(obj + 2), 43);
                } else {
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
                }
            } else {
                *tgt = -1;
                if (mode != 2)
                    CASRequestAction(*(int16_t *)(obj + 2), 45);
            }
        }
        if (obj == gPlayerInfo || obj == sf_gPlayer2Info)
            iTargetCameraUpdate(obj);
    }
    if (*tgt != old) {
        ResetProbTimers(tgt);
        if (obj != gPlayerInfo && obj != sf_gPlayer2Info) {
            NPCChangingTarget(*(int16_t *)(obj + 2), *tgt, old);
        } else if (*tgt >= 0) {
            int16_t *other = *(int16_t **)(((uint8_t **)gGobjArray)[*tgt] + 20);
            if (*(int16_t *)(obj + 2) == *other) {
                *(uint32_t *)tgt = (*(uint32_t *)tgt & ~0x20000) | (*(uint32_t *)other & 0x20000);
                func_8004CF0C(*(int16_t *)(obj + 2));
            }
        }
    }
}
