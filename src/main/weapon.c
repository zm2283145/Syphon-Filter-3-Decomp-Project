/* SF3 unit: sniper_mode_has_no_zoom_scope | SniperModeHasNoZoomScope */
#include "sf3/recovered.h"

/* SniperModeHasNoZoomScope: AUTHORED name (guess). SF3-only routine with no SF2/SF1 counterpart: it sits between
 * SniperModeHasScope and iTargetProbDistance, where SF2's SYPHON.MAP has nothing. It is the negation of
 * SniperModeHasZoomScope: true unless the owner's sniper mode (owner+0x20 -> +0x21c) is 2 or 3. */
uint32_t SniperModeHasNoZoomScope(const uint8_t *owner)
{
    const uint8_t *state =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x20);
    uint32_t mode = *(const uint32_t *)(state + 0x21c);
    return !(mode - 2 < 2);
}
/* SF3 unit: weapon_update | WeaponUpdate */
#include "sf3/recovered.h"

/* WeaponUpdate: SF2 SYPHON.MAP name by position and size (SF2 0x8006072C, 500 bytes in both). Updates the 30 dropped-weapon
 * pickups (mWeaponUsed: sector index or -1, mWeaponAnimPool display anims, mWeaponFramePool 36-byte frames): in an active
 * sector the anim is shown and, when the player (gobj) comes within 192 units, the weapon is offered through
 * PickupSetDataIDs/PickupObjectSet (ammo from the weapon table +14) and removed once PickupObjectTake succeeds; in an
 * inactive sector the anim is hidden. The 36-byte weapon-table view keeps the table address unhoisted, as in retail. */
typedef struct { int32_t vx, vy, vz, pad; } SfWuVec;

void WeaponUpdate(uint8_t *gobj)
{
    extern int32_t mWeaponUsed[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t mWeaponFramePool[];
    extern uint8_t *gTerrSector_b __asm__("gTerrSector");
    extern struct { uint8_t pad[14]; uint8_t ammo; uint8_t rest[21]; } gWeaponInfo[30];
    extern void EGSDisplayAddAnim(uint8_t *display, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim);
    extern void PickupSetDataIDs_s(uint32_t packed, int16_t *a, int16_t *b) __asm__("PickupSetDataIDs");
    extern void PickupObjectSet(int32_t id, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern uint8_t PickupObjectTake(int32_t id, int32_t a);
    uint8_t **disp = *(uint8_t ***)(*(uint8_t **)(gobj + 32) + 248);
    int32_t i;
    SfWuVec pos;
    int32_t dist;
    int16_t id1;
    int16_t id2;
    int32_t ammo;

    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];

        if (mWeaponUsed[i] < 0)
            continue;
        if (**(int32_t **)(gTerrSector_b + mWeaponUsed[i] * 64) != 0) {
            if (*(uint8_t **)(anim + 12) == 0) {
                *(uint8_t **)(anim + 12) = mWeaponFramePool + i * 36;
                EGSDisplayAddAnim(*disp, anim);
            }
            pos = *(SfWuVec *)*(uint8_t **)(gobj + 12);
            pos.vy = -pos.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.vx, (int32_t *)(*(uint8_t **)(anim + 12) + 20), &dist);
            if (dist < 192) {
                PickupSetDataIDs_s(anim[22], &id1, &id2);
                if (id2 != 0)
                    ammo = gWeaponInfo[id2].ammo;
                else
                    ammo = 0;
                PickupObjectSet(*(int16_t *)(gobj + 2), -1, id1, id2, ammo, 0);
                if (PickupObjectTake(*(int16_t *)(gobj + 2), 0)) {
                    mWeaponUsed[i] = -1;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
            }
        } else if (*(uint8_t **)(anim + 12) != 0) {
            *(uint8_t **)(anim + 12) = 0;
            EGSDisplayDeleteAnim(*disp, anim);
        }
    }
}

/* SF3 unit: weapon_available | WeaponNumAvailable */
#include "sf3/recovered.h"

uint32_t WeaponNumAvailable(const uint8_t *owner)
{
    const uint32_t *weapons = (const uint32_t *)(uintptr_t)
                              *(const uint32_t *)(owner + 32);
    const uint32_t *masks = weapons + 15;
    uint32_t count = 0;
    uint32_t bits = masks[0];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    bits = masks[1];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    return count;
}

/* SF3 unit: weapon_add | WeaponAdd */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_add.c; names from the SF2 SYPHON.MAP. */

void WeaponAdd(uint8_t *player, int weapon, int ammo)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })

    extern void WeaponAddAmmo(uint8_t *, int, int);
    extern void WeaponSelect(uint8_t *, int, int);
    unsigned char first = WeaponNumAvailable((const uint8_t *)player) == 0;

    BIT_ARRAY_SET(*(uint8_t **)(player + 32) + 60, weapon);
    if (ammo)
        WeaponAddAmmo(player, weapon, ammo);
    if (first)
        WeaponSelect(player, weapon, 0);
}

/* SF3 unit: weapon_remove | WeaponRemove */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_remove.c with SF3 field offsets/constants (204->228); names from the SF2 SYPHON.MAP. */

void WeaponRemove(uint8_t *player, int weapon)
{
#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })

    extern int WeaponGetNextID(uint8_t *);
    extern void WeaponSelect(uint8_t *, int, int);
    struct inv { uint32_t bits[2]; uint16_t ammo[32][2]; };
    struct inv *inv = (struct inv *)(*(uint8_t **)(player + 32) + 60);
    uint16_t *ammo = inv->ammo[weapon];

    if (*(int *)(*(uint8_t **)(player + 32) + 228) == weapon)
        WeaponSelect(player, WeaponGetNextID(player), 0);
    ammo[0] = 0;
    ammo[1] = 0;
    BIT_ARRAY_CLEAR(inv, weapon);
}

/* SF3 unit: weapon_transfer_ammo | WeaponTransferAmmo */
/* WeaponTransferAmmo: name by position from the SF2 prototype SYPHON.MAP (same 144-byte size). Moves a weapon's
 * clip + spare ammo to another weapon, reselects if it was current, then removes it. Record layout is a guess:
 * ammo pairs at +68 (4 bytes per weapon), current weapon id at +228. */
#include <stdint.h>
typedef struct { uint16_t clip, spare; } AmmoPair;
typedef struct { uint8_t pad[228]; int32_t current; } WeaponInfo;
extern void WeaponAdd(void *gobj, int weapon, int ammo);
extern void WeaponSelect(void *gobj, int weapon, int flag);
extern void WeaponRemove(void *gobj, int weapon);

void WeaponTransferAmmo(uint8_t *gobj, int from, int to)
{
    WeaponInfo *info = *(WeaponInfo **)(gobj + 32);
    AmmoPair *a = (AmmoPair *)info + from;

    a += 17;
    WeaponAdd(gobj, to, a->clip + a->spare);
    if (info->current == from)
        WeaponSelect(gobj, to, 0);
    WeaponRemove(gobj, from);
}

/* SF3 unit: weapon_has_max_ammo | WeaponHasMaxAmmo */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_has_max_ammo.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponHasMaxAmmo(char *owner, int weapon)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    extern struct { char pad[12]; unsigned char max; char pad2[2]; unsigned char clips; char pad3[20]; } gWeaponInfo[];
    struct slot *ammo = (struct slot *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    int max = gWeaponInfo[weapon].max;
    if (max != 0) {
        int clips = gWeaponInfo[weapon].clips & 7;
        if (clips)
            return !(ammo->clip + ammo->reserve < max * (clips + 1));
        return !(ammo->clip < max);
    }
    return 0;
}

/* SF3 unit: weapon_add_ammo | WeaponAddAmmo */
#include "sf3/recovered.h"

