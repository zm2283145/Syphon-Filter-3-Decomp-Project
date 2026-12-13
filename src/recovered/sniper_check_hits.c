#include <stdint.h>

/* SniperCheckHits 0x8004A278 (2,168 B; SF2 name of the twin SF2 0x800490B8, credited in SF2 claude-main
 * sf2_sniper_check_hits.c). Walks the sorted LOS hits: blockers stop marking, the first gobj hit is the target
 * (HMDLOSLoop hit flags, sniper/IR markers via InterfaceAddMarker, night-vision special-string label, multiplayer
 * second marker, results ids/details), boss kind-70 sweep in levels 19..28, penetration chain for weapons 12/20/21,
 * and the alternate-target retry (type 666 + iLOSVerifyHits). Fresh C following the SF2 logic (SF2's own source is
 * register-asm throughout; none of it is used).
 * FORCED: 2 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *  1. register hint $2 on the main-loop hit->type reload (natural: global-alloc gives it a1 because the higher-priority
 *     id temporary's v0 preference is excluded);
 *  2. register hint $2 on the penetration-loop id temporary (the ShId expansion is written out there; natural ShId
 *     inline result takes a0 and the branch delay slot fills differently).
 * Natural attempts: ~45 compiles over rounds 16-17 (helpers, typing, declaration orders, switch/else forms, macro
 * and written-out id forms). Best natural: 8 words (local/r16/sh12.c), exact size. */

