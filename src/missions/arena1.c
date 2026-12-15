/* SF3 unit: fog_arena1_reset_state | SF3FOG_Arena1ResetState */
#include "sf3/mission_names.h"
#include "sf3/recovered.h"
#include "arena_player.inc"

#ifdef SF_PS1_MATCHING
#define mRandXAFlags sf3_fog_arena1_word_1188
#define mDeadGobj sf3_fog_arena1_word_118C
#endif
extern uint32_t mRandXAFlags;
extern SfAddress mDeadGobj;
extern int32_t mLastSpawnID;
extern void SysSoundSetExciteConstant(uint32_t value);

void Arena1Init(int32_t mode)
{
    (void)mode;
    mRandXAFlags = 0;
    mDeadGobj = 0;
    mLastSpawnID = -1;
    SysSoundSetExciteConstant(100);
}


/* SF3 unit: fog_arena1_play_cue | SF3FOG_Arena1PlayPlayerCue */
#ifdef SF_PS1_MATCHING
#define mRandXAFlags                             arenaCuesPlayed
#endif
#include "sf3/mission_names.h"
#include <stdint.h>

typedef struct { uint8_t selection; uint8_t reserved[67]; } ArenaSelection;
typedef struct { int32_t firstCue, cueCount; } ArenaCueGroup;

extern void *arenaPlayer[], *arenaPlayer2[];
extern ArenaSelection arenaSelection[];
extern ArenaCueGroup arenaCueGroups[];
extern uint32_t mRandXAFlags;

extern int32_t rand(void);
extern void SysPlayXA(int32_t id, uint8_t *actor, int32_t priority, int32_t unused, int32_t volume);

void MultiPlayerTrashTalk(void *player, int32_t unusedCue)
{
    int32_t side, cue, i, probes;
    int32_t first, limit, bank;
    uint8_t selection;

    if (player == arenaPlayer[0])
        goto first_player;
    side = -1;
    if (player != arenaPlayer2[0])
        goto choose;
    side = 1;
    goto choose;
first_player:
    side = 0;

choose:
    selection = arenaSelection[side].selection;
    limit = arenaCueGroups[selection].cueCount - 1;
    first = arenaCueGroups[selection].firstCue;
    bank = (side == 0) * 16;
    probes = 0;
    if (first == -1 || rand() % 100 < 35)
        return;

    cue = rand() % limit;
    if (mRandXAFlags & (1u << (cue + bank))) {
        uint32_t cueBit = 1;
        int32_t next = cue + 1;
        do {
            cue = next;
            if (cue > limit)
                cue = 0;
            if (probes++ >= limit) {
                for (i = 0; i < limit; ++i)
                    mRandXAFlags &= ~(cueBit << (i + bank));
                probes = 0;
                cue = 0;
            }
            if (!(mRandXAFlags & (cueBit << (cue + bank))))
                break;
            next = cue + 1;
        } while (1);
    }
    mRandXAFlags |= 1u << (cue + bank);
    SysPlayXA(first + cue, 0, 0, 0, 80);
}

/* SF3 unit: fog_arena1_choose_spawn | SF3FOG_Arena1ChooseSpawn */
#include "sf3/mission_names.h"
#include <stdint.h>
#include "arena_player.inc"

typedef struct {
    uint8_t reserved[42];
    uint8_t category;
    uint8_t gap[5];
    int32_t owner;
    uint8_t tail[24];
} ArenaSpawnObject;

typedef struct { int32_t word[4]; } ArenaPoint;
typedef struct { uint8_t reserved[12]; ArenaPoint *position; } ArenaActorPosition;

extern int32_t gLevelGameObjCount;
extern uint8_t *gameObjectsInfo;
extern int32_t mLastSpawnID;
extern void ObjectIDGetPosition(int16_t id, int32_t *position);
extern int32_t EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *distance);
extern void ObjectTeleportPlayer(uint8_t *actor, int32_t id, int32_t sector, uint8_t zoom);

#ifdef SF_PS1_MATCHING
#define ARENA_REG(reg) __asm__(reg)
#define KEEP_ARENA_VALUE(value) __asm__("" : "=r"(value) : "0"(value))
#else
#define ARENA_REG(reg)
#define KEEP_ARENA_VALUE(value) ((void)(value))
#endif