int32_t WeaponAddAmmo(uint8_t *gobj, int32_t weapon, int32_t amount)
{
    extern struct {
        uint8_t unknown_00[12];
        uint8_t clip_size;
        uint8_t unknown_0d[2];
        uint8_t clips;
        uint8_t unknown_10[20];
    } gWeaponInfo[];
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void InterfaceWeaponDisplayUpdate(int32_t display);
    uint8_t *state = *(uint8_t **)(gobj + 32);
    int32_t offset = weapon * 4 + 68;
    uint16_t *ammo = (uint16_t *)(state + offset);
    int32_t clip_size = gWeaponInfo[weapon].clip_size;

    if (clip_size) {
        int32_t clips = gWeaponInfo[weapon].clips & 7;
        if (clips) {
            int32_t reserve = ammo[0];
            int32_t loaded = ammo[1];
            int32_t max;
            if (reserve >= clip_size * (clips + 1))
                return 0;
            reserve += amount;
            max = clip_size * clips;
            if (reserve > max) {
                int32_t excess = reserve - max;
                reserve = max;
                if (excess) {
                    loaded += excess;
                    if (loaded > clip_size) {
                        amount -= loaded - clip_size;
                        loaded = clip_size;
                    }
                    ammo[1] = loaded;
                }
            }
            ammo[0] = reserve;
            if (ammo[1] == 0)
                WeaponReload(gobj, weapon);
        } else {
            int32_t loaded, max;
            ammo[1] += amount;
            loaded = ammo[1];
            max = gWeaponInfo[weapon].clip_size;
            if (loaded > max) {
                amount -= loaded - max;
                ammo[1] = max;
            }
        }
    } else {
        ammo[1] += amount;
    }
    if (weapon == *(int32_t *)(state + 228))
        InterfaceWeaponDisplayUpdate(*(int32_t *)(state + 240));
    return amount;
}


/* SF3 unit: weapon_set_ammo | WeaponSetAmmo */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_set_ammo.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void WeaponSetAmmo(char *owner, int weapon, int amount)
{
    extern void WeaponAddAmmo(char *, int, int);
    struct ammo { short clip; short reserve; };
    struct ammo *ammo = (struct ammo *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    ammo->reserve = 0;
    ammo->clip = 0;
    WeaponAddAmmo(owner, weapon, amount);
}

/* SF3 unit: weapon_get_anim | WeaponGetAnim */
#include <stdint.h>
#include <stddef.h>

/* mWeaponUsed / mWeaponAnimPool are SF2 prototype SYPHON.MAP names. */
extern int mWeaponUsed[30];
extern int mWeaponAnimPool[30];

int WeaponGetAnim(int weapon)
{
    int i;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == weapon)
            return mWeaponAnimPool[i];
    }
    return 0;
}
/* SF3 unit: weapon_get_tip | WeaponGetTip */
#include "sf3/recovered.h"

/* WeaponGetTip: SYPHON.MAP name. Returns the world position of the muzzle of the weapon held by gobj: the weapon's
 * tip offset (gWeaponInfo +30/+31) is transformed by the hand bone matrix (model +24 -> +32, Y/Z axes flipped into the
 * static matrix sf_weapon_tip_matrix_801325c8) and translated by the bone position. Always returns 1. */
int WeaponGetTip(uint8_t *gobj, int32_t *tip)
{
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } TipMatrix;
    typedef struct { uint8_t pad[30]; int8_t y; int8_t z; uint8_t pad2[4]; } WeaponTipInfo;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern WeaponTipInfo gWeaponInfo[];
    extern TipMatrix sf_weapon_tip_matrix_801325c8;
    extern TipMatrix sf_weapon_tip_matrix_arg[] __asm__("sf_weapon_tip_matrix_801325c8+0");
    WeaponTipInfo *w;
    int16_t *src;
    int weapon;

    if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
    w = &gWeaponInfo[weapon];
    tip[0] = 0;
    tip[1] = w->y;
    tip[2] = w->z;
    src = *(int16_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
    sf_weapon_tip_matrix_801325c8.m[0] = src[0];
    sf_weapon_tip_matrix_801325c8.m[1] = -src[1];
    sf_weapon_tip_matrix_801325c8.m[2] = src[2];
    sf_weapon_tip_matrix_801325c8.m[3] = -src[3];
    sf_weapon_tip_matrix_801325c8.m[4] = src[4];
    sf_weapon_tip_matrix_801325c8.m[5] = -src[5];
    sf_weapon_tip_matrix_801325c8.m[6] = src[6];
    sf_weapon_tip_matrix_801325c8.m[7] = -src[7];
    sf_weapon_tip_matrix_801325c8.m[8] = src[8];
    sf_weapon_tip_matrix_801325c8.t[0] = ((int32_t *)src)[5];
    sf_weapon_tip_matrix_801325c8.t[1] = -((int32_t *)src)[6];
    sf_weapon_tip_matrix_801325c8.t[2] = ((int32_t *)src)[7];
    ApplyMatrixLV(sf_weapon_tip_matrix_arg, tip, tip);
    tip[0] += sf_weapon_tip_matrix_801325c8.t[0];
    tip[1] += sf_weapon_tip_matrix_801325c8.t[1];
    tip[2] += sf_weapon_tip_matrix_801325c8.t[2];
    return 1;
}


/* SF3 unit: weapon_set_previous_next_i_ds | WeaponSetPreviousNextIDs */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_set_previous_next_ids.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void WeaponSetPreviousNextIDs(int id, int prev, int next)
{
    extern char mWeaponPrev[];
    extern char mWeaponNext[];
    mWeaponPrev[id] = prev;
    mWeaponNext[id] = next;
}

/* SF3 unit: weapon_get_previous_id | WeaponGetPreviousID */
#include <stddef.h>
#include "sf3/weapon_bit_test.h"

extern uint8_t mWeaponPrev[];

/* SF2 SYPHON.MAP names WeaponGetPreviousID. Walk the predecessor table
 * until a weapon is available, the search wraps, or the current weapon is reached. */
int WeaponGetPreviousID(uint8_t *gobj, int id)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t *available = (uint32_t *)(info + 60);
    int start = id;

    if (available != NULL) {
        int current;
        id = mWeaponPrev[id];
        current = *(int32_t *)(info + 228);
        if (id != current) {
            uint32_t *bits = available;
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponPrev[id];
            } while (id != stop);
        }
    }
    return id;
}

/* SF3 unit: weapon_get_next_id | WeaponGetNextID */
#include <stddef.h>
#include "sf3/weapon_bit_test.h"

extern uint8_t mWeaponNext[];
extern uint32_t WeaponNumAvailable(const uint8_t *owner);

/* SF2 SYPHON.MAP names WeaponGetNextID. Walk the successor table
 * until a weapon is available, the search wraps, or the current weapon is reached. */
int WeaponGetNextID(uint8_t *gobj, int id)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int start = id;

    if ((int32_t)WeaponNumAvailable(gobj) > 0) {
        int current;
        id = mWeaponNext[id];
        current = *(int32_t *)(info + 228);
        if (id != current) {
            uint32_t *bits = (uint32_t *)(*(uint8_t **)(gobj + 32) + 60);
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponNext[id];
            } while (id != stop);
        }
    }
    return id;
}

/* SF3 unit: i_weapon_allocate_anim | iWeaponAllocateAnim */
#include "sf3/recovered.h"

/* iWeaponAllocateAnim: SF2 SYPHON.MAP name (prototype 0x80061210); ported unchanged from SF2 main-a's match.
 * Picks a weapon animation slot for 'owner' from the 30-entry ring
 * mWeaponUsed / mWeaponAnimPool: scans forward from the slot after mCurWeaponAnimIdx until a never-used slot (-1),
 * remembering the first slot whose owner word has bit 31 clear; if the scan wrapped round and the slot's animation
 * is still busy (+12), the remembered slot (or the next one) is taken. Records the owner, makes it current, returns
 * the index through 'index' and the animation. */
