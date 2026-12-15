/* SF3 unit: sniper_highest_mode | iSniperGetHighestSetMode */
#include "sf3/recovered.h"

int32_t iSniperGetHighestSetMode(const uint8_t *state)
{
    uint32_t modes = *(const uint32_t *)(state + 8);
    int32_t mode = 9;

    while (mode && !(modes & (1u << mode)))
        --mode;
    return mode;
}

/* SF3 unit: i_sniper_update_mode | iSniperUpdateMode */
#include <stdint.h>

/* SF3 retail 0x8004970C, 1444 bytes. The SF2 MAP name is corroborated by
 * SniperSetMode and iSniperClearMode caller bindings. Reconstructed from the
 * SF3 retail instructions after comparing SF1's aiming-mode entry helper.
 * SF3 has nine modes, object-local camera and UI records, and multiplayer or
 * hard-mode camera shake. Record views and local names describe accessed fields.
 * The existing G8 profile preserves the native scope-sound GP-relative load.
 * The switch table is verified separately and carries no new data credit. */

typedef struct SfSniperVector {
    int32_t x, y, z, pad;
} SfSniperVector;

extern int32_t iSniperGetHighestSetMode(uint8_t *state);
extern void JoystickSetCamtrollerModeSniper(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeGrenade(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeAim(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeLook(uint8_t *, int32_t, int32_t);
extern void CameraSetTarget(uint8_t *, uint8_t *);
extern void CameraSetMoveValue(uint8_t *, uint8_t *, int32_t, uint8_t *);
extern void CameraShiftTarget(uint8_t *, uint8_t *);
extern void InterfaceSetMode(uint8_t *, int32_t);
extern uint8_t gMissionFailed[];
extern uint8_t gMultiPlayerFlag[];
extern uint8_t gDifficultyHard[];
extern int16_t sf3SniperScopeSound;
extern SfSniperVector D_8010CFCC;
extern SfSniperVector D_8010CFDC;
extern SfSniperVector D_8010CFEC;
extern SfSniperVector D_8010CFFC;
extern SfSniperVector D_8010D00C;
extern void *memset(void *, int32_t, uint32_t);
extern int32_t rand(void);

void iSniperUpdateMode(uint8_t *gobj, int32_t mode)
{
    uint8_t *data = *(uint8_t **)(gobj + 32);
    uint8_t *state = data + 536;
    uint8_t *player = *(uint8_t **)(data + 248);
    uint8_t *iface = *(uint8_t **)(data + 240);
    uint8_t active = 0;
    int32_t ui = 0;

    if ((uint32_t)iSniperGetHighestSetMode(state) < (uint32_t)mode) {
        int32_t value = 173;
        int32_t target = -1;

        *(int32_t *)(data + 540) = mode;
        switch (mode) {
        case 3:
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            ui = 3;
            if (!state[409])
                *(int32_t *)(state + 96) = 827;
            target = *(int32_t *)(state + 96);
            value = 216;
            active = 1;
            break;
        case 2:
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) == 38)
                ui = 6;
            else
                ui = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228) != 35 ? 4 : 0;
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            if (!state[409])
                *(int32_t *)(state + 92) = 827;
            target = *(int32_t *)(state + 92);
            value = sf3SniperScopeSound;
            active = 1;
            break;
        case 4:
        case 6:
            ui = mode == 6 ? 2 : 5;
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            target = 367;
            active = 1;
            break;
        case 7:
        case 8:
            JoystickSetCamtrollerModeGrenade(gobj, 1, 0);
            if (mode == 8) {
                SfSniperVector a = D_8010CFCC;
                SfSniperVector b = D_8010CFDC;
                SfSniperVector c = D_8010CFEC;
                SfSniperVector d = D_8010CFFC;

                *(SfSniperVector *)(player + 176) = a;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetTarget(*(uint8_t **)(player + 164) + 2268, player + 168);
                *(SfSniperVector *)(player + 176) = c;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetMoveValue(*(uint8_t **)(player + 164) + 2440,
                                   *(uint8_t **)(player + 164) + 2472,
                                   *(int32_t *)(*(uint8_t **)(player + 164) + 2272), player + 168);
                *(SfSniperVector *)(player + 176) = d;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetMoveValue(*(uint8_t **)(player + 164) + 2424,
                                   *(uint8_t **)(player + 164) + 2456,
                                   *(int32_t *)(*(uint8_t **)(player + 164) + 2272), player + 168);
            }
            break;
        case 1:
        case 5:
            JoystickSetCamtrollerModeAim(gobj, 1, 0);
            active = 1;
            break;
        case 9:
            JoystickSetCamtrollerModeLook(gobj, 1, 0);
            break;
        default:
            *(int32_t *)(data + 540) = 0;
            break;
        }
        *(int32_t *)(player + 176) = value;
        player[212] = 1;
        CameraSetMoveValue(*(uint8_t **)(player + 164) + 156,
                           *(uint8_t **)(player + 164) + 188,
                           *(int32_t *)(*(uint8_t **)(player + 164) + 4), player + 168);
        if (target > 0) {
            *(int32_t *)(player + 176) = target;
            player[212] = 1;
            CameraSetTarget(*(uint8_t **)(player + 164), player + 168);
        }
        if (ui && !gMissionFailed[0])
            InterfaceSetMode(iface, ui);
    }
    if ((gMultiPlayerFlag[0] || gDifficultyHard[0]) && active) {
        SfSniperVector limits = D_8010D00C;
        SfSniperVector copy;
        SfSniperVector point;

        memset(&point, 0, sizeof(point));
        point.x = rand() % 113 - 56;
        point.y = rand() % 113 - 56;
        point.z = 0;
        copy = point;
        *(SfSniperVector *)(player + 176) = copy;
        *(SfSniperVector *)(player + 196) = limits;
        player[212] = 1;
        CameraShiftTarget(*(uint8_t **)(player + 164) + 2268, player + 168);
    }
    if ((uint32_t)mode < 10)
        *(uint32_t *)(state + 8) |= 1u << mode;
    else
        (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
}

/* SF3 unit: i_sniper_clear_mode | iSniperClearMode */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* SF3 MAIN 0x80049CB0 (820 bytes). iSniperClearMode: twin of SF2 iSniperClearMode (SF2 0x80048B20, prototype
 * SYPHON.MAP name; opcode shape identical, 820 bytes), port of SF2 claude/sf2-match-main 6418a5a
 * (src/recovered/sf2_claude_main_r22.c) with the SF3 layout shifts: gobj sub-object fields +0x18 (sniper state +536,
 * player +248, interface +240, weapon bits +244), interface active flag +104 and mode word +100 (SF2 +100/+96). leaves
 * the player's highest active aim/sniper mode: for modes 2/3 re-arms the sniper camera target from the player's view
 * record (+0xA4: 827 when the camera is not in use, one word or the whole vector from +0x3C) when bit 11 of the weapon
 * bit array is set, then restores the camtroller mode (sniper, grenade after recording the manual aim point, aim or
 * look by mode), clears the request word and the HUD flag bit 4, resets the interface mode unless it is 11/12 (SF2
 * 10/11), clears the mode bit and the next highest set bit, and calls iSniperUpdateMode. Fresh C; 9-case switch with
 * its jump table at 0x8010D044 (SF2 0x8010A36C) */
void iSniperClearMode(uint8_t *gobj)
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
    typedef struct { int32_t x, y, z, pad; } SfSnVec;
    extern void JoystickSetCamtrollerModeSniper(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeGrenade(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeAim(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeLook(uint8_t *gobj, int32_t a, int32_t b);
    extern void PlayerRecordGrenadeTargetPointUponManualAimRelease(uint8_t *gobj);
    extern void iSniperUpdateMode(uint8_t *gobj, int32_t mode);
    extern uint32_t sfSetMode(uint8_t *iface, int32_t mode) __asm__("InterfaceSetMode");
    uint8_t *state;
    uint8_t *player;
    uint8_t *iface;
    uint8_t *view;
    int32_t mode;
    uint8_t cleared = 0;

    state = *(uint8_t **)(gobj + 32) + 536;
    player = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 248);
    mode = iSniperGetHighestSetMode(state);
    iface = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 240);
    switch (mode) {
    case 3:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 96) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 96) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 96) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 2:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 92) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 92) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 92) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 4:
    case 6:
        JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        cleared = 1;
        break;
    case 7:
        PlayerRecordGrenadeTargetPointUponManualAimRelease(gobj);
    case 8:
        JoystickSetCamtrollerModeGrenade(gobj, 0, 0);
        cleared = 1;
        break;
    case 1:
    case 5:
        JoystickSetCamtrollerModeAim(gobj, 0, 0);
        cleared = 1;
        break;
    case 9:
        JoystickSetCamtrollerModeLook(gobj, 0, 0);
        cleared = 1;
        break;
    }
    *(int32_t *)(state + 4) = 0;
    (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    if (*(int32_t *)(iface + 104) && (uint32_t)(*(int32_t *)(iface + 100) - 11) >= 2)
        sfSetMode(iface, 1);
    if (cleared)
        *(uint32_t *)(state + 8) &= ~(1 << mode);
    mode = iSniperGetHighestSetMode(state);
    *(uint32_t *)(state + 8) &= ~(1 << mode);
    iSniperUpdateMode(gobj, mode);
#undef BIT_ARRAY_TEST
}