void MultiPlayerFindSpawnPoint(uint8_t *player, const void *otherPlayer, int32_t unusedFirstPlayer)
{
    const ArenaActorPosition *opponent = otherPlayer;
    int32_t candidates[20];
    ArenaPoint origin, position;
    /* The distance output begins at sp+0x80. Saved registers begin at sp+0x98. */
    struct { int32_t distance; uint8_t unused[20]; } result;
    int32_t count = 0, index = 0;
    int32_t total, bestScore, excess, score, distance;
    register int32_t chosen ARENA_REG("$18");
    ArenaSpawnObject *info;
    int32_t *write, *read;

    origin = *opponent->position;
    total = gLevelGameObjCount;
    if (total > 0) {
        register int32_t spawnCategory ARENA_REG("$9") = 91;
        int32_t unowned = -1;
        register int32_t limit ARENA_REG("$5");
        limit = total;
        info = (ArenaSpawnObject *)gameObjectsInfo;
        write = candidates;
        do {
            KEEP_ARENA_VALUE(info);
            if (info->category == 0 || (info->category == spawnCategory && info->owner == unowned)) {
                *write++ = index;
                ++count;
            }
            ++index;
            ++info;
        } while (index < limit);
    }

    bestScore = 0;
    chosen = 0;
    if (count > 0) {
        ArenaPoint *candidatePosition = &position;
        int32_t *begin = candidates;
        KEEP_ARENA_VALUE(candidatePosition);
        read = candidates;
        do {
            ObjectIDGetPosition((int16_t)*read, candidatePosition->word);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(origin.word, candidatePosition->word, &result.distance);
            distance = result.distance;
            excess = 0;
            if (distance > 1600)
                excess = distance - 1600;
#ifdef SF_PS1_MATCHING
            /* The native code computes this threshold but scores the full distance. */
            __asm__("" : : "r"(excess));
#else
            (void)excess;
#endif
            /* The previous spawn remains eligible but loses the distance bonus. */
            score = mLastSpawnID == *read ? 0 : (int32_t)((uint32_t)distance * 100u);
            score = (int32_t)((uint32_t)score + (uint32_t)result.distance);
            if (bestScore < score) {
                bestScore = score;
                chosen = *read;
            }
            KEEP_ARENA_VALUE(count);
            ++read;
        } while ((int32_t)(uintptr_t)read < 4 * count + (int32_t)(uintptr_t)begin);
    }
    ObjectTeleportPlayer(player, chosen, 666, 1);
    mLastSpawnID = chosen;
}

/* SF3 unit: fog_arena1_done | SF3FOG_Arena1Done */
#include "sf3/mission_names.h"
#include "sf3/recovered.h"

extern SfAddress sf3_fog_arena1_interfaces[2];
extern SfAddress sf3_fog_arena1_actor_0;
extern SfAddress sf3_fog_arena1_actor_1;
extern uint8_t sf3_fog_arena1_done_entry[];
extern void Arena1EndLevel(int32_t request) __asm__("GameSysEOL");

void MultiPlayerCheckInterfacesOff(void)
{
    int32_t changed = 0;
    int32_t index;
    register uint32_t done_mode;
    SfAddress *cursor;

    for (index = 0, done_mode = 12, cursor = sf3_fog_arena1_interfaces;
         index < 2; ++index, ++cursor) {
        SfAddress iface = *cursor;
        if (*(const uint32_t *)(uintptr_t)(iface + 104) != done_mode) {
            ++changed;
            InterfaceSetMode(iface, 12);
            InterfaceSetDoneCallback(iface, (SfAddress)(uintptr_t)sf3_fog_arena1_done_entry);
        }
    }

    if (changed == 0) {
        SfAddress work = *(const SfAddress *)(uintptr_t)(sf3_fog_arena1_actor_0 + 32);
        SfAddress node = *(const SfAddress *)(uintptr_t)(work + 244);
        *(uint8_t *)(uintptr_t)(node + 20) = 0;
        work = *(const SfAddress *)(uintptr_t)(sf3_fog_arena1_actor_1 + 32);
        node = *(const SfAddress *)(uintptr_t)(work + 244);
        *(uint8_t *)(uintptr_t)(node + 20) = 0;
        Arena1EndLevel(0);
    }
}

/* SF3 unit: fog_arena1_setup_object_518 | SF3FOG_Arena1SetupObject_518 */
#include "sf3/recovered.h"
#include "arena_player.inc"

extern void arenaSetReferenceAnim(void *camera, void *animation);