uint8_t *iWeaponAllocateAnim(int32_t owner, int32_t *index)
{
    extern int32_t mCurWeaponAnimIdx;
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    int32_t i = mCurWeaponAnimIdx + 1;
    int32_t spare = -1;

    if (i >= 30)
        i = 0;
    while (i != mCurWeaponAnimIdx) {
        int32_t used = mWeaponUsed[i];

        if (used == -1)
            break;
        if (!(used & 0x80000000) && spare < 0)
            spare = i;
        i++;
        if (i >= 30)
            i = 0;
    }
    if (i == mCurWeaponAnimIdx) {
        if (*(int32_t *)(mWeaponAnimPool[i] + 12) != 0) {
            if (spare >= 0)
                i = spare;
            else
                i++;
        }
    }
    mWeaponUsed[i] = owner;
    mCurWeaponAnimIdx = i;
    if (index != 0)
        *index = i;
    return mWeaponAnimPool[i];
}

/* SF3 unit: weapon_replace | WeaponReplace */
#include "sf3/recovered.h"

/* WeaponReplace: SF2 SYPHON.MAP name (prototype 0x80061304); ported from SF2 main-a's match with the SF3 player
 * weapon offset. Shows the weapon held by 'gobj' (players: current weapon at +32 -> +228, others:
 * the low 6 bits of the object record +36): finds the gobj's slot in mWeaponUsed (or allocates one with
 * iWeaponAllocateAnim), and if the weapon has a model (gWeaponInfo +4) sets up the animation (type 17, parented to
 * the gobj's model hand frame, weapon id at +22) and registers it with the main camera; otherwise frees the slot,
 * formats the "has no model" debug message (sprintf into a local buffer, never shown) and removes the animation. */
void WeaponReplace(uint8_t *gobj)
{
    typedef struct { uint8_t pad00[4]; int32_t model; uint8_t pad08[20]; uint8_t msg; uint8_t pad1d[7]; } WInfo;
    typedef struct { char *text; uint8_t pad[12]; } UseMsg;
    typedef struct { uint8_t pad00[36]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad26[38]; } ObjInfo;
    extern uint8_t *sPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sPlayer2 __asm__("sf_gPlayer2Info");
    extern ObjInfo *sObjInfo __asm__("gameObjectsInfo");
    extern WInfo gWeaponInfo[];
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    extern int32_t mCurWeaponAnimIdx;
    extern UseMsg gUseMsgs[];
    extern uint8_t *iWeaponAllocateAnim(uint8_t *owner, int32_t *index);
    extern void EGSDisplayAddAnim(void *cam, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(void *cam, uint8_t *anim);
    int32_t w;
    WInfo *wi;
    int32_t i;
    uint8_t *anim;
    char buf[80];

    if (gobj == sPlayer1 || gobj == sPlayer2)
        w = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        w = sObjInfo[*(int16_t *)(gobj + 2)].weapon;
    wi = &gWeaponInfo[w];
    if (w == 0)
        return;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == (int32_t)gobj)
            break;
    }
    if (i < 30) {
        anim = mWeaponAnimPool[i];
    } else {
        anim = iWeaponAllocateAnim(gobj, 0);
        i = mCurWeaponAnimIdx;
    }
    if (wi->model != 0) {
        *(int32_t *)(anim + 24) = 0;
        anim[9] = 17;
        *(uint8_t **)(anim + 24) = *(uint8_t **)(gobj + 8);
        *(int32_t *)(anim + 12) = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 24) + 32);
        *(int32_t *)(anim + 16) = wi->model;
        if (gobj == sPlayer1 || gobj == sPlayer2)
            *(int16_t *)(anim + 22) = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
        else
            *(int16_t *)(anim + 22) = sObjInfo[*(int16_t *)(gobj + 2)].weapon;
        EGSDisplayAddAnim(gCameraArray, anim);
    } else {
        *(int32_t *)(anim + 12) = 0;
        mWeaponUsed[i] = -1;
        sprintf(buf, "%s doesn't have a model for the player to hold?", gUseMsgs[gWeaponInfo[w].msg].text);
        EGSDisplayDeleteAnim(gCameraArray, anim);
    }
}

/* SF3 unit: weapon_select | WeaponSelect */
#include <stdint.h>

/* WeaponSelect: SF2 prototype SYPHON.MAP name (between WeaponReplace and WeaponDrop in both games).
 * Selects weapon w for a game object: 42 = previous weapon, 41 = next weapon that has a pickup
 * entry and ammo (falls back to the first candidate when none qualifies). Unless quiet is set,
 * updates the HUD weapon display, reloads and plays CAS action 38; always records the weapon in
 * the object's info record. Field names are guesses. */
typedef struct {
    uint8_t pad0[36];
    uint16_t weapon : 6;
    uint16_t rest : 10;
    uint8_t pad38[38];
} ObjectInfo76;

typedef struct {
    uint8_t available;
    uint8_t pad[35];
} WeaponPickupAmmo;

typedef struct {
    uint8_t pad0[8];
    uint16_t ammo[42][2];
} WeaponInventory;

extern ObjectInfo76 *gameObjectsInfo;
extern WeaponPickupAmmo gWeaponPickupAmmo[];
extern int WeaponGetPreviousID(uint8_t *gobj, int id);
extern int WeaponGetNextID(uint8_t *gobj, int id);
extern int WeaponNumAvailable(uint8_t *gobj);
extern void InterfaceWeaponChange(int handle);
extern void WeaponReload(uint8_t *gobj, int w);
extern void CASRequestAction(int id, int action);

void WeaponSelect(uint8_t *gobj, int w, int quiet)
{
    uint8_t *mi = *(uint8_t **)(gobj + 32);
    WeaponInventory *inv = (WeaponInventory *)(mi + 60);
    int cur;
    int first;

    if (w == 42) {
        w = WeaponGetPreviousID(gobj, *(int32_t *)(mi + 228));
    } else if (w == 41) {
        cur = *(int32_t *)(mi + 228);
        w = WeaponGetNextID(gobj, cur);
        first = w;
        if (!quiet && WeaponNumAvailable(gobj) >= 2) {
            while (w != cur) {
                if (gWeaponPickupAmmo[w].available
                    && (inv->ammo[w][1] != 0 || inv->ammo[w][0] != 0))
                    break;
                w = WeaponGetNextID(gobj, w);
            }
            if (w == cur)
                w = first;
        }
        *(int32_t *)((uint8_t *)inv + 168) = w;
        goto done;
    }
    *(int32_t *)(mi + 228) = w;
done:
    if (!quiet) {
        InterfaceWeaponChange(*(int32_t *)(mi + 240));
        WeaponReload(gobj, w);
        CASRequestAction(*(int16_t *)(gobj + 2), 38);
    }
    gameObjectsInfo[*(int16_t *)(gobj + 2)].weapon = w;
}

/* SF3 unit: weapon_drop | WeaponDrop */
#include "sf3/recovered.h"