/* SF3 unit: sniper_set_mode | SniperSetMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_sniper_set_mode.c, adapted to SF3 (player record +24, SF3 scope sound select; the two new globals have guessed names); names from the SF2 SYPHON.MAP. */

int SniperSetMode(uint8_t *player, unsigned char on)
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

    extern struct { char pad[29]; unsigned char mode; char pad2[6]; } gWeaponInfo[];
    extern void iSniperUpdateMode(uint8_t *, int);
    extern void iSniperClearMode(uint8_t *);
    /* SF3-only globals; names are guesses (no SF3 map). */
    extern short sf3SniperScopeSound;
    extern short sf3SniperScopeAltFlag[];

    if (on) {
        uint8_t *state = *(uint8_t **)(player + 16);
        int mode;
        if (state[12] == 8 && !BIT_ARRAY_TEST(state, 21)) {
            mode = 9;
        } else {
            mode = gWeaponInfo[*(int *)(*(uint8_t **)(player + 32) + 228)].mode;
        }
        if (mode)
            sf3SniperScopeSound = sf3SniperScopeAltFlag[0] == 0 ? 60 : 173;
        iSniperUpdateMode(player, mode);
    } else {
        iSniperClearMode(player);
    }
    return *(int *)(*(uint8_t **)(player + 32) + 540) == 0;
}