/* MultiPlayerDoDeath queues this callback separately from the loadout reset. */
void MultiPlayerResetHitpoints(uint8_t *object)
{
    ArenaPlayer *player = (ArenaPlayer *)object;
    player->vitals->armor = 600;
    player->vitals->health = 150;
    player->vitals->half0E = 0;
    *player->flags |= 0x10000;
    arenaSetReferenceAnim(*player->info->camera, player->animation);
}

/* SF3 unit: fog_arena1_reset_object_58c | SF3FOG_Arena1ResetObject_58C */
#include "sf3/recovered.h"
#include "arena_player.inc"

extern ArenaPlayer *sf3_fog_arena1_actor_slot;
extern ArenaPlayer *sf3_fog_arena1_second_actor_slot;
extern void arenaAllowSliding(ArenaPlayer *player, int32_t enabled);

void MovementGobjResetPeek(ArenaPlayer *player)
{
    uint8_t *view;
    if (player == 0) {
        return;
    }
    view = player->view;
    if (view != 0 && *(int32_t *)(view + 0x160) != 0) {
        arenaAllowSliding(player, 1);
    }
    if (player == sf3_fog_arena1_actor_slot || player == sf3_fog_arena1_second_actor_slot) {
        ArenaPlayerInfo *info = player->info;
        info->resetSlots[0] = -1;
        info->resetSlots[1] = -1;
        info->resetSlots[2] = -1;
    }
}

/* SF3 unit: fog_arena1_clear_interaction | SF3FOG_Arena1ClearInteraction */
#include "sf3/recovered.h"

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} ArenaActor;

typedef struct {
    int32_t count;
    int16_t reserved[16];
    int16_t hotboxes[16];
    int16_t lookup[16];
} ArenaHotboxes;

extern ArenaActor *arenaPlayer[], *arenaPlayer2[];
extern uint8_t arenaMultiplayer[];
extern ArenaHotboxes arenaPlayerHotboxes[], arenaOtherHotboxes[];
extern uint32_t arenaPlayerText[], arenaOtherText[];

extern void HotboxIDMatchToObjectID(int32_t, int16_t *);
extern uint32_t TextIsStringShowing(uint32_t);
extern void TextRemoveString(uint32_t);

void SF3FOG_Arena1ClearInteraction(int32_t id)
{
    ArenaHotboxes *hotboxes;
    uint32_t *strings, *current;
    int32_t count, i;

    if (id == arenaPlayer[0]->id)
        goto player_hotboxes;
    if (!arenaMultiplayer[0])
        goto other_hotboxes;
    hotboxes = (ArenaHotboxes *)((uint8_t *)arenaOtherHotboxes +
                (id == arenaPlayer2[0]->id ? 0xB28 : 0));
    goto clear_hotboxes;
other_hotboxes:
    hotboxes = arenaOtherHotboxes;
    goto clear_hotboxes;
player_hotboxes:
    hotboxes = arenaPlayerHotboxes;

clear_hotboxes:
    count = hotboxes->count;
    for (i = 0; i < count; ++i) {
        HotboxIDMatchToObjectID(hotboxes->hotboxes[i], &hotboxes->lookup[i]);
        SysPostMessage(17, 5, id, hotboxes->hotboxes[i], id, 0, 0, 0);
    }
    hotboxes->count = 0;

    if (id == arenaPlayer[0]->id)
        goto player_text;
    if (!arenaMultiplayer[0])
        goto other_text;
    strings = arenaOtherText + (id == arenaPlayer2[0]->id ? 0xB28 / sizeof(*strings) : 0);
    goto clear_text;
other_text:
    strings = arenaOtherText;
    goto clear_text;
player_text:
    strings = arenaPlayerText;

clear_text:
    for (i = 0, current = strings; i < 41; ++i, ++current) {
        if (TextIsStringShowing(*current))
            TextRemoveString(*current);
    }
}

/* SF3 unit: fog_arena1_player_death | MultiPlayerDoDeath */
#ifdef SF_PS1_MATCHING
#define mDeadGobj                                arena_result_owner
#endif
#include "sf3/mission_names.h"
#include "sf3/main_names.h"
/* Ported from the MIT SF2 MultiPlayerDoDeath at 4ea7526c.
 * ARENA1 registers this callback when a player dies. SF3 also removes the
 * actor from active hotboxes before restoring the multiplayer loadout. */
#include "sf3/recovered.h"
#include "arena_player.inc"