void WeaponDrop(uint8_t *object, int makePickup)
{
    typedef struct {
        int16_t basis[3][3];
        int16_t pad;
        int32_t position[3];
        int32_t state;
    } DropFrame;
    typedef struct {
        uint8_t pad0[9];
        uint8_t type;
        uint8_t flags;
        uint8_t pad1;
        DropFrame *frame;
        uint32_t callback;
        uint8_t pad2[2];
        uint16_t sector;
        uint32_t state;
    } DropAnim;
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } DropOwnerInfo;
    extern int32_t mWeaponUsed[];
    extern DropAnim *mWeaponAnimPool[];
    extern DropFrame mWeaponFramePool[];
    extern DropOwnerInfo *volatile dropObjectInfo;
    extern uint8_t *volatile dropPlayer, *volatile dropOtherPlayer;
    extern uint8_t **volatile dropDefaultCamera;
    extern uint8_t gCameraArray[];
    extern const uint8_t dropMultiplayer[];
    extern volatile uint32_t dropCallback;
    extern void EGSDisplayDeleteAnim(uint8_t *, DropAnim *);
    extern void EGSDisplayAddAnim(uint8_t *, DropAnim *);
    extern void MatrixNormal_0(DropFrame *, DropFrame *);
    extern DropAnim *iWeaponAllocateAnim(int32_t, int32_t *);
    register uint8_t *owner __asm__("$18") = object;
    int make = makePickup;
    register int32_t sectorOwner __asm__("$20") = -1;
    register int32_t i __asm__("$23") = 0;
    register int32_t *used __asm__("$19") = mWeaponUsed;
    register int32_t animOffset __asm__("$22") = 0;
    register DropFrame *frame __asm__("$17") = mWeaponFramePool;
    register int32_t frameOffset __asm__("$21") = 0;
    register DropAnim *anim __asm__("$16");
    int32_t slot;

#define WORD_AT(ptr, offset) (*(uint32_t *)((uint8_t *)(ptr) + (offset)))
#define HALF_AT(ptr, offset) (*(int16_t *)((uint8_t *)(ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((uint8_t *)(ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND(owner);
    BIND(make);
    BIND(sectorOwner);
    BIND(i);
    BIND(used);
    BIND(animOffset);
    BIND(frame);
    BIND(frameOffset);
    do {
        if ((uint8_t *)*used == owner) {
            uint8_t flags;
            anim = *(DropAnim **)((uint8_t *)mWeaponAnimPool + animOffset);
            flags = anim->flags;
            *(volatile uint32_t *)&anim->state = 0;
            anim->type = 17;
            *(volatile uint32_t *)&anim->state = 0;
            anim->flags = flags & ~16;
            if (!(uint8_t)make) {
                *used = -1;
                anim->frame = 0;
                EGSDisplayDeleteAnim(gCameraArray, anim);
                goto next;
            } else {
                register uint8_t **camera __asm__("$2");
                uint8_t *sector;
                if (owner == dropPlayer || owner == dropOtherPlayer) {
                    camera = *(uint8_t ***)(PTR_AT(owner, 32) + 248);
                    BIND(camera);
                } else {
                    camera = dropDefaultCamera;
                    BIND(camera);
                }
                sector = (uint8_t *)EGSDisplayGetPointSector(*camera, anim->frame->position);
                if (sector) {
                    DropFrame *source;
                    sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    *used = sectorOwner;
                    source = anim->frame;
                    *frame = *source;
                    *(int32_t *)((uint8_t *)mWeaponFramePool + frameOffset + 32) = 0;
                    anim->frame = frame;
                    frame->basis[0][0] = 0;
                    frame->basis[2][0] = 0;
                    frame->basis[1][1] = 0;
                    frame->basis[1][2] = 0;
                    MatrixNormal_0(frame, frame);
                    {
                        register int32_t offset __asm__("$2") =
                            -(HALF_AT(PTR_AT(owner, 12), 262) + 40);
                        register uint8_t *player __asm__("$2");
                        BIND(offset);
                        frame->position[1] = offset;
                        player = dropPlayer;
                        BIND(player);
                        if (owner == player)
                            goto playerSector;
                        player = dropOtherPlayer;
                        BIND(player);
                        if (owner != player)
                            goto objectSector;
playerSector:
                        anim->sector = WORD_AT(PTR_AT(owner, 32), 228);
                        goto clearStatus;
objectSector:
                        anim->sector = dropObjectInfo[HALF_AT(owner, 2)].status & 63;
                        goto clearStatus;
                    }
                } else {
                    *used = -1;
                    anim->frame = 0;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
clearStatus:
                dropObjectInfo[HALF_AT(owner, 2)].status &= 0xffc0;
            }
        }
next:
        ++used;
        animOffset += 4;
        ++frame;
        ++i;
        frameOffset += 36;
    } while (i < 30);

    if ((uint8_t)make && !dropMultiplayer[0]) {
        register int allowed __asm__("$5") = 0;
        register int proof __asm__("$2");
        if (owner == dropPlayer || owner == dropOtherPlayer) {
            allowed = 1;
        } else {
            register int32_t index __asm__("$3") = HALF_AT(owner, 2);
            register int32_t offset __asm__("$2");
            register DropOwnerInfo *info __asm__("$4");
            register DropOwnerInfo *table __asm__("$3");
            BIND(index);
            offset = index * 5 * 4 - index;
            BIND(offset);
            table = dropObjectInfo;
            BIND(table);
            offset *= 4;
            info = (DropOwnerInfo *)(offset + (uint32_t)table);
            BIND(info);
            if (info->type != 65 && (info->status & 0x4000))
                allowed = 1;
        }
        proof = allowed;
        BIND(proof);
        if (proof) {
            uint8_t *health = PTR_AT(owner, 24);
            if (HALF_AT(health, 8) <= 0 && HALF_AT(health, 6)) {
                register DropAnim *pickup __asm__("$9");
                register DropFrame *source __asm__("$7");
                register DropFrame *pickupFrame __asm__("$6");
                register DropAnim *allocated __asm__("$2");
                if (sectorOwner < 0) {
                    register uint8_t *camera __asm__("$4");
                    register const int32_t *position __asm__("$5");
                    register uint8_t *model __asm__("$3");
                    uint8_t *sector;
                    if (owner == dropPlayer || owner == dropOtherPlayer) {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 32);
                        model = PTR_AT(owner, 8);
                        __asm__ ("" : "=r"(state), "=r"(model) : "0"(state), "1"(model));
                        camera = **(uint8_t ***)(state + 248);
                        position = (const int32_t *)PTR_AT(model, 12);
                        __asm__ ("" : "=r"(camera), "=r"(position) : "0"(camera), "1"(position));
                    } else {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 8);
                        BIND(state);
                        position = (const int32_t *)PTR_AT(state, 12);
                        camera = *dropDefaultCamera;
                    }
                    sector = (uint8_t *)EGSDisplayGetPointSector(camera, position + 5);
                    if (sector)
                        sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    if (sectorOwner < 0)
                        return;
                }
                allocated = iWeaponAllocateAnim(sectorOwner, &slot);
                {
                    register uint8_t *body __asm__("$3");
                    register DropFrame *pool __asm__("$4");
                    register int32_t index __asm__("$3");
                    register int32_t offset __asm__("$2");
                    body = PTR_AT(owner, 8);
                    BIND(body);
                    body = PTR_AT(body, 24);
                    __asm__ ("" : "=r"(allocated) : "0"(allocated), "r"(body));
                    pickup = allocated;
                    BIND(pickup);
                    source = (DropFrame *)PTR_AT(body, 52);
                    index = slot;
                    __asm__ ("" : "=r"(index), "=r"(source) : "0"(index), "1"(source) : "$4");
                    pool = mWeaponFramePool;
                    BIND(pool);
                    offset = index * 36;
                    BIND(offset);
                    pickupFrame = (DropFrame *)(offset + (uint32_t)pool);
                    BIND(pickupFrame);
                }
                *pickupFrame = *source;
                {
                    register uint8_t *camera __asm__("$4") = gCameraArray;
                    register int32_t index __asm__("$5");
                    register int32_t baseOffset __asm__("$3");
                    register uint8_t *model __asm__("$2");
                    register int32_t height __asm__("$2");
                    register uint32_t callback __asm__("$6");
                    register int32_t ownerIndex __asm__("$3");
                    BIND(camera);
                    index = slot;
                    model = PTR_AT(owner, 12);
                    __asm__ ("" : "=r"(index), "=r"(model) : "0"(index), "1"(model));
                    baseOffset = index * 9;
                    BIND(baseOffset);
                    height = HALF_AT(model, 262);
                    __asm__ ("" : "=r"(baseOffset) : "0"(baseOffset), "r"(height));
                    baseOffset *= 4;
                    *(uint32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 32) = 0;
                    __asm__ ("" : "=r"(height) : "0"(height) : "memory");
                    *(int32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 24) = -(height + 40);
                    pickup->sector = 64;
                    ownerIndex = HALF_AT(owner, 2);
                    callback = dropCallback;
                    {
                        register int32_t offset __asm__("$2");
                        __asm__ ("" : "=r"(ownerIndex), "=r"(callback) : "0"(ownerIndex), "1"(callback));
                        offset = ownerIndex * 5 * 4 - ownerIndex;
                        BIND(offset);
                        ((DropOwnerInfo *)((uint8_t *)dropObjectInfo + offset * 4))->status &= 0xbfff;
                    }
                    pickup->callback = callback;
                    EGSDisplayAddAnim(camera, pickup);
                }
            }
        }
    }
