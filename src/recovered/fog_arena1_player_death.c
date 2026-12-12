/* Ported from the MIT SF2 MultiPlayerDoDeath at 4ea7526c.
 * ARENA1 registers this callback when a player dies. SF3 also removes the
 * actor from active hotboxes before restoring the multiplayer loadout. */
#include "sf3/recovered.h"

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
    extern uint8_t *arena_result_owner, *sf_gPlayer2Info;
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
    extern void SF3FOG_Arena1Done(void);
    extern void CASReset(int32_t);
    extern void SF3FOG_Arena1SetupObject_518(uint8_t *);
    extern void GameCameraResetModeToDefault(uint8_t *, int32_t);
    extern void JoystickInfoReset(int32_t);
    extern void WeaponDrop(uint8_t *, int32_t);
    extern void WeaponSetAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponAdd(uint8_t *, int32_t, int32_t);
    extern void PlayerCASInit(uint8_t *, int32_t);
    extern void WeaponSelect(uint8_t *, int32_t, int32_t);
    extern void WeaponReplace(uint8_t *);
    extern void InterfaceWeaponChange(uint32_t);
    extern void SF3FOG_Arena1ChooseSpawn(uint8_t *, const void *, int32_t);
    extern void SF3FOG_Arena1PlayPlayerCue(void *, int32_t);
    extern void iPlayerRequestAction90(uint8_t *);
    extern void SF3FOG_Arena1ResetObject_58C(uint8_t *);
    uint8_t *actor, *other, *scoreboard;
    register uint8_t *inventory ARENA_REGISTER("$17");
    int scoreIndex;
    int first, elapsed, i, id, weapon;
    char score[32];

    if (!arena_result_owner)
        return;
    {
        uint8_t *one = gPlayerInfo[0].actor;
        actor = arena_result_owner;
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
            InterfaceSetDoneCallback(UI(other), (SfAddress)(uintptr_t)SF3FOG_Arena1Done);
            arena_result_owner = 0;
            return;
        }
    }
    CASReset(ID(actor));
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)SF3FOG_Arena1SetupObject_518, 20, (uint32_t)(uintptr_t)actor);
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
    SF3FOG_Arena1ChooseSpawn(actor, other, first);
    SF3FOG_Arena1PlayPlayerCue(other, 5);
    InterfaceSetMode(UI(actor), 1);
    CONTROLS(actor)[20] = 0;
    arena_result_owner = 0;
    iPlayerRequestAction90(actor);
    SF3FOG_Arena1ResetObject_58C(actor);
#undef INFO
#undef STATS
#undef CONTROLS
#undef CAMERA
#undef UI
#undef ID
}