#ifdef SF_PS1_MATCHING
#define ARENA_REGISTER(name) __asm__(name)
#else
#define ARENA_REGISTER(name)
#endif

extern int sprintf(char *, const char *, ...);
extern void CobjForceExitFromHotboxesInActiveSectors(uint8_t *);
extern void SF3FOG_Arena1ClearInteraction(int32_t);

void MultiPlayerDoDeath(void)
{
#define INFO(a) (*(uint8_t **)((a) + 32))
#define STATS(a) (*(int32_t **)(INFO(a) + 0x564))
#define CONTROLS(a) (*(uint8_t **)(INFO(a) + 244))
#define CAMERA(a) (*(uint8_t **)(INFO(a) + 248))
#define UI(a) (*(uint32_t *)(INFO(a) + 240))
#define ID(a) (*(int16_t *)((a) + 2))
    extern uint8_t *mDeadGobj, *sf_gPlayer2Info;
    extern uint8_t *sf_mp_interface_801177dc, *gLevData2;
    typedef struct { uint32_t flags, pad[7], wins, pad2[8]; } Opt;
    typedef struct { uint8_t *actor; uint8_t pad[0x560]; int32_t *stats; uint8_t tail[44]; } Slot;
    typedef struct { uint8_t base, pad, count, mode, rest[32]; } Ammo;
    extern Ammo gWeaponPickupAmmo[];
    extern Opt gGameOptionFlags[];
    extern Slot gPlayerInfo[];
    extern uint8_t arenaWinLimit;
    extern const char arenaScoreFormat[];
    extern uint32_t TextReplaceString(uint32_t, char *);
    extern void MultiPlayerCheckInterfacesOff(void);
    extern void CASReset(int32_t);
    extern void MultiPlayerResetHitpoints(uint8_t *);
    extern void GameCameraResetModeToDefault(uint8_t *, int32_t);
    extern void JoystickInfoReset(int32_t);
    extern void WeaponDrop(uint8_t *, int32_t);
    extern void WeaponSetAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponAdd(uint8_t *, int32_t, int32_t);
    extern void PlayerCASInit(uint8_t *, int32_t);
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void InterfaceWeaponChange(uint32_t);
    extern void MultiPlayerFindSpawnPoint(uint8_t *, const void *, int32_t);
    extern void MultiPlayerTrashTalk(void *, int32_t);
    extern void PlayerMakeFemale(uint8_t *);
    extern void MovementGobjResetPeek(ArenaPlayer *);
    uint8_t *actor, *other, *scoreboard;
    register uint8_t *inventory ARENA_REGISTER("$17");
    int scoreIndex;
    int first, elapsed, i, id, weapon;
    char score[32];

    if (!mDeadGobj)
        return;
    {
        uint8_t *one = gPlayerInfo[0].actor;
        actor = mDeadGobj;
#ifdef SF_PS1_MATCHING
        __asm__ ("" : "=r"(one) : "0"(one), "r"(actor));
#endif
        other = one;
    }
    first = actor == other;
    if (first)
        other = sf_gPlayer2Info;
    {
        register int mask ARENA_REGISTER("$4") = ~256;
        uint8_t *aInfo = INFO(actor);
        uint8_t *bInfo = INFO(other);
        register uint8_t *board ARENA_REGISTER("$7") = sf_mp_interface_801177dc;
        int start;
        /* Capture both player records before reading the timer. */
#ifdef SF_PS1_MATCHING
        __asm__ ("" : : "r"(aInfo), "r"(bInfo));
#endif
        start = (*(int32_t **)(aInfo + 0x564))[4];
        elapsed = *gSystemTick - start;
        (*(int32_t **)(bInfo + 0x564))[5]++;
        gGameOptionFlags[!first].flags &= mask;
#ifdef SF_PS1_MATCHING
        __asm__ ("" : "=r"(board) : "0"(board));
#endif
        scoreboard = board;
    }
    if (elapsed && (!STATS(actor)[3] || elapsed < STATS(actor)[3]))
        STATS(actor)[3] = elapsed;
    STATS(actor)[4] = *gSystemTick;
    for (scoreIndex = 0; scoreIndex < 2; scoreIndex++) {
        int32_t value = gPlayerInfo[scoreIndex].stats[5];

        if (value > 999)
            value = 999;
        sprintf(score, arenaScoreFormat, value);
        ((uint32_t *)(scoreboard + 0x2d8))[scoreIndex] =
            TextReplaceString(((uint32_t *)(scoreboard + 0x2d8))[scoreIndex], score);
#ifdef SF_PS1_MATCHING
        __asm__ volatile ("" : : : "memory");
#endif
        if (arenaWinLimit && value >= arenaWinLimit) {
            ++gGameOptionFlags[scoreIndex].wins;
            CONTROLS(other)[20] = 1;
            InterfaceSetMode(UI(other), 12);
            InterfaceSetDoneCallback(UI(other), (SfAddress)(uintptr_t)MultiPlayerCheckInterfacesOff);
            mDeadGobj = 0;
            return;
        }
    }
    CASReset(ID(actor));
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)MultiPlayerResetHitpoints, 20, (uint32_t)(uintptr_t)actor);
    EGSCameraSetReferenceAnim(*(uint8_t **)CAMERA(actor), *(uint8_t **)(actor + 8));
    CONTROLS(actor)[21] = 0;
    CONTROLS(other)[21] = 0;
    GameCameraResetModeToDefault(CAMERA(actor), 1);
    if (actor != gPlayerInfo[0].actor)
        id = actor == sf_gPlayer2Info ? 1 : -1;
    else
        id = 0;
    JoystickInfoReset(id);
    CobjForceExitFromHotboxesInActiveSectors(actor);
    SF3FOG_Arena1ClearInteraction(ID(actor));
    inventory = INFO(actor) + 60;
    {
        int equipped = *(int32_t *)(INFO(actor) + 228);
        if (equipped != 30 && *(uint16_t *)((uintptr_t)inventory + (equipped << 2) + 10))
            WeaponDrop(actor, 1);
    }
    *(uint32_t *)inventory = 0;
    *(uint32_t *)(inventory + 4) = 0;
    for (i = 0; i < 40; i++)
        WeaponSetAmmo(actor, i, 0);
    {
        int j;
        if (gLevData2[21]) {
            for (j = 0; *(gLevData2 + j + 21) && j < 10; j += 2) {
                int amount, units;
                weapon = *(gLevData2 + j + 21);
                units = *(gLevData2 + j + 22);
                if (gWeaponPickupAmmo[weapon].mode & 7)
                    amount = gWeaponPickupAmmo[weapon].base * units;
                else
                    amount = gWeaponPickupAmmo[weapon].count * units;
                WeaponAdd(actor, weapon, amount);
            }
        }
    }
    weapon = gLevData2[21];
    PlayerCASInit(actor, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(actor, weapon, 1);
    WeaponReplace(actor);
    InterfaceWeaponChange(UI(actor));
    /* Retail passes these additional arguments to both helpers. */
    MultiPlayerFindSpawnPoint(actor, other, first);
    MultiPlayerTrashTalk(other, 5);
    InterfaceSetMode(UI(actor), 1);
    CONTROLS(actor)[20] = 0;
    mDeadGobj = 0;
    PlayerMakeFemale(actor);
    MovementGobjResetPeek((ArenaPlayer *)actor);
#undef INFO
#undef STATS
#undef CONTROLS
#undef CAMERA
#undef UI
#undef ID
}