/* SF3 unit: sniper_get_target | SniperGetTarget */
/* SniperGetTarget: name by position from the SF2 prototype SYPHON.MAP (SF1 counterpart in main_a_retail.c);
 * SF3 takes the sniper record and returns the hit/aim position records (+236 / +76; layout guesses). */
#include <stdint.h>
#include <stddef.h>
typedef struct { uint8_t pad0[8]; int32_t type; uint8_t pad1[60]; uint8_t *object; } LOSHit;
extern int32_t gLevelGameObjCount;
extern uint8_t **gGobjArray;
extern uint8_t gMultiPlayerFlag;

#define LOS_HIT_VALID(h) ({ int _v = 0; if ((h) != NULL && (uint32_t)((h)->type - 1) < 2) _v = 1; _v; })

uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *out)
{
    uint8_t *data = *(uint8_t **)(sniper + 20);
    int32_t result = -1;

    if (out != NULL) {
        LOSHit *hit = (LOSHit *)(data + 140);
        if (LOS_HIT_VALID(hit)) {
            int id = ({ int _id = -1; if (hit != NULL && (uint32_t)(hit->type - 1) < 2) _id = *(uint16_t *)(hit->object + 20) & 0x3FF; _id; });
            if (id >= 0 && id < gLevelGameObjCount
                && (gGobjArray[id][38] == 2 || gMultiPlayerFlag)
                && *(int32_t *)(*(uint8_t **)(sniper + 32) + 548) != 0) {
                result = id;
            }
        }
    }
    if (out == NULL) {
        return data + 76;
    }
    *out = result;
    return data + 236;
}




/* SF3 unit: sniper_get_target_high_velocity | SniperGetTargetHighVelocity */
/* SniperGetTargetHighVelocity: name by position from the SF2 prototype SYPHON.MAP (same 152-byte size); layout guesses. */
#include <stdint.h>
extern uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *hit);

uint8_t *SniperGetTargetHighVelocity(uint8_t *sniper, int id)
{
    int32_t hit;
    uint8_t *target = SniperGetTarget(sniper, &hit);

    if (hit >= 0 && hit != id) {
        uint8_t *obj = *(uint8_t **)(sniper + 32);
        int i;
        for (i = 0; i < 4; i++) {
            int16_t v = ((int16_t *)(obj + 552))[i];
            if (v < 0) break;
            if (v == id) {
                target = obj + 564 + i * 16;
                break;
            }
        }
    }
    return target;
}


/* SF3 unit: sniper_check_hits | SniperCheckHits */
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
/* SF3 unit: sf_func_8004aaf0 | sf_func_8004AAF0 */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* SF3 MAIN 0x8004AAF0 (408 bytes). sf_func_8004AAF0: no attested name (static helper; the SF2 project calls its twin
 * iSniperGetLOSPoint_800497A8, an authored name - GUESS iSniperGetLOSPoint; it sits between SniperCheckHits and
 * SniperCheckLOS in both images). Port of SF2 iSniperGetLOSPoint_800497A8 (zm2283145/Syphon-Filter-2-Decomp-Project
 * branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x800497A8, 408 bytes, all opcodes
 * equal) unchanged. authored name (static sniper helper between SniperCheckHits and SniperCheckLOS; the prototype
 * SYPHON.MAP lists only globals). When the camera's two zoom parameters (+1956, +2004 of the mode block, scalar or
 * vector per +1948) are equal, projects the camera frame position onto the plane through the camera target along the
 * frame's view axis (EGSGeometry_PointProjectOnPlane); otherwise falls back to LOSGetGobjLOSTestPoint. The frame Y is
 * negated after the Z read, which keeps retail's two stores of pos.y */
void SniperGetLineOfSightPoint(uint8_t *gobj, uint8_t *camera, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct line { struct vec4 p, d; };
    int32_t zoom[2];
    struct vec4 pos;
    struct vec4 target;
    struct vec4 dir;
    struct line ln;
    uint8_t *mode;
    uint8_t *frame;

    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[0] = *(int32_t *)(mode + 1956);
    else
        *(struct vec4 *)&zoom[0] = *(struct vec4 *)(mode + 1956);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[1] = *(int32_t *)(mode + 2004);
    else
        *(struct vec4 *)&zoom[1] = *(struct vec4 *)(mode + 2004);
    if (zoom[0] == zoom[1]) {
        frame = **(uint8_t ***)camera;
        pos.x = *(int32_t *)(frame + 20);
        pos.y = *(int32_t *)(frame + 24);
        pos.z = *(int32_t *)(frame + 28);
        pos.y = -pos.y;
        GameCameraGetTargetPosition(camera, &target);
        frame = **(uint8_t ***)camera;
        dir.x = *(int16_t *)(frame + 4);
        dir.y = *(int16_t *)(frame + 10);
        dir.z = *(int16_t *)(frame + 16);
        dir.y = -dir.y;
        ln.p = target;
        ln.d = dir;
        EGSGeometry_PointProjectOnPlane(&pos, &ln, out);
    } else {
        LOSGetGobjLOSTestPoint(gobj, out);
    }
}