typedef struct SfShVec { int32_t x, y, z, pad; } SfShVec;
typedef struct SfShHit { int32_t pad_00[2]; int32_t type; int32_t pad_0c; SfShVec normal; SfShVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfShHit;
typedef struct SfShResults {
    uint32_t pad_00[3];
    uint32_t hit_flags;
    int16_t ids[4];
    int16_t target_id;
    int16_t alternate_id;
    SfShVec details[4];
} SfShResults;
typedef struct SfShData { uint8_t pad_000[536]; SfShResults results; } SfShData;
typedef struct SfShPlayer { uint8_t *gobj; uint8_t pad[1424]; } SfShPlayer;

extern int32_t losSortedCount;
extern SfShHit *losHitsSorted[];
extern SfShHit *losBlocker;
extern uint8_t **gGobjArray;
extern uint8_t *gameObjectsInfo;
extern SfShPlayer gPlayerInfo[2];
extern uint8_t gMultiPlayerFlag;
extern uint8_t gDifficultyHard;
extern uint8_t gNPCNightVisionStringsOn;
extern uint16_t gSysInfo;
extern uint32_t mpOptionIndex_8012D738;
extern uint8_t gWeaponPickupAmmo[];
extern const char *sniperTargetLabel;
extern const char *NPCGetSpecialString(int32_t id, int32_t mode);
extern uint32_t HMDLOSLoop(uint8_t *mesh);
extern int32_t TextIsStringShowing(int32_t id);
extern void TextChangeStringDuration(int32_t id, int32_t ticks);
extern int32_t InterfaceAddMarker(int32_t window, uint8_t *target, const char *label, int32_t ticks);
extern void iLOSVerifyHits(void);

#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define PTR(p, n) (*(uint8_t **)((p) + (n)))

static inline int32_t ShId(SfShHit *h)
{
    int32_t id;

    if (h != 0 && (uint32_t)(h->type - 1) < 2)
        id = *(uint16_t *)(h->owner + 20) & 0x3FF;
    else
        id = -1;
    return id;
}

static inline uint8_t ShStops(uint8_t *target)
{
    int32_t stop = 0;

    if (target == gPlayerInfo[0].gobj || target == gPlayerInfo[1].gobj) {
        stop = 1;
    } else {
        if (gameObjectsInfo[HALF(target, 2) * 76 + 42] != 65 && (*(uint16_t *)&gameObjectsInfo[HALF(target, 2) * 76 + 36] & 0x4000))
            stop = 1;
    }
    return stop;
}

void SniperCheckHits(uint8_t *gobj, int32_t weapon)
{
    int32_t count;
    SfShResults *results;
    uint8_t stop;
    uint8_t *target;
    uint8_t *other;
    SfShHit *hit;
    SfShHit *next;
    const char *label;
    uint32_t flags;
    uint8_t canMark;
    int32_t marker;
    int32_t id;
    int32_t i;
    int32_t j;
    int32_t sub;

    uint8_t *data;

    stop = 0;
    data = PTR(gobj, 32);
    count = losSortedCount;
    ((SfShData *)data)->results.hit_flags = 0;
    ((SfShData *)data)->results.target_id = -1;
    ((SfShData *)data)->results.alternate_id = -1;
    ((SfShData *)data)->results.ids[0] = -1;
    results = &((SfShData *)data)->results;
    for (i = 0; i < count; i++) {
        hit = losHitsSorted[i];
        label = 0;
        id = ShId(hit);
        {
            register int32_t type __asm__("$2") = hit->type; /* FORCED: register hint */

            if (type == -1) {
                stop = 1;
                continue;
            }
            if (type == 2)
                continue;
        }
        losBlocker = hit;
        if (id == -1)
            return;
        target = gGobjArray[id];
        if (target[38] == 2) {
            label = NPCGetSpecialString(id, 0);
        } else if (id != HALF(gPlayerInfo[0].gobj, 2) && (!gMultiPlayerFlag || id != HALF(gPlayerInfo[1].gobj, 2))) {
            int32_t kind = gameObjectsInfo[id * 76 + 42];

            if ((unsigned)(gSysInfo - 19) < 10 && kind == 70) {
                int32_t k, n;

                n = 0;
                for (k = i; k < count; k++) {
                    SfShHit *h = losHitsSorted[k];
                    int32_t hid = ShId(h);

                    if (h->type != 2 && hid >= 0 && n < 4) {
                        results->ids[n] = hid;
                        results->details[n] = h->pos;
                        n++;
                    }
                }
            }
            return;
        }
        WORD(PTR(target, 20), 232) &= ~0xC000;
        canMark = 0;
        flags = HMDLOSLoop(PTR(target, 8));
        if (gWeaponPickupAmmo[weapon * 36])
            canMark = WORD(PTR(gobj, 32), 540) != 5;
        if (flags && (canMark || weapon == 38)) {
        results->hit_flags = flags;
        results->target_id = id;
        if (flags & 1) {
            int32_t health = HALF(PTR(target, 24), 8);

            if (health > 0 && health != 0x7FFF && (!gMultiPlayerFlag || (mpOptionIndex_8012D738 & 1))) {
                uint8_t kind = gameObjectsInfo[id * 76 + 42];

                if (canMark && !gDifficultyHard && !stop) {
                    uint8_t *data = PTR(gobj, 32);

                    if ((WORD(data, 540) == 1 || weapon == 11) && (unsigned)(kind - 2) >= 2 && !label) {
                        marker = WORD(data, 1416);
                        if (marker == -1 || !TextIsStringShowing(marker))
                            WORD(PTR(gobj, 32), 1416) = InterfaceAddMarker(WORD(PTR(gobj, 32), 240), target, sniperTargetLabel, 8);
                        else
                            TextChangeStringDuration(marker, 8);
                        if (gMultiPlayerFlag) {
                            other = gPlayerInfo[gobj == gPlayerInfo[0].gobj].gobj;
                            marker = WORD(PTR(gobj, 32), 1420);
                            if (marker == -1 || !TextIsStringShowing(marker))
                                WORD(PTR(gobj, 32), 1420) = InterfaceAddMarker(WORD(PTR(other, 32), 240), target, sniperTargetLabel, 8);
                            else
                                TextChangeStringDuration(marker, 8);
                        }
                    }
                }
                WORD(PTR(target, 20), 232) |= 0x8000;
            }
        }
        if (stop)
            return;
        if (HALF(PTR(target, 24), 8) > 0 && canMark && label && !gNPCNightVisionStringsOn) {
            int32_t mark;
            uint8_t *data = PTR(gobj, 32);

            mark = WORD(data, 1424);
            if (mark == -1)
                WORD(PTR(gobj, 32), 1424) = InterfaceAddMarker(WORD(data, 240), target, label, 8);
            else
                TextChangeStringDuration(mark, 8);
        }
        WORD(PTR(target, 20), 232) |= 0x4000;
        if ((unsigned)(weapon - 20) >= 2 && weapon != 12)
            return;
        sub = 0;
        if (!(flags & 1) && (!(flags & 0x6000) || ShStops(target)))
            return;
        j = i + 1;
        if (j >= count)
            return;
        for (; j < count; j++) {
            next = losHitsSorted[j];
            if (next->type == 2)
                continue;
            {
                register int32_t nid __asm__("$2"); /* FORCED: register hint */

                if (next != 0 && (uint32_t)(next->type - 1) < 2)
                    nid = *(uint16_t *)(next->owner + 20) & 0x3FF;
                else
                    nid = -1;
                id = nid;
            }
            if (id < 0)
                return;
            target = gGobjArray[id];
            if (target[38] != 2)
                return;
            flags = HMDLOSLoop(PTR(target, 8));
            if (!(flags & 1) && (!(flags & 0x6000) || ShStops(target)))
                return;
            results->ids[sub] = id;
            results->details[sub] = next->pos;
            sub++;
            if (sub >= 4)
                return;
            results->ids[sub] = -1;
        }
        return;
        }
        hit->type = 666;
        losBlocker = 0;
        iLOSVerifyHits();
        results->alternate_id = id;
        WORD(PTR(target, 20), 232) &= ~0xC000;
    }
}