/* SF3 unit: fog_arena1_claim_result | SF3FOG_Arena1ClaimResult */
#ifdef SF_PS1_MATCHING
#define mDeadGobj                                arena_result_owner
#endif
#include "sf3/mission_names.h"
#include "sf3/recovered.h"

typedef struct {
    uint8_t pad00[20];
    uint8_t active;
} ArenaResultStatus;

typedef struct {
    uint8_t pad00[0xf0];
    SfAddress interface;
    ArenaResultStatus *status;
} ArenaPlayerView;

typedef struct {
    uint8_t pad00[0x20];
    ArenaPlayerView *player;
} ArenaObjectView;

extern ArenaObjectView *mDeadGobj;
extern uint8_t arena_result_done[];

uint8_t MultiPlayerHandleDeath(ArenaObjectView *object)
{
    ArenaObjectView *owner = mDeadGobj;
    uint8_t result;

    if (!owner) {
        object->player->status->active = 1;
        InterfaceSetMode(object->player->interface, 12);
        InterfaceSetDoneCallback(object->player->interface, (SfAddress)(uintptr_t)arena_result_done);
        mDeadGobj = object;
        result = 1;
    } else {
        result = owner == object;
    }
    return result;
}

/* SF3 unit: fog_arena1_damage_radius | MultiPlayerDamageRadius */
#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } ArenaVector;
typedef struct { uint8_t opaque[20]; int32_t x, y, z; } ArenaTransform;
typedef struct { uint8_t opaque[12]; ArenaTransform *transform; } ArenaModel;