/* SF3 unit: sniper_check_los | SniperCheckLOS */
#include "sf3/main_names.h"
#include <stdint.h>

/* SniperCheckLOS (SF3 0x8004AC88): SF2 SniperCheckLOS (SF2 0x80049940, claude/sf2 round 29) adapted to SF3.
 * SF3 changes: player block offsets +24 (camera +248, hits weapon +228, weapon +540, sniper block +536, marker strings
 * +1416/+1420/+1424, scope window records +636/+640); the cast direction is kept in the aim block (+252); after
 * SniperCheckHits the sorted LOS hits are copied (LOSInfoCreate) and the aim test point (+236) is taken from
 * losTestHit or the hit position. Field and helper names are authored. */
typedef struct SfSlVec { int32_t x, y, z, pad; } SfSlVec;
typedef struct SfSlHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSlVec normal; SfSlVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSlHit;
static inline uint8_t SlIsObj(SfSlHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; }
static inline int32_t SlId(SfSlHit *h) { int32_t id; if (h != 0 && (uint32_t)(h->kind - 1) < 2) id = *(uint16_t *)(h->owner + 20) & 0x3FF; else id = -1; return id; }

typedef struct SfSlMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSlMatrix;
typedef struct SfSlRequest {
    SfSlVec *from;
    SfSlVec *to;
    uint8_t *ignore;
    int32_t ignore_target;
    SfSlVec *dir;
    SfSlVec *angles;
    int32_t length;
    uint8_t *no_hit;
    SfSlVec *hit_pos;
    SfSlVec *hit_normal;
    int32_t hit_info;
    int32_t *window_hit;
    void *window_info;
} SfSlRequest;
typedef struct SfSlWindow { SfSlVec normal; SfSlVec pos; uint8_t *owner; } SfSlWindow;
typedef struct SfSlSniper {
    uint8_t pad_00[12];
    int32_t bones_hit;
    uint8_t pad_10[8];
    int16_t gobj_hit;
    uint8_t pad_1a[74];
    int32_t window_hit[1];
    int32_t window_info[1];
    uint8_t pad_6c[16];
    int32_t windows[7];
    SfSlWindow records[7];
    int32_t window_count;
} SfSlSniper;
typedef struct SfSlAim {
    uint32_t flags;
    uint8_t pad_04[68];
    int16_t material;
    int16_t pad_4a;
    SfSlVec hit_pos;
    uint8_t pad_5c[16];
    SfSlVec hit_normal;
    uint8_t pad_7c[16];
    SfSlHit last;
    uint8_t pad_dc[16];
    SfSlVec test_pos;
    SfSlVec aim_dir;
} SfSlAim;

extern uint8_t SniperModeHasScope(uint8_t *gobj);
extern uint8_t gMultiPlayerFlag;
extern SfSlHit *losBlocker;
extern SfSlHit *losTestHit;
extern int32_t losResultCount;
extern int32_t losResultGobjs[];
extern SfSlHit *losResultHits[];
extern void LOSGetGobjLOSTestPoint(uint8_t *gobj, SfSlVec *point);
extern void SniperGetLineOfSightPoint(uint8_t *gobj, uint8_t *camera, SfSlVec *out);
extern int32_t _LOSPointAlongAngleDirectionYXZ(SfSlRequest *req);
extern int32_t _LOSPointAlongDirection(SfSlRequest *req);
extern void AnimateGobjRequestAim(uint8_t *gobj, SfSlVec *point, uint32_t target, uint8_t use_gobj, uint8_t kind, uint8_t request, int32_t data);
extern void SniperCheckHits(uint8_t *gobj, int32_t weapon);
extern void LOSInfoCreate(SfSlAim *aim);
extern int32_t TextIsStringShowing(int32_t id);
extern void TextRemoveString(int32_t id);

#define SL_PLAYER(g) (*(uint8_t **)((g) + 32))
#define SL_PARAM(p, flag, src, dst) \
    if (*(int32_t *)((p) + (flag)) == 0) { \
        (dst).x = ((SfSlVec *)((p) + (src)))->x; \
    } else { \
        (dst) = *(SfSlVec *)((p) + (src)); \
    }