#undef BIND
#undef PTR_AT
#undef HALF_AT
#undef WORD_AT
}

/* SF3 unit: weapon_reload | WeaponReload */
/* WeaponReload: name by position from the SF2 prototype SYPHON.MAP (same 164-byte size). Tops up the weapon's loaded
 * count from its reserve up to the clip size (gWeaponSpriteInfo[weapon].clipSize, name guessed) and refreshes the
 * weapon display; returns 1 when anything was reloaded. Field names are guesses. */
#include <stdint.h>
typedef struct { uint16_t reserve; uint16_t loaded; } AmmoPair;
typedef struct { uint16_t count; uint16_t id; uint8_t clipSize; uint8_t pad[31]; } WeaponSpriteInfo; /* 36 bytes */
extern WeaponSpriteInfo gWeaponSpriteInfo[];
extern void InterfaceWeaponDisplayUpdate(void *iface);

int WeaponReload(uint8_t *gobj, int weapon)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    AmmoPair *ammo = (AmmoPair *)(info + (weapon * 4 + 68));
    int need;
    int reserve = ammo->reserve;

    if (reserve != 0) {
        need = gWeaponSpriteInfo[weapon].clipSize - ammo->loaded;
        if (need > 0) {
            if (need < reserve) {
                ammo->reserve -= need;
                ammo->loaded += need;
            } else {
                ammo->loaded += reserve;
                ammo->reserve = 0;
            }
            InterfaceWeaponDisplayUpdate(*(void **)(info + 240));
            return 1;
        }
    }
    return 0;
}


/* SF3 unit: weapon_play_reload_snd_cas_anim_cb | WeaponPlayReloadSndCASAnimCB */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_play_reload_snd_casanim_cb.c with the SF3 0x594-byte player record and SF3 constants (204->228, 8->16, 6->7, 19->23); names from the SF2 SYPHON.MAP. */

void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void SysPlaySong(int, int, uint8_t *, int);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int type;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        type = *(int *)(*(uint8_t **)(gobj + 32) + 228);
    else
        type = *(unsigned short *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 36) & 0x3f;
    if (type == 16) {
        if (empty)
            return;
        SysPlaySong(1, 7, gobj, 0);
    } else {
        SysPlaySong(1, 23, gobj, 0);
    }
}

/* SF3 unit: weapon_do_fired_callback | WeaponDoFiredCallback */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_do_fired_callback.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void WeaponDoFiredCallback(int weapon, int shooter)
{
    extern short gSneakFailObjID;
    if (gSneakFailObjID != -1)
        SysPostMessage(6, 5, weapon, gSneakFailObjID, shooter, 0, 0, 0);
}

/* SF3 unit: weapon_sub_round | WeaponSubRound */
/* SF3 MAIN 0x800668F0: ported from SF2 src/recovered/sf2_sweep_round7.c (sf_func_800644AC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 has no multiplayer song lookup (SF2 calls an overlay routine when gMultiPlayerFlag is set), the weapon ids are renumbered 8->0x10, 9->0x11, 0x15->0x18, 0x16/0x17->0x1F/0x20, 0x1C->0x1B, and the player ammo array has 40 entries (weapon/display fields at +0xE4/+0xF0; SF2 34 entries, +0xCC/+0xD8). */
#include "sf2/recovered.h"

/* WeaponSubRound: fired-weapon handler. NPC shooters play the weapon song or sound, count down the refire latch and request the fire CAS action; players spend a round, play the shot and request a reload or clip-swap action when the clip runs dry. */
void WeaponSubRound(uint8_t *gobj, int32_t slot) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern struct {
        uint8_t pad0[0xC];
        uint8_t refire;
        uint8_t uses_ammo;
        uint8_t pad0e;
        uint8_t clips;
        uint8_t pad10[2];
        int8_t song;
        int8_t wpn_snd;
        int16_t npc_snd;
        uint8_t pad16[0xE];
    } gWeaponInfo[];
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysPlayWpnSnd(int32_t, int32_t, uint8_t *, int32_t);
    extern void WeaponDoFiredCallback(int32_t, int32_t);
    extern uint8_t WeaponReload(uint8_t *, int32_t);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t, int32_t, int32_t);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void InterfaceWeaponDisplayUpdate(int32_t);
    extern int32_t CASRequestAction(int32_t, int32_t);
#define BFT(ptr, idx) ({ \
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
    struct {
        uint8_t pad0[0x44];
        struct { uint16_t clips; uint16_t rounds; } ammo[0x28];
        int32_t weapon;
        uint8_t padd0[8];
        int32_t display;
    } *mode;
    uint16_t *ammo;
    uint8_t *ai;
    int8_t snd;
    uint8_t fire;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
        int32_t weapon;
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        snd = gWeaponInfo[weapon].wpn_snd;
        if (snd == -2) {
            SysPlaySong(1, gWeaponInfo[weapon].song, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, (*(int32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) << 20) >> 28);
        }
        WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
        if ((gWeaponInfo[weapon].clips & 7) || (fire = 1, weapon == 0x11)) {
            (*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8))[0x3A]--;
            ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            fire = 0;
            if (ai[0x3A] == 0) {
                fire = 1;
                ai[0x3A] = gWeaponInfo[weapon].refire;
            }
        }
        if (*(uint8_t **)(gobj + 0x10) && fire) {
            if (weapon != 0x10 && weapon != 0x18 && weapon != 0x1B) {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x3E;
            } else {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x55;
            }
            *(int8_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x34) = 0x14;
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            }
            CASRequestAction(*(int16_t *)(gobj + 2), *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30));
        }
    } else {
        int32_t weapon;
        mode = *(void **)(gobj + 0x20);
        weapon = slot;
        if (weapon == 0) {
            weapon = mode->weapon;
        }
        ammo = (uint16_t *)&mode->ammo[weapon];
        if (ammo[1] != 0) {
            if (gWeaponInfo[weapon].uses_ammo != 0) {
                ammo[1]--;
            }
            snd = gWeaponInfo[weapon].song;
            if (snd >= 0) {
                SysPlaySong(1, snd, gobj, 0);
                if ((uint32_t)(weapon - 0x1F) >= 2) {
                    NPCSoundGobj(2, *(int16_t *)(gobj + 2), 0, gWeaponInfo[weapon].npc_snd);
                    WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
                }
            }
        }
        if ((*(uint8_t **)(gobj + 0x10))[0xC] != 8
            && (!(gWeaponInfo[weapon].clips & 7) || (ammo[1] == 0 && ammo[0] != 0))) {
            if (weapon != 0x10 && weapon != 0x18 && weapon != 0x1B) {
                if (WeaponReload(gobj, weapon)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x3E);
                }
            } else {
                uint8_t *bits = *(uint8_t **)(gobj + 0x10);
                if (!BFT(bits, 3) && !BFT(bits, 2)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x55);
                } else if (weapon == 0x10) {
                    WeaponPlayReloadSndCASAnimCB(*(int16_t *)(gobj + 2), 0x55, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate(mode->display);
    }
}

/* SF3 unit: weapon_get_rounds | WeaponGetRounds */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_get_rounds.c with SF3 field offsets/constants (18->23); names from the SF2 SYPHON.MAP. */

void WeaponGetRounds(char *owner, int weapon, int *clip, int *reserve)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    struct info { char pad[0x44]; struct slot ammo[1]; };
    extern short particleTaserState;
    if (weapon == 23) {
        if (clip) {
            if (particleTaserState == 0)
                *clip = 1;
            else
                *clip = 0;
        }
        if (reserve)
            *reserve = 0;
    } else {
        if (clip)
            *clip = (*(struct info **)(owner + 0x20))->ammo[weapon].clip;
        if (reserve)
            *reserve = (*(struct info **)(owner + 0x20))->ammo[weapon].reserve;
    }
}