typedef struct {
    uint8_t opaque00[2];
    int16_t id;
    uint8_t opaque04[4];
    ArenaModel *model;
    uint8_t opaque0c[12];
    int16_t *health;
    uint8_t opaque1c[8];
    uint32_t flags;
} ArenaObject;

typedef struct { ArenaObject *actor; uint8_t opaque[1424]; } ArenaPlayer;

typedef struct {
    uint32_t flags, distance, kind;
    uint8_t opaque0c[60];
    uint16_t *owner;
} ArenaHit;

typedef struct {
    ArenaVector *from, *to;
    int32_t fromID, toID;
    uint8_t opaque10[12];
    uint8_t *clear;
    void *point, *normal, *info, *window, *windowInfo;
} ArenaRequest;

extern ArenaObject **gGobjArray;
extern ArenaVector arenaDamageOrigin;
extern ArenaPlayer gPlayerInfo[];
extern ArenaHit *losHitsSorted[];
extern uint32_t losSortedCount;
extern int16_t losMaxDistance;
extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *, const int32_t *, int32_t *);
extern int32_t _LOSPoint2Point(void *);
extern void DamageGOBJ(int16_t, int16_t, int16_t, int16_t, int16_t);

/* ARENA1 +0xD30. DamageExplosion selects this routine in multiplayer.
 * The actor transform uses the opposite Y axis to the distance and LOS routines. */
void MultiPlayerDamageRadius(int16_t owner, int32_t *position, int32_t damage,
                             int32_t inner, int32_t outer, int32_t type, int32_t flags)
{
    ArenaVector origin, point;
    int32_t distance[2];
    ArenaRequest request;
    uint8_t clear[8];
    int i;
    ArenaObject *source = gGobjArray[owner];

    if (!position) {
        ArenaTransform *transform = source->model->transform;
        origin.x = transform->x;
        origin.y = transform->y;
        origin.z = transform->z;
        origin.y = -origin.y;
    } else {
        origin = *(ArenaVector *)position;
    }
    arenaDamageOrigin.x = origin.x;
    arenaDamageOrigin.y = origin.y;
    arenaDamageOrigin.z = origin.z;

    for (i = 0; i < 2; ++i) {
        ArenaObject *player = gPlayerInfo[i].actor;
        uint8_t blocked;
        uint32_t j;

        if (player->health[4] <= 0)
            continue;
        {
            ArenaTransform *transform = player->model->transform;
            point.x = transform->x;
            point.y = transform->y;
            point.z = transform->z;
            point.y = -point.y;
        }
        EGSGeometry_GetFuzzyDistancePoint2Point(&point.x, &origin.x, distance);
        if (distance[0] <= 0)
            distance[0] = 1;
        if (distance[0] > outer)
            continue;

        blocked = 0;
        clear[0] = 0;
        request.from = &point;
        request.to = &origin;
        request.fromID = 0;
        request.toID = 0;
        request.clear = clear;
        request.point = 0;
        request.normal = 0;
        request.info = 0;
        request.window = 0;
        request.windowInfo = 0;
        _LOSPoint2Point(&request);

        for (j = 0; j < losSortedCount; ++j) {
            ArenaHit *hit = losHitsSorted[j];
            int32_t id;

            if (hit->distance > (uint32_t)losMaxDistance)
                break;
            if (!hit->kind) {
                blocked = 1;
                break;
            }
            id = hit && hit->kind - 1 < 2 ? hit->owner[10] & 0x3ff : -1;
            if (id != -1) {
                uint32_t material = gGobjArray[id]->flags & 0xff0010;
#ifdef SF_PS1_MATCHING
                __asm__("" : "=r"(material) : "0"(material));
#endif
                if (material == 0x80000) {
                    blocked = 1;
                    break;
                }
            }
        }
        if (!blocked) {
            if (distance[0] <= inner) {
                DamageGOBJ(-1, owner, player->id, damage, type);
            } else {
                int32_t scaled = damage * (outer - distance[0]) / (outer - inner);
                int32_t amount = 1;
                if (scaled > amount)
                    amount = scaled;
                DamageGOBJ(-1, owner, player->id, amount, type);
            }
        }
    }
}