void SniperCheckLOS(uint8_t *gobj)
{
    uint8_t *pi = SL_PLAYER(gobj);
    SfSlAim *ai = *(SfSlAim **)(gobj + 20);
    uint8_t *cam = *(uint8_t **)(pi + 248);
    int32_t weapon = *(int32_t *)(pi + 540);
    int32_t hits = *(int32_t *)(pi + 228);
    int32_t text1 = *(int32_t *)(pi + 1416);
    int32_t text3 = *(int32_t *)(pi + 1424);
    SfSlSniper *sn = (SfSlSniper *)(pi + 536);
    SfSlVec dir;
    SfSlVec pos;
    SfSlVec a;
    SfSlVec b;
    SfSlRequest req;
    uint8_t nohit;
    SfSlHit *blocker;
    int32_t t;
    int32_t n;
    int32_t i;

    if (!SniperModeHasScope(gobj)) {
        if (weapon == 7 || (weapon == 8 || weapon == 9)) {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, dir)
            LOSGetGobjLOSTestPoint(gobj, &pos);
            if (weapon == 8) {
                a = *(SfSlVec *)(*(uint8_t **)(gobj + 12) + 128);
                dir.y = a.y;
                pos.y += 160;
            }
        } else {
            SL_PARAM(*(uint8_t **)(cam + 164), 2272, 2328, a)
            SL_PARAM(*(uint8_t **)(cam + 164), 2596, 2652, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            SniperGetLineOfSightPoint(gobj, cam, &pos);
        }
        ai->aim_dir = dir;
        req.from = &pos;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.angles = &dir;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = sn->window_hit;
        req.window_info = sn->window_info;
        _LOSPointAlongAngleDirectionYXZ(&req);
    } else {
        SfSlMatrix *m;

        SniperGetLineOfSightPoint(gobj, cam, &a);
        m = ***(SfSlMatrix ****)(SL_PLAYER(gobj) + 248);
        b.x = m->m[0][2];
        b.y = m->m[1][2];
        b.z = m->m[2][2];
        b.y = -b.y;
        ai->aim_dir = b;
        req.from = &a;
        req.ignore = gobj;
        req.ignore_target = 0;
        req.dir = &b;
        req.length = 6400;
        req.no_hit = &nohit;
        req.hit_pos = &ai->hit_pos;
        req.hit_normal = &ai->hit_normal;
        req.hit_info = 0;
        req.window_hit = (int32_t *)(pi + 636);
        req.window_info = pi + 640;
        _LOSPointAlongDirection(&req);
    }
    ai->flags = (ai->flags & ~0x20000) | ((nohit & 1) << 17);
    AnimateGobjRequestAim(gobj, &ai->hit_pos, 0, 0, 0, 0, 7);
    SniperCheckHits(gobj, hits);
    LOSInfoCreate(ai);
    if (losTestHit != 0) {
        ai->test_pos = losTestHit->pos;
    } else {
        ai->test_pos = ai->hit_pos;
    }
    if (text1 != -1) {
        if (!TextIsStringShowing(text1)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
        } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
            TextRemoveString(text1);
            *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
        }
    }
    if (gMultiPlayerFlag) {
        t = *(int32_t *)(SL_PLAYER(gobj) + 1420);
        if (t != -1) {
            if (!TextIsStringShowing(t)) {
                *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
            } else if (sn->gobj_hit == -1 || !(sn->bones_hit & 1)) {
                TextRemoveString(t);
                *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
            }
        }
    }
    if (text3 != -1) {
        if (!TextIsStringShowing(text3)) {
            *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
        } else if (sn->gobj_hit == -1 || !sn->bones_hit) {
            TextRemoveString(text3);
            *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
        }
    }
    ai->material = 25;
    if (losBlocker != 0) {
        blocker = losBlocker;
        ai->hit_pos = blocker->pos;
        ai->hit_normal = blocker->normal;
        if (SlIsObj(&ai->last) && SlId(blocker) != SlId(&ai->last)) {
            if (text1 != -1) {
                TextRemoveString(text1);
                *(int32_t *)(SL_PLAYER(gobj) + 1416) = -1;
            }
            if (gMultiPlayerFlag) {
                int32_t u = *(int32_t *)(SL_PLAYER(gobj) + 1420);
                if (u != -1) {
                    TextRemoveString(u);
                    *(int32_t *)(SL_PLAYER(gobj) + 1420) = -1;
                }
            }
            if (text3 != -1) {
                TextRemoveString(text3);
                *(int32_t *)(SL_PLAYER(gobj) + 1424) = -1;
            }
        }
        ai->last = *blocker;
        {
            int32_t mat = losBlocker->poly[1];

            ai->material = mat & 0x1F;
        }
    } else {
        nohit = 1;
    }
    n = losResultCount;
    if ((uint32_t)n > 7)
        n = 7;
    for (i = 0; i < n; i++) {
        SfSlHit *h;
        SfSlWindow *r;

        r = &sn->records[i];
        h = losResultHits[i];
        sn->windows[i] = losResultGobjs[i];
        r->normal = h->normal;
        r->pos = h->pos;
        r->owner = h->owner;
    }
    sn->window_count = n;
}
/* SF3 unit: sf_func_8004b438 | sf_func_8004B438 */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* sf_func_8004B438: no MAP name (SF3 sniper-mode routine next to SniperCheckLOS; name unknown). Runs the sniper LOS
 * check (0x8004AC88), reads the two aim values at +1956 / +2004 of the view's aim record (when the record's +1948 mode
 * word is set, retail copies the whole 16-byte record into the 4-byte locals - an original stack overrun that only
 * happens in that mode), sets gobj info +944 to 0 when both are zero and the joystick state bit (0x1E00 >> state) is
 * set, else 1, then requests CAS action 43 unless the current weapon (player +228 or game-object table +36 & 0x3F) is
 * 0, 29-32 or has no pickup ammo, and always action 6. Fresh C from the disassembly (gcc-2.7.2-psx). Field names are
 * authored. */