/* SF3 unit: weapon_get_total_ammo_count | WeaponGetTotalAmmoCount */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_get_total_ammo_count.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponGetTotalAmmoCount(int a, int b)
{
    extern void WeaponGetRounds(int, int, int *, int *);
    int clip, reserve;
    WeaponGetRounds(a, b, &clip, &reserve);
    return clip + reserve;
}

/* SF3 unit: weapon_taser | WeaponTaser */
#include <stdint.h>

/* WeaponTaser 0x80066E58 (3,804 B). The taser weapon: on fire picks the target (sniper scope hit with the bone bits, or the
 * aim target), starts ParticleTaser, damages struck windows (weapon 23 near damage); while the arc holds it shocks the victim
 * (action 0x51 with the victim-position sound, fire at tick 31, electrocute animation and song 48) and drives the
 * interaction/taser camtroller modes (SF3 adds the gSysInfo mode 7 / mode 0 + far-distance interaction-on-victim case);
 * on release or loss it retracts, finishes the victim (0x7FFF damage after 30 ticks) and resets.
 * Name: SF2/SF1 WeaponTaser (SF2 prototype SYPHON.MAP name; SF2 retail 0x80064A74 credited in SF2 claude-match-main as
 * sf2_weapon_taser.c; REMAINING-US twin SF2 0x80062358 probable 0.61; SF3 PLAYERObjDispatch already links WeaponTaser here).
 * Written as SF3 C following the SF2 WeaponTaser logic (itself unforced, oriented on SF1's matched WeaponTaser) with SF3
 * offsets (player sniper record at +0x218, camtroller arg +0xFC, camera +0xF8). No register hints, asm, volatile or dummy
 * locals. FORCED: 3 constructs flagged by the publisher (round 8): WtPl view, integer address arithmetic, list re-read. WtBit is the game's tagged-pointer bit test; WtFriendly/WtDmg/WtK are honest helpers. */
typedef struct WtVec { int32_t x, y, z, pad; } WtVec;
typedef struct WtGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; WtVec *move; uint32_t *bits; uint8_t *target; int16_t *health; uint32_t *npc; uint8_t *player; uint8_t pad24[2]; uint8_t state; } WtGobj;
/* FORCED (publisher r8): one-field struct view for the player sniper word +0x21C, which is also read as *(int32_t *)(sn + 4). */
typedef struct WtPl { uint8_t pad000[0x21c]; int32_t sniper; } WtPl;
typedef struct WtWeapon { uint32_t w0; uint32_t w4; int16_t h8; int16_t kind; uint32_t w12a : 6; uint32_t near_damage : 10; uint32_t far_damage : 10; uint32_t w12b : 6; uint8_t pad16[20]; } WtWeapon;
typedef struct WtSys { int16_t mode; } WtSys;
extern WtWeapon gWeaponInfo[];
extern WtGobj **gGobjArray;
extern WtGobj *gPlayerInfo;
extern WtGobj *gPlayer2Info;
extern uint8_t *gameObjectsInfo;
extern int16_t particleTaserState;
extern uint8_t D_80122474;
extern int32_t D_80121E84;
extern int16_t D_80121E80;
extern int16_t gTaserGobjID;
extern WtVec D_8010D48C;
extern WtSys gSysInfo;
extern uint8_t sf_camera_fade_flag_801223A0;
extern struct WtCam { uint8_t pad00[6]; uint16_t flags; uint8_t pad08[472]; } gCameraArray[];
extern WtVec *SniperGetTarget(WtGobj *gobj, int32_t *id);
extern void ParticleTaserSetTarget(WtGobj *gobj, int32_t bone);
extern void ParticleTaser(WtGobj *gobj, void *aim);
extern void NPCDamagedByPC(int32_t id);
extern void DamageShowFlakJacketMsg(int32_t id);
extern void DamageGOBJ(int16_t from, int16_t by, int16_t id, int16_t damage, int16_t action);
extern int32_t SysPlaySong(int32_t a, int32_t b, void *c, int32_t d);
extern void SysStopSong(int32_t a, int32_t b);
extern void CASRequestAction(int32_t id, int32_t action);
extern void NPCSoundGobj(int32_t a, int32_t id, WtVec *pos, int32_t d);
extern void EGSGeometryINT_GetXZDistancePoint2Point(WtVec *a, WtVec *b, int32_t *out);
extern void EGSGeometryINT_GetDistancePointToPoint(WtVec *a, WtVec *b, int32_t *out);
extern void GTEMath_VectorNormal(WtVec *in, WtVec *out);
extern void EGSGeometry_VectorRotateYXZ(WtVec *in, WtVec *rot, WtVec *out);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern int rand(void);
extern void JoystickSetCamtrollerModeInteraction(WtGobj *gobj, int32_t on, WtGobj *who, WtVec *at, void *arg, int32_t f);
extern void JoystickSetCamtrollerModeTaser(WtGobj *gobj, int32_t on, WtGobj *vic, int32_t f);
extern void CameraSetTarget(uint8_t *cam, uint8_t *target);
extern void NPCPutFireOnNPCShow(int32_t id);
extern void AnimateGobjElectrocute(WtGobj *gobj);
extern void JoystickDirInputDeactivate(WtGobj *gobj, int32_t a, int32_t b);
extern void ParticleTaserRetract(void);
extern void JoystickCameraRequestGetBehind(WtGobj *gobj);

static inline uint8_t WtFriendly(WtGobj *g)
{
    int32_t r = 0;
    uint8_t *info;

    if (g == gPlayerInfo || g == gPlayer2Info
        /* FORCED (publisher r8): integer address arithmetic; 'gameObjectsInfo + g->id * 76' does not match */
        || ((info = (uint8_t *)(g->id * 76 + (uintptr_t)gameObjectsInfo))[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000)))
        r = 1;
    return r;
}

static inline int16_t WtDmg(int32_t d)
{
    if (d == 1022)
        return -2;
    return d;
}