typedef struct SfSniperQuad { int32_t a, b, c, d; } SfSniperQuad;
typedef struct SfSniperPickup { uint8_t ammo_00; uint8_t pad_01[35]; } SfSniperPickup;

extern uint8_t *sfSniperPlayer1 __asm__("gPlayerInfo");
extern uint8_t *sfSniperPlayer2 __asm__("sf_gPlayer2Info");
extern SfSniperPickup gWeaponPickupAmmo[];
extern void SniperCheckLOS(uint8_t *gobj);
extern void CASRequestAction(int32_t id, int32_t action);

void SniperRequestAimActions(uint8_t *gobj)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int32_t active = *(int32_t *)(info + 540);
    uint8_t *view = *(uint8_t **)(info + 248);
    uint8_t *joy = *(uint8_t **)(info + 244);
    int32_t x;
    int32_t y;
    uint8_t *aim;
    int32_t weapon;
    int32_t skip;

    if (active != 0) {
    SniperCheckLOS(gobj);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        x = *(int32_t *)(aim + 1956);
    else /* retail copies the whole 16-byte record into the 4-byte local (overruns y and the save area) */
        *(SfSniperQuad *)&x = *(SfSniperQuad *)(aim + 1956);
    aim = *(uint8_t **)(view + 164);
    if (*(int32_t *)(aim + 1948) == 0)
        y = *(int32_t *)(aim + 2004);
    else
        *(SfSniperQuad *)&y = *(SfSniperQuad *)(aim + 2004);
    if (x == 0 && y == 0 && ((0x1E00 >> *(int32_t *)(joy + 472)) & 1))
        (*(uint8_t **)(gobj + 32))[944] = 0;
    else
        (*(uint8_t **)(gobj + 32))[944] = 1;
    if (gobj == sfSniperPlayer1 || gobj == sfSniperPlayer2)
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    skip = 0;
    if (weapon == 0 || (uint32_t)(weapon - 29) < 2 || gWeaponPickupAmmo[weapon].ammo_00 == 0 || (uint32_t)(weapon - 31) < 2)
        skip = 1;
    if (!skip)
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    CASRequestAction(*(int16_t *)(gobj + 2), 6);
    } else
        info[944] = 1;
}

/* SF3 unit: sniper_shoot | SniperShoot */
#include <stdint.h>


typedef struct SfSsVec { int32_t x, y, z, pad; } SfSsVec;
typedef struct SfSsHit { int32_t pad_00[2]; int32_t kind; int32_t pad_0c; SfSsVec normal; SfSsVec pos; uint8_t pad_30[24]; uint8_t *owner; int16_t *poly; } SfSsHit;
typedef struct SfSsWindow { SfSsVec normal; SfSsVec pos; uint8_t *owner; } SfSsWindow;
typedef struct SfSsSniper {
    uint8_t pad_00[12];
    int32_t bones_hit;
    int16_t extra[4];
    int16_t gobj_hit;
    int16_t box_hit;
    uint8_t pad_1c[96];
    uint8_t *windows[7];
    SfSsWindow records[7];
    uint32_t window_count;
} SfSsSniper;
typedef struct SfSsRay { uint16_t flags; uint16_t pad_02; SfSsVec normal; SfSsVec pos; int32_t pad_24; } SfSsRay;
typedef struct SfSsAim {
    uint32_t flags;
    uint8_t pad_04[68];
    int16_t material;
    int16_t pad_4a;
    SfSsVec hit_pos;
    uint8_t pad_5c[16];
    SfSsVec hit_normal;
    uint8_t pad_7c[16];
    SfSsHit last;
    uint8_t pad_dc[48];
    int32_t ray_count;
    SfSsRay rays[1];
} SfSsAim;
typedef struct SfSsWeapon {
    uint32_t w0a : 27;
    uint32_t kind : 3;
    uint32_t w0b : 2;
    uint32_t w4;
    int16_t h8;
    int16_t death_action;
    uint32_t accuracy : 6;
    uint32_t near_damage : 10;
    uint32_t far_damage : 10;
    uint32_t w12b : 6;
    uint8_t pad_10[20];
} SfSsWeapon;

extern SfSsWeapon gWeaponInfo[];
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern SfSsHit *losBlocker;
extern uint32_t mpOptionIndex_8012D738;
extern int32_t playerWeaponActionPending;
extern uint8_t *gLevData2;
extern void (*D_80122360)(int16_t id);
extern void AnimateGobjRequestShotRecoil(uint8_t *gobj, int32_t mode);
extern void DamageGOBJ(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action);
extern void ParticleGrenadeLauncher(int16_t id, SfSsVec *at);
extern void ParticleTearGasLauncher(int16_t id, SfSsVec *at);
extern void DamageExplosion(int16_t id, SfSsVec *at, uint8_t mode);
extern void DamageGasCloud(int16_t id, SfSsVec *at, uint8_t mode, int32_t weapon);
extern void ParticleHitWall(int32_t id, SfSsVec *at, SfSsVec *normal, int32_t color);
extern void NPCSound(int32_t kind, void *move, int32_t range, int32_t extra);
extern void NPCRecordPlayerSighting(uint8_t *npc);
extern void EGSGeometry_GetFuzzyDistancePoint2Point(SfSsVec *a, SfSsVec *b, int32_t *out);
extern void DamageTerrainWithBulletHole(int16_t id, SfSsVec *at, SfSsVec *normal, SfSsVec *dir, int16_t fx);
extern void ParticleTracer(uint8_t *gobj, SfSsVec *at, int32_t mode);

static inline uint8_t SsIsObj(SfSsHit *h) { return h != 0 && (uint32_t)(h->kind - 1) < 2; }
static inline int32_t SsId(SfSsHit *h)
{
    int32_t id;

    if (h != 0 && (uint32_t)(h->kind - 1) < 2)
        id = *(uint16_t *)(h->owner + 20) & 0x3FF;
    else
        id = -1;
    return id;
}
static inline uint8_t SsFriendly(uint8_t *g)
{
    int32_t r = 0;
    uint8_t *info;

    if (g == gPlayerInfo || g == gPlayer2Info)
        r = 1;
    else {
        info = (uint8_t *)(*(int16_t *)(g + 2) * 76 + (uintptr_t)gameObjectsInfo);
        if (info[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000))
            r = 1;
    }
    return r;
}
/* FORCED: empty asm after r = -2 keeps jump.c from if-converting the 1022 arm, so jump2 cross-jumps the remap sites in retail's direction */
static inline int32_t SsDmg(int16_t d)
{
    int32_t r;

    if (d != 1022)
        r = d;
    else {
        r = -2;
        __asm__ volatile ("");
    }
    return r;
}
static inline int16_t SsDmgL(int32_t d)
{
    if (d == 1022)
        return -2;
    return d;
}