static inline int32_t WtBit(uint32_t *bits, int32_t idx)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        idx += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = idx >> 5;
    mask = 1u << (idx & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline int32_t WtK(int32_t d)
{
    int32_t v = d * 3 / 4;
    int32_t m, k;

    m = 128;
    if (v < 128)
        m = v;
    k = 16;
    if (k < m)
        k = m;
    return k;
}

void WeaponTaser(WtGobj *gobj, uint8_t fire)
{
    uint8_t *pl;
    uint8_t *sn;
    void *camArg;
    int32_t stop = 0;

    pl = gobj->player;
    sn = pl + 0x218;
    camArg = pl + 0xfc;
    if (fire) {
        if (particleTaserState == 0 && D_80122474) {
            WtGobj *target;

            D_80121E84 = -1;
            D_80122474 = 0;
            target = 0;
            if (((WtPl *)pl)->sniper && gTaserGobjID == -1) {
                int32_t hitId;
                WtVec *aim;
                uint32_t i;

                aim = SniperGetTarget(gobj, &hitId);
                if (hitId >= 0)
                    target = gGobjArray[hitId];
                if (target != 0 && !(WtFriendly(target) && !(*(uint32_t *)(sn + 0xc) & 1) && (*(uint32_t *)(sn + 0xc) & 0x6000))
                    && !WtBit(target->bits, 10) && !(target->npc && (*target->npc & 1))
                    && target->health[4] != 0x7fff && target->health[4] > 0) {
                    int32_t bone = -1;
                    uint32_t bits = *(uint32_t *)(sn + 0xc);
                    int32_t b;

                    gTaserGobjID = hitId;
                    for (b = 0; b < 15; b++) {
                        if (bits & 1) {
                            bone = b;
                            break;
                        }
                        bits >>= 1;
                    }
                    ParticleTaserSetTarget(target, bone);
                    ParticleTaser(gobj, aim);
                    NPCDamagedByPC(gTaserGobjID);
                    *(int16_t *)gobj->target = hitId;
                } else {
                    gTaserGobjID = -1;
                    ParticleTaser(gobj, aim);
                    if (hitId >= 0 && WtFriendly(gGobjArray[hitId]))
                        DamageShowFlakJacketMsg(hitId);
                }
                if (*(uint32_t *)(sn + 0x194) != 0) {
                    for (i = 0; i < *(uint32_t *)(sn + 0x194); i++) {
                        WtGobj *w = ((WtGobj **)(sn + 0x7c))[i];

                        if (gameObjectsInfo[w->id * 76 + 42] == 41)
                            stop = 1;
                        else
                            /* FORCED (publisher r8): re-reads the list entry instead of w; 'w->id' does not match */
                            DamageGOBJ(gobj->id, gobj->id, ((WtGobj **)(sn + 0x7c))[i]->id, WtDmg(gWeaponInfo[23].near_damage), 16);
                    }
                }
            } else {                int16_t tid = *(int16_t *)gobj->target;

                if (tid >= 0 && *(int16_t *)(gobj->target + 0x3e) > 0 && gTaserGobjID == -1) {
                    WtGobj *hit = gGobjArray[tid];

                    if ((uint32_t)(hit->state - 1) < 2 && hit->health[4] > 0 && !WtBit(hit->bits, 10)
                        && !(hit->npc && (*hit->npc & 1))) {
                        if (WtFriendly(hit))
                            DamageShowFlakJacketMsg(hit->id);
                        else if (hit->health[4] != 0x7fff)
                            target = hit;
                    }
                }
                if (target) {
                    ParticleTaserSetTarget(target, -1);
                    gTaserGobjID = target->id;
                    ParticleTaser(gobj, gobj->target + 0x4c);
                } else if (*(uint32_t *)gobj->target & 0x20000) {
                    ParticleTaser(gobj, gobj->target + 0x4c);
                } else {
                    ParticleTaser(gobj, gobj->target + 0x5c);
                }
                if (*(int16_t *)(gobj->target + 0x44) >= 0) {
                    if (gameObjectsInfo[*(int16_t *)(gobj->target + 0x44) * 76 + 42] == 41)
                        stop = 1;
                    else
                        DamageGOBJ(gobj->id, gobj->id, *(int16_t *)(gobj->target + 0x44), WtDmg(gWeaponInfo[23].near_damage), 16);
                }
            }
            SysPlaySong(1, 17, gobj, 0);
        } else if (particleTaserState == 2) {
            WtGobj *hit;

            if (gTaserGobjID == -1) {
                stop = 1;
                goto done;
            }
            hit = gGobjArray[gTaserGobjID];
            if (!hit->npc || !(*hit->npc & 0x80)) {
                stop = 1;
                goto done;
            }
            if (D_80121E84 == -1) {
                if (hit->health[4] > 0) {
                    WtVec pos;

                    CASRequestAction(gTaserGobjID, 0x51);
                    pos = *hit->move;
                    NPCSoundGobj(1, gobj->id, &pos, 0xc80);
                    D_80121E84 = 0;
                    if (hit->npc && (hit->npc[1] & 0x10000))
                        D_80121E84 = 30;
                }
            } else {
                if (!((WtPl *)gobj->player)->sniper) {
                    WtVec from, to, dir, out, ofs, rot;
                    int32_t dist;
                    WtGobj *vic;
                    uint8_t close;
                    uint8_t *cam;

                    rot = D_8010D48C;
                    vic = gGobjArray[gTaserGobjID];
                    close = 0;

                    if (((uint8_t *)vic->bits)[12] == 2 || WtBit(vic->bits, 20))
                        close = 1;
                    cam = *(uint8_t **)(gobj->player + 0xf8);
                    from = *gobj->move;
                    to = *vic->move;
                    EGSGeometryINT_GetXZDistancePoint2Point(&from, &to, &dist);
                    dir.x = from.x - to.x;
                    dir.y = from.y - to.y;
                    dir.z = from.z - to.z;
                    GTEMath_VectorNormal(&dir, &dir);
                    EGSGeometry_VectorRotateYXZ(&dir, &rot, &out);
                    ofs.x = EGSMathFIXMul(out.x, WtK(dist));
                    ofs.y = EGSMathFIXMul(out.y, WtK(dist));
                    ofs.z = EGSMathFIXMul(out.z, WtK(dist));
                    EGSGeometryINT_GetDistancePointToPoint(&from, &to, &dist);
                    ofs.x += from.x;
                    ofs.y += from.y;
                    ofs.z += from.z;
                    ofs.y += 0xa0;
                    if (!WtBit(vic->bits, 0x22) && *(int32_t *)(cam + 0x134) != 13 && *(int32_t *)(cam + 0x134) != 7) {
                        if (gSysInfo.mode == 7 || (gSysInfo.mode == 0 && dist >= 2400)) {
                            JoystickSetCamtrollerModeInteraction(gobj, 1, vic, &ofs, camArg, 1);
                        } else if ((dist < 0x141 && (rand() & 1)) || (dist < 0x1e1 && close)) {
                            JoystickSetCamtrollerModeInteraction(gobj, 1, gobj, &ofs, camArg, 1);
                        } else {
                            JoystickSetCamtrollerModeTaser(gobj, 1, vic, 1);
                            if (dist < 0x141 || close) {
                                *(int32_t *)(cam + 0xb0) = 0x9c;
                                cam[0xd4] = 1;
                                CameraSetTarget(*(uint8_t **)(cam + 0xa4) + 0x798, cam + 0xa8);
                            }
                        }
                        sf_camera_fade_flag_801223A0 = 1;
                        gCameraArray[0].flags |= 0x40;
                    }
                }
                if (++D_80121E84 == 31) {
                    NPCPutFireOnNPCShow(gTaserGobjID);
                    NPCSoundGobj(1, gTaserGobjID, 0, 0x3e80);
                }
                if (D_80121E80 == -1)
                    D_80121E80 = SysPlaySong(1, 0x30, gGobjArray[gTaserGobjID], 0);
                AnimateGobjElectrocute(gGobjArray[gTaserGobjID]);
                if (!*(int32_t *)(sn + 4)) {
                    if (*(int16_t *)(gobj->target + 0x40) == gTaserGobjID && !(*(uint32_t *)gobj->target & 0x20000))
                        stop = 1;
                } else {
                    int32_t id2;

                    SniperGetTarget(gobj, &id2);
                    if (id2 >= 0 && id2 != gTaserGobjID)
                        stop = 1;
                }
            }
        }
    done:
        if (D_80122474)
            JoystickDirInputDeactivate(gobj, -1, 0);
    } else {
        D_80122474 = 1;
        stop = 1;
    }
    if (stop) {
        if (particleTaserState) {
            if (!((WtPl *)gobj->player)->sniper) {
                int32_t m = *(int32_t *)(*(uint8_t **)(gobj->player + 0xf8) + 0x134);
                uint8_t behind = 0;

                if (m == 13 || m == 7)
                    behind = 1;
                JoystickSetCamtrollerModeInteraction(gobj, 0, gobj, 0, camArg, 1);
                JoystickSetCamtrollerModeTaser(gobj, 0, 0, 1);
                sf_camera_fade_flag_801223A0 = 0;
                if (behind)
                    JoystickCameraRequestGetBehind(gobj);
                gCameraArray[0].flags &= ~0x40;
            }
            ParticleTaserRetract();
            if (gTaserGobjID != -1) {
                if (gGobjArray[gTaserGobjID]->health[4] > 0) {
                    if (D_80121E84 >= 30)
                        DamageGOBJ(gobj->id, gobj->id, gTaserGobjID, 0x7fff, 0x52);
                    else
                        CASRequestAction(gTaserGobjID, 0x53);
                }
                gTaserGobjID = -1;
            }
            JoystickDirInputDeactivate(gobj, 0, 0);
            D_80121E84 = -1;
        }
        if (D_80121E80 != -1) {
            SysStopSong(1, D_80121E80);
            D_80121E80 = -1;
        }
    }
}
/* SF3 unit: weapon_get_save_info | WeaponGetSaveInfo */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_weapon_get_save_info.c; names from the SF2 SYPHON.MAP. */

int WeaponGetSaveInfo(struct wsave { int16_t x; int16_t y; int16_t z; int16_t id; } *out)
{
    struct frame { int pad[5]; int x; int y; int z; int pad2; };
    extern uint32_t mWeaponUsed[30];
    extern struct frame mWeaponFramePool[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern void WeaponDrop(uint32_t, int);
    int i;

    for (i = 0; i < 30; i++) {
        uint32_t w = mWeaponUsed[i];
        if ((w & 0x80000000) && w != (uint32_t)-1 && *(short *)(*(uint8_t **)(w + 24) + 8) <= 0) {
            WeaponDrop(w, 1);
        }
    }
    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];
        uint32_t used = mWeaponUsed[i];
        if (!(used & 0x80000000)) {
            struct frame *f = &mWeaponFramePool[i];
            out[i].x = f->x;
            out[i].y = f->y;
            out[i].z = f->z;
            out[i].id = anim[22] | ((used & 0xff) << 8);
        } else {
            out[i].id = 0;
        }
    }
    return 1;
}