void SniperShoot(uint8_t *gobj)
{
    int32_t dmg = 0;
    int32_t win = -1;
    uint8_t *pi = *(uint8_t **)(gobj + 32);
    int32_t flag = 1;
    int32_t weapon = *(int32_t *)(pi + 228);
    SfSsAim *ai = *(SfSsAim **)(gobj + 20);
    SfSsVec from = **(SfSsVec **)(gobj + 12);
    SfSsSniper *sn = (SfSsSniper *)(pi + 536);
    SfSsVec dir;
    /* FORCED: one vector v reused for the negated surface normal and the distance target (separate vectors: frame slots shift, 11 words) */
    SfSsVec v;
    int32_t dist;
    uint8_t *rt;
    uint8_t head;
    uint32_t i;
    int32_t j;

    if (!(weapon == 31 || weapon == 32 || weapon == 29 || weapon == 30))
        AnimateGobjRequestShotRecoil(gobj, 0);
    else
        flag = 0;
    if (sn->window_count != 0) {
        for (i = 0; i < sn->window_count; i++) {
            uint8_t *w = sn->windows[i];

            if (w[38] == 15)
                win = i;
            else
                DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(w + 2), SsDmgL(gWeaponInfo[weapon].near_damage), 2194);
        }
    }
    dir.x = from.x - ai->hit_pos.x;
    dir.y = from.y - ai->hit_pos.y;
    dir.z = from.z - ai->hit_pos.z;
    for (j = 0; j < ai->ray_count; j++) {
        SfSsRay *ray = &ai->rays[j];

        if (ray->flags & 0x400)
            break;
        if (ray->flags & 1) {
            DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ray->pos, &ray->normal, &dir, 21);
            if (ray->flags & 0x10) {
                v.x = -ray->normal.x;
                v.y = -ray->normal.y;
                v.z = -ray->normal.z;
                DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ray->pos, &v, &dir, 21);
            }
        }
    }
    if (weapon == 24) {
        ParticleGrenadeLauncher(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (weapon == 27) {
        ParticleTearGasLauncher(*(int16_t *)(gobj + 2), &ai->hit_pos);
        return;
    }
    if (!(ai->flags & 0x20000)) {
        if (weapon == 31) {
            DamageExplosion(*(int16_t *)(gobj + 2), &ai->hit_pos, 1);
            return;
        }
        if (weapon == 32) {
            DamageGasCloud(*(int16_t *)(gobj + 2), &ai->hit_pos, 1, 32);
            return;
        }
        if (win >= 0) {
            SfSsWindow *rec;

            ai->last.kind = 1;
            rec = &sn->records[win];
            ai->last.owner = rec->owner;
            ai->last.normal = rec->normal;
            ai->last.pos = rec->pos;
            losBlocker = &ai->last;
            ai->hit_normal = rec->normal;
            ai->hit_pos = rec->pos;
        }
        if (SsIsObj(&ai->last)) {
            int32_t action;
            SfSsSniper *s2;
            int32_t k;

            head = 0;
            rt = gGobjArray[SsId(&ai->last)];
            if ((uint32_t)(rt[38] - 1) < 2) {
                /* FORCED: a1 register hint on the bones-hit word (plain: 2 words) */
                register int32_t bh __asm__("a1") = sn->bones_hit;

                if (bh) {
                    if (*(int16_t *)(*(uint8_t **)(rt + 24) + 8) != 32767) {
                        if (D_80122360)
                            D_80122360(*(int16_t *)(rt + 2));
                        if (weapon == 28 && !(sn->bones_hit & 1) && !((sn->bones_hit & 0x6000) && SsFriendly(rt))) {
                            dmg = -2;
                        } else if (sn->bones_hit & 1) {
                            if (gMultiPlayerFlag && !(mpOptionIndex_8012D738 & 1)) {
                                dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                            } else {
                                dmg = 32767;
                                head = 1;
                            }
                        } else if (sn->bones_hit & 0x6000) {
                            dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                            if (SsFriendly(rt))
                                dmg = -dmg;
                            else if ((uint32_t)(weapon - 20) < 2)
                                dmg = 32767;
                        } else if (sn->bones_hit & 0x8000) {
                            dmg = 0;
                            ParticleHitWall(-1, &ai->hit_pos, &ai->hit_normal, 0xC0FFFF);
                        } else {
                            dmg = SsDmg(gWeaponInfo[weapon].far_damage);
                        }
                    } else {
                        dmg = -SsDmg(gWeaponInfo[weapon].near_damage);
                    }
                } else if (sn->box_hit >= 0) {
                    uint8_t *g = gGobjArray[sn->box_hit];

                    NPCSound(1, *(void **)(g + 12), 480, -1);
                    NPCRecordPlayerSighting(g);
                }
            } else {
                int32_t *f = (int32_t *)*(uint8_t **)(*(uint8_t **)(rt + 8) + 12);

                v.x = f[5];
                v.y = f[6];
                v.z = f[7];
                v.y = -v.y;
                EGSGeometry_GetFuzzyDistancePoint2Point(&from, &v, &dist);
                if (dist < 961)
                    dmg = SsDmg(gWeaponInfo[weapon].near_damage);
                else
                    dmg = SsDmg(gWeaponInfo[weapon].far_damage);
            }
            if (dmg == 0)
                return;
            action = head ? 89 : gWeaponInfo[weapon].death_action;
            s2 = (SfSsSniper *)(*(uint8_t **)(gobj + 32) + 536);
            if (gMultiPlayerFlag) {
                (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1380))[9]++;
                if (action == 89 && *(int16_t *)(*(uint8_t **)(rt + 24) + 14) != action)
                    (*(int32_t **)(*(uint8_t **)(gobj + 32) + 1380))[7]++;
            }
            DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), *(int16_t *)(rt + 2), dmg, action);
            for (k = 0; k < 4; k++) {
                if (s2->extra[k] >= 0) {
                    DamageGOBJ(*(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), s2->extra[k], 32767, action);
                    s2->extra[k] = -1;
                }
            }
            if (gobj[38] != 2)
                return;
            playerWeaponActionPending = playerWeaponActionPending < 0 ? 1 : playerWeaponActionPending + 1;
            return;
        }
        if (!flag)
            return;
        {
            SfSsVec d;

            d.x = from.x - ai->hit_pos.x;
            d.y = from.y - ai->hit_pos.y;
            d.z = from.z - ai->hit_pos.z;
            if (ai->material == 0)
                ai->material = gLevData2[19];
            DamageTerrainWithBulletHole(*(int16_t *)(gobj + 2), &ai->hit_pos, &ai->hit_normal, &d, ai->material);
        }
    } else {
        /* FORCED: a0-a2 argument hints with an empty asm use keep the tracer arguments ahead of the material store (plain: 5 words) */
        register uint8_t *tg __asm__("a0") = gobj;
        register SfSsVec *tp __asm__("a1") = &ai->hit_pos;
        register int32_t tz __asm__("a2") = 0;

        __asm__ volatile ("" : : "r"(tg), "r"(tp), "r"(tz));
        ai->material = 25;
        ParticleTracer(tg, tp, tz);
    }
    playerWeaponActionPending = playerWeaponActionPending > 0 ? -1 : playerWeaponActionPending - 1;
}

/* SF3 unit: sniper_zoom_scope | SniperModeHasCursor SniperModeHasScope SniperModeHasZoomScope */
#include "sf3/recovered.h"

uint32_t SniperModeHasCursor(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return mode == 7 || mode == 1;
}

uint32_t SniperModeHasZoomScope(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return mode - 2 < 2;
}

uint32_t SniperModeHasScope(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return mode == 2 || mode == 3 || mode == 6 || mode == 4;
}