/* SF3 unit: weapon_restore_save_info | WeaponRestoreSaveInfo */
#include "sf3/recovered.h"

/* WeaponRestoreSaveInfo: SYPHON.MAP name (SF2 0x80063238). Restores the 30 weapon pickups from the save records written
 * by WeaponGetSaveInfo: position, anim id, owner slot; re-randomises a pickup frame whose matrix is not upright and
 * reloads the pickup's weapon data (gWeaponInfo entries are 36 bytes in SF3). Shape from SF1 main-a (SIPHON.MAP
 * WeaponRestoreSaveInfo). mWeaponPickupDefaultData is a guess name. */
int32_t WeaponRestoreSaveInfo(int16_t *data_words)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; uint8_t opaque_20[4]; } SfPickupFrame;
    typedef struct { int16_t x, y, z; int16_t id; } SfWeaponSaveEntry;
    SfWeaponSaveEntry *data = (SfWeaponSaveEntry *)data_words;
    extern uint32_t mWeaponUsed[30];
    extern uint8_t mWeaponFramePool[30 * 36];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t gWeaponInfo[];
    extern int32_t mWeaponPickupDefaultData;
    extern int rand(void);
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *out);
    int32_t i;
    for (i = 0; i < 30; i++) {
        uint8_t *info = mWeaponAnimPool[i];
        if (data[i].id != 0) {
            SfPickupFrame *frame = &((SfPickupFrame *)mWeaponFramePool)[i];
            uint32_t kind;
            SfPickupFrame *matrix;
            frame->t[0] = data[i].x;
            frame->t[1] = data[i].y;
            frame->t[2] = data[i].z;
            *(int16_t *)(info + 22) = *(uint8_t *)&data[i].id;
            mWeaponUsed[i] = (uint32_t)(data[i].id >> 8);
            matrix = frame;
            if (matrix->m[1][0] != 1 && matrix->m[1][0] != -1) {
                int32_t a[3];
                int32_t b[3];
                a[0] = 0;
                b[0] = (rand() & 1) ? 4096 : -4096;
                b[2] = 0;
                b[1] = 0;
                matrix->m[1][0] = (int16_t)b[0];
                matrix->m[1][1] = (int16_t)b[1];
                matrix->m[1][2] = (int16_t)b[2];
                for (;;) {
                    a[1] = rand() << 1;
                    if (a[1] != 0)
                        break;
                    a[2] = rand() << 1;
                    if (a[2] != 0)
                        break;
                }
                GTEMath_VectorNormal((const uint32_t *)a, (uint32_t *)a);
                OuterProduct12(a, b, b);
                matrix->m[0][0] = (int16_t)a[0];
                matrix->m[0][1] = (int16_t)a[1];
                matrix->m[0][2] = (int16_t)a[2];
                matrix->m[2][0] = (int16_t)b[0];
                matrix->m[2][1] = (int16_t)b[1];
                matrix->m[2][2] = (int16_t)b[2];
            }
            kind = (uint16_t)data[i].id & 0x3f;
            if (kind != 0)
                *(int32_t *)(info + 16) = *(int32_t *)(gWeaponInfo + kind * 36 + 4);
            else
                *(int32_t *)(info + 16) = mWeaponPickupDefaultData;
        } else {
            *(int32_t *)(info + 12) = 0;
            mWeaponUsed[i] = 0xFFFFFFFF;
        }
    }
    return 1;
}
/* SF3 unit: weapon_make_rounds_string | WeaponMakeRoundsString */
#include "sf3/recovered.h"

/* WeaponMakeRoundsString: SF2 SYPHON.MAP name by position (SF2 0x8006353C, same 300 bytes). Formats a weapon's ammo as
 * text: the clip count (record at player weapon block +60 + 4 * weapon, +10, capped at 99) as two digits, then '/' and the
 * reserve (+8, three digits from 100) when there is any; empty when the weapon has no ammo display (gWeaponInfo +13).
 * The else-branch 'p = s + 3' keeps CSE from carrying the /10 constant past the hundreds block, as in retail. */
void WeaponMakeRoundsString(uint8_t *info, int32_t w, char *s)
{
    extern uint8_t gWeaponInfo[];
    uint16_t *slot = (uint16_t *)(*(uint8_t **)(info + 32) + 60);
    int32_t total;
    int32_t clip;
    char *p;

    slot += w * 2;
    total = slot[4];
    clip = slot[5];

    if (gWeaponInfo[w * 36 + 13] == 0) {
        s[0] = 0;
        return;
    }
    if (clip >= 100)
        clip = 99;
    s[0] = clip / 10 + '0';
    s[1] = clip % 10 + '0';
    if (total > 0) {
        s[2] = '/';
        if (total >= 100) {
            p = s + 4;
            s[3] = total / 100 + '0';
            total %= 100;
        } else {
            p = s + 3;
        }
        p[0] = total / 10 + '0';
        p[1] = total % 10 + '0';
        p[2] = 0;
    } else {
        s[2] = 0;
    }
}

/* SF3 unit: weapon_get_player_fire_rate | WeaponGetPlayerFireRate */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_get_player_fire_rate.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponGetPlayerFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 2 ? 1 : weapon].word[6] >> 26) & 0x1f;
}

/* SF3 unit: weapon_get_fire_rate | WeaponGetFireRate */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_weapon_get_fire_rate.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int WeaponGetFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 1 ? 2 : weapon].word[6] >> 26) & 0x1f;
}

