/* SF3 unit: player_cas_init | PlayerCASInit */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_player_casinit.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void PlayerCASInit(uint8_t *gobj, int mode)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern uint8_t *gCASActionData;
    extern uint8_t *gCASAnimDataList[];
    extern void CASInit(int, uint8_t *, uint8_t *, int);
    extern void CASReset(int);
    if (!*(uint8_t **)(gobj + 16))
        CASInit(*(short *)(gobj + 2), gCASActionData, gCASAnimDataList[0], 20);
    else
        CASReset(*(short *)(gobj + 2));
    (*(uint8_t **)(gobj + 16))[12] = 1;
    if (mode == 2)
        (*(uint8_t **)(gobj + 16))[13] = 3;
    else if (mode == 1 || mode == 4
             || (mode == 0 && gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj
                 && (*(int *)(*(uint8_t **)(gobj + 28) + 4) & 0x8000)))
        (*(uint8_t **)(gobj + 16))[13] = 2;
    else if (mode == 0)
        (*(uint8_t **)(gobj + 16))[13] = 1;
}

/* SF3 unit: npc_action_done_cas | NPCActionDoneCAS */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcaction_done_cas.c; names from the SF2 SYPHON.MAP. */

void NPCActionDoneCAS(short id, int action)
{
    char *npc = *(char **)(gGobjArray[id] + 0x1c);
    if (npc && (*(int *)npc & 0x80)) {
        char *info = *(char **)(npc + 8);
        if (*(int *)(info + 0x30) == action || action == 51)
            *(int *)(info + 0x30) = 0;
    }
}

/* SF3 unit: player_reset_action_records | PlayerResetActionRecords */
/* PlayerResetActionRecords: name is a GUESS (SF3-only routine between NPCActionDoneCAS and
 * PlayerCleanupBeforeNastiness; no SF2 map counterpart). Record layout and global names are guesses.
 * Built with cc1/as -G16 so the 12-byte records stay gp-relative as in retail. */
#include <stdint.h>
typedef struct { int16_t id; int16_t a; int16_t b; int16_t c; int32_t d; } PlayerActionRecord;
extern PlayerActionRecord gPlayerActionRecordA;
extern PlayerActionRecord gPlayerActionRecordB;
void PlayerResetActionRecords(void)
{
    gPlayerActionRecordA.id = -1;
    gPlayerActionRecordA.a = 0;
    gPlayerActionRecordA.b = 0;
    gPlayerActionRecordA.c = 0;
    gPlayerActionRecordA.d = 0;
    gPlayerActionRecordB.id = -1;
    gPlayerActionRecordB.a = 0;
    gPlayerActionRecordB.b = 0;
    gPlayerActionRecordB.d = 0;
}


/* SF3 unit: player_cleanup_before_nastiness | PlayerCleanupBeforeNastiness */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_player_cleanup_before_nastiness.c with SF3 field offsets/constants (216->240); names from the SF2 SYPHON.MAP. */

int PlayerCleanupBeforeNastiness(char *gobj)
{
    extern void InterfaceWeaponSelect(int, int, int);
    InterfaceWeaponSelect(*(int *)(*(char **)(gobj + 0x20) + 0xf0), 0, 0);
    return 1;
}

/* SF3 unit: i_player_request_action90 | iPlayerRequestAction90 */
#include "sf3/recovered.h"

/* iPlayerRequestAction90 (GUESS name - SF3-only helper, no SYPHON.MAP counterpart; called once from 0x8003B59C in the
 * player dispatch). Requests CAS action 90 for the player gobj when: in multiplayer the player's model record has flag
 * 0x1000 and is named "BAGLAD"; or the 0x80121B78 mode flag is set and player word 0x8012D6B4 has flag 0x1000; or, in
 * single player outside that mode, bit (level 0x8012E2C4) of bit array 0x801223FC is clear - in which case the request
 * goes to player 1's gobj. Global names are guesses. */
extern uint8_t sf_sys_alt_flag_80121B78;
extern uint32_t sf_player_flags_8012D6B4;
extern int16_t sf_level_index_8012E2C4;
extern uint32_t sf_level_bits_801223FC[];
extern char sf_str_BAGLAD_80121DDC[8];
extern int strcmp(const char *a, const char *b);
extern void CASRequestAction(int32_t id, int32_t action);
extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");

void iPlayerRequestAction90(uint8_t *gobj)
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
    if (gMultiPlayerFlag) {
        uint8_t *model = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 1380);
        if ((*(uint32_t *)(model + 8) & 0x1000) && strcmp((char *)model, sf_str_BAGLAD_80121DDC)) {
            CASRequestAction(*(int16_t *)(gobj + 2), 90);
            return;
        }
    }
    if (sf_sys_alt_flag_80121B78 && (sf_player_flags_8012D6B4 & 0x1000)) {
        CASRequestAction(*(int16_t *)(gobj + 2), 90);
        return;
    }
    if (!gMultiPlayerFlag && !BIT_ARRAY_TEST(sf_level_bits_801223FC, sf_level_index_8012E2C4) && !sf_sys_alt_flag_80121B78)
        CASRequestAction(*(int16_t *)(gPlayerInfo_gobj + 2), 90);
#undef BIT_ARRAY_TEST
}
/* SF3 unit: player_obj_dispatch | PLAYERObjDispatch */
#include <stdint.h>

/* PLAYERObjDispatch 0x8003B488 (4,360 B; jump table 0x8010CB90, 45 entries). Player object message dispatcher.
 * Name: SF2 PLAYERObjDispatch (SF2 prototype PSRM0135.10 SYPHON.MAP name; SF2 retail 0x8003A568, 4,244 B, credited in SF2
 * claude-match-main as sf2_player_obj_dispatch.c; REMAINING-US twin SF2 proto 0x80039F5C probable 0.72). Same message set and
 * jump-table shape (2 create, 9 update, 10 sniper, 12 damage, 15, 18-23/27/33/34/46 use items, 6/7 shoot -> iPlayerShoot,
 * 28, 30 death, 35/36 elevator, 38, 41/42 radio); SF3 adds messages 44/45 bodies, the D_80121DE8 resets, the
 * multiplayer player-flag bit, and shifted player-record offsets.
 * Written as SF3 C following the SF2 logic (the SF2 source is itself unforced). No register hints, asm, volatile or dummy
 * locals. FORCED: 2 constructs flagged by the publisher (round 8): the one-field PoPl view and the spelled-out modulo. PoBit is the tagged-pointer bit test (low two pointer bits add 8 per tag to the bit index) used across the game. */typedef struct PoVec { int32_t x, y, z, pad; } PoVec;
/* FORCED (publisher r8): one-field struct view of the player record, used for a single access (all other accesses are byte offsets). */
typedef struct PoPl { uint8_t pad00[0x34]; uint32_t f34; } PoPl;
typedef struct PoAnim { uint8_t pad00[12]; uint8_t *frame; } PoAnim;
typedef struct PoMsg { uint16_t id; uint16_t pad02; int32_t from; int32_t to; } PoMsg;
typedef struct PoWpn { uint32_t w0; uint8_t pad04[32]; } PoWpn;
typedef struct PoStat { uint32_t lo : 8; uint32_t on : 1; uint32_t hi : 23; uint8_t pad04[64]; } PoStat;
typedef struct PoGobj {
    uint8_t pad00[2];
    int16_t id;
    uint8_t pad04[4];
    uint8_t *anim;
    uint8_t *move;
    uint32_t *bits;
    uint8_t pad14[4];
    int16_t *health;
    uint8_t pad1c[4];
    uint8_t *player;
} PoGobj;

extern PoGobj **gGobjArray;
extern PoGobj *gPlayerInfo;
extern PoGobj *gPlayer2Info;
extern uint8_t *gameObjectsInfo;
extern PoWpn gWeaponInfo[];
extern PoStat gPlayerFlags[];
extern int32_t D_80121DE4, D_80121DE8, D_80122344, D_8012234C, D_80122350;
extern uint32_t gSystemTick;
extern int32_t gSystemState;
extern uint8_t gMultiPlayerFlag;
extern int16_t particleTaserState;
extern uint8_t D_801223DC;
extern uint8_t gNotKilledByMovingObject;
extern uint8_t *specialModel;
extern int16_t specialContact;
extern uint8_t D_8012241C;
extern uint8_t gPlayerRadioFlag;
extern PoVec D_8010CB30, D_8010CB40;

struct SfPiGobj;
extern void InitFunction_0B6E4(struct SfPiGobj *gobj, uint32_t *frame, uint8_t *move);
extern void TargetInitGobj(PoGobj *gobj, void *a, int32_t b);
extern void PlayerCASInit(PoGobj *gobj, int32_t hold);
extern void CASRequestAction(int32_t id, int32_t action);
extern void iPlayerRequestAction90(PoGobj *gobj);
extern void SysPostMessage(int32_t msg, int32_t a, int32_t from, int32_t to, int32_t b, int32_t c, int32_t d, int32_t e);
extern void SysSoundUpdate(PoGobj *gobj);
extern void SF3FOG_Arena1PlayPlayerCue(PoGobj *gobj, int32_t a);
extern uint8_t *WeaponGetAnim(PoGobj *gobj);
extern void ssModelOp(int32_t a, int32_t b);
extern void WeaponTaser(PoGobj *gobj, int32_t a);
extern void EGSDeviceControllerVibrate(int32_t a, int32_t b, int32_t c, int32_t d);
extern void AnimateGobj(PoGobj *gobj, int32_t a, int32_t b);
extern void JoystickSetCamtrollerModeTarget(PoGobj *gobj, int32_t a, int32_t b, int32_t c);
extern void SniperSetMode(PoGobj *gobj, int32_t mode);
extern void UseItemAdd(int32_t id, int32_t from, int32_t msg);
extern void UseItemRelease(int32_t id, int32_t from);
extern void iPlayerShoot(PoGobj *gobj, int32_t action);
extern void LevelGameOver(int32_t a);
extern uint8_t sub_801515F4(PoGobj *gobj);
extern int rand(void);
extern void NPCPutFireOnNPCMove(int32_t id);
extern void NPCPutFireOnNPCShow(int32_t id);
extern void DamageGOBJ(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind);
extern void InterfaceWeaponSelect(uint8_t *iface, int32_t a, int32_t b);
extern void LevelGameOverMsg(void);
extern void JoystickSetCamtrollerModeElevator(PoGobj *gobj, int32_t a, int32_t b);
extern void PlayerCleanupBeforeNastiness(PoGobj *gobj);
extern void JoystickSetCamtrollerModeRadio(PoGobj *gobj, int32_t a, int32_t b);
extern void CameraSetTarget(uint8_t *cam, uint8_t *target);
extern void InterfaceSetMode(uint8_t *iface, int32_t mode);
extern void SysSoundPlayQueuedXA(int32_t a, int32_t id);
extern void JoystickCameraRequestGetBehind(PoGobj *gobj);
extern void UseGetFirstObjIDMsgID(int32_t id, int32_t *a, int32_t *b);

static inline int32_t PoBit(uint32_t *bits, int32_t idx)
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

static inline int32_t PoNoAim(PoGobj *g)
{
    int32_t w;

    if (g == gPlayerInfo || g == gPlayer2Info)
        w = *(int32_t *)(g->player + 228);
    else
        w = *(uint16_t *)(gameObjectsInfo + g->id * 76 + 36) & 0x3f;
    return w == 0 || (uint32_t)(w - 29) < 2 || (uint8_t)gWeaponInfo[w].w0 == 0 || (uint32_t)(w - 31) < 2;
}

#define PO_HOLD(w) ((gWeaponInfo[w].w0 >> 27) & 7)
#define PO_PIDX(g) ((g) == gPlayerInfo ? 0 : ((g) == gPlayer2Info ? 1 : -1))

void PLAYERObjDispatch(PoMsg *msg)
{
    PoGobj *gobj = gGobjArray[msg->to];
    uint32_t frame = 0;
    uint8_t *move;
    uint8_t *sh;
    uint8_t *cam;
    int32_t port;

    frame = (uint32_t)(uintptr_t)((PoAnim *)gobj->anim)->frame;
    move = gobj->move;
    cam = 0;
    sh = 0;
    if (gobj->player) {
        cam = *(uint8_t **)(gobj->player + 248);
        sh = gobj->player + 60;
    }
    switch (msg->id) {
    case 2: {
        uint8_t *pl;

        InitFunction_0B6E4((struct SfPiGobj *)gobj, &frame, move);
        pl = gobj->player;
        D_80121DE4 = 0;
        D_80121DE8 = 0;
        D_80122344 = 0;
        D_8012234C = 0;
        D_80122350 = 0;
        TargetInitGobj(gobj, 0, 1);
        gobj->player[1408] = 0;
        PlayerCASInit(gobj, PO_HOLD(*(int32_t *)(pl + 228)));
        CASRequestAction(gobj->id, 2);
        iPlayerRequestAction90(gobj);
        SysPostMessage(9, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    }    case 9:
        SysSoundUpdate(gobj);
        CASRequestAction(gobj->id, 3);
        if (gMultiPlayerFlag) {
            if (gSystemTick - D_8012234C >= 901) {
                D_8012234C = gSystemTick;
                SF3FOG_Arena1PlayPlayerCue(gobj, 10);
            }
            if (*(int32_t *)(*(uint8_t **)(gobj->player + 240) + 104) == 1)
                gPlayerFlags[PO_PIDX(gobj)].on = 1;
        } else if (gobj->health[4] <= 0) {
            uint8_t *w = WeaponGetAnim(gobj);

            gobj->anim[8] &= ~8;
            if (w)
                w[8] &= ~8;
            ssModelOp(5, 0);
        }
        if (D_80121DE4) {
            if (particleTaserState)
                WeaponTaser(gobj, 0);
            D_80121DE4 = 1;
            EGSDeviceControllerVibrate(1, 0, 80, 1);
        }
        AnimateGobj(gobj, 1, 0);
        if (PoBit(gobj->bits, 20) && PoBit(gobj->bits, 1))
            gobj->anim[11] |= 1;
        else
            gobj->anim[11] &= ~1;
        if (WeaponGetAnim(gobj)) {
            if ((gobj->bits[2] & 0x100) && (PO_HOLD(*(int32_t *)(sh + 168)) != 2 || *(int32_t *)(*(uint8_t **)(gobj->player + 248) + 308) == 0))
                WeaponGetAnim(gobj)[8] |= 8;
            else
                WeaponGetAnim(gobj)[8] &= ~8;
        }
        SysPostMessage(9, 2, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 10:
        if (gobj->health[4] <= 0)
            break;
        if (PoBit(gobj->bits, 4) && !particleTaserState && gSystemState == 0 && gobj->player[536]) {
            gobj->player[1408] = 0;
            CASRequestAction(gobj->id, 13);
            if (!PoNoAim(gobj))
                CASRequestAction(gobj->id, 43);
            JoystickSetCamtrollerModeTarget(gobj, 0, 0, 0);
            SniperSetMode(gobj, 1);
        } else if (!PoBit(gobj->bits, 4) && *(int32_t *)(gobj->player + 228) != 25) {
            SniperSetMode(gobj, 0);
            CASRequestAction(gobj->id, 45);
        }
        break;
    case 28:
        if (!gMultiPlayerFlag && PoBit(gobj->bits, 25) && !PoNoAim(gobj))
            CASRequestAction(gobj->id, 43);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 27:
    case 33:
    case 34:
    case 46:
        if (msg->from != gPlayerInfo->id && !(gMultiPlayerFlag && msg->from == gPlayer2Info->id))
            UseItemAdd(gobj->id, msg->from, msg->id);
        break;
    case 23:
        UseItemRelease(gobj->id, msg->from);
        break;
    case 6:
        iPlayerShoot(gobj, 6);
        break;
    case 7:
        iPlayerShoot(gobj, 7);
        break;
    case 30:
        if (!gMultiPlayerFlag)
            LevelGameOver(-1);
        else if (!sub_801515F4(gobj))
            SysPostMessage(30, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 12: {
        int32_t rumble, ticks, shortTicks, r;

        rumble = 225;
        r = rand();
        ticks = r - r / 5 * 5; /* FORCED (publisher r8): modulo spelled out; 'r % 5' does not match */
        shortTicks = ticks + 5;
        if (gobj->health[6] < 50)
            rumble = 127;
        port = (gobj != gPlayerInfo) * 4;
        EGSDeviceControllerVibrate(0, port, 1, (uint8_t)shortTicks);
        EGSDeviceControllerVibrate(1, port, rumble, (uint8_t)(ticks + 10));
        if (msg->from != 0xFFFE && !gMultiPlayerFlag && msg->from == 666) {
            if (D_801223DC == 2) {
                NPCPutFireOnNPCMove(gobj->id);
                if (PoBit(gobj->bits, 10)) {
                    SysPostMessage(12, 4, msg->from, gobj->id, 0, 0, 0, 0);
                    if (gobj->health[3])
                        DamageGOBJ(-1, -1, gobj->id, 30, 77);
                    else
                        DamageGOBJ(-1, -1, gobj->id, 30, 17);
                } else {
                    D_801223DC = 0;
                }
            } else {
                SysPostMessage(12, 4, msg->from, gobj->id, 0, 0, 0, 0);
                if (!D_801223DC) {
                    NPCPutFireOnNPCShow(gobj->id);
                    D_801223DC = 1;
                }
                if (gNotKilledByMovingObject) {
                    if (!PoBit(gobj->bits, 10))
                        DamageGOBJ(-1, -1, gobj->id, 60, 77);
                    else
                        D_801223DC = 2;
                }
                NPCPutFireOnNPCMove(gobj->id);
            }
        }
        if (gobj->health[4] <= 0) {
            (*(uint8_t **)(gobj->player + 244))[21] = 1;
            InterfaceWeaponSelect(*(uint8_t **)(gobj->player + 240), 0, 0);
            WeaponTaser(gobj, 0);
            LevelGameOverMsg();
        }
        break;
    }    case 35:
        if (msg->from != -1 && gGobjArray[msg->from]) {
            uint8_t *anim = gGobjArray[msg->from]->anim;

            if (anim == specialModel)
                specialContact = 20;
            else
                anim[22] = 20;
        }
        if (*(int32_t *)(gobj->player + 540))
            CASRequestAction(gobj->id, 14);
        CASRequestAction(gobj->id, 6);
        JoystickSetCamtrollerModeElevator(gobj, 1, 0);
        EGSDeviceControllerVibrate(0, 0, 1, 3);
        D_80121DE4 = 1;
        D_8012241C = 1;
        break;
    case 36:
        if (msg->from != -1 && gGobjArray[msg->from]) {
            uint8_t *anim = gGobjArray[msg->from]->anim;

            if (anim == specialModel)
                specialContact = 0;
            else
                anim[22] = 0;
        }
        JoystickSetCamtrollerModeElevator(gobj, 0, 0);
        EGSDeviceControllerVibrate(1, 0, 1, 3);
        D_80121DE4 = 0;
        D_8012241C = 0;
        break;
    case 38: {
        uint8_t *pl = gobj->player;

        if (*(int32_t *)(pl + 540) || PoBit(gobj->bits, 12))
            break;
        if (((uint8_t *)gobj->bits)[12] == 4 || ((uint8_t *)gobj->bits)[12] == 10)
            break;
        if (*(int32_t *)(*(uint8_t **)(pl + 248) + 308) == 17)
            break;
        if (*(int32_t *)(*(uint8_t **)(pl + 240) + 104) != 1)
            break;
        if (particleTaserState)
            WeaponTaser(gobj, 0);
        CASRequestAction(gobj->id, 46);
        break;
    }
    case 41:
        if (D_801223DC)
            break;
        PlayerCleanupBeforeNastiness(gobj);
        if (*(int32_t *)(gobj->player + 540))
            CASRequestAction(gobj->id, 14);
        gobj->player[1408] = 0;
        JoystickSetCamtrollerModeTarget(gobj, 0, 0, 0);
        JoystickSetCamtrollerModeRadio(gobj, 1, 0);
        if (*(int32_t *)(*(uint8_t **)(gobj->player + 244) + 472) == 14) {
            PoVec a = D_8010CB30;
            PoVec b = D_8010CB40;

            *(PoVec *)(cam + 176) = a;
            *(PoVec *)(cam + 196) = b;
            cam[212] = 1;
            CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
            *(int32_t *)(cam + 176) = 288;
            cam[212] = 1;
            CameraSetTarget(*(uint8_t **)(cam + 164) + 1944, cam + 168);
            InterfaceSetMode(*(uint8_t **)(gobj->player + 240), 11);
        }
        WeaponTaser(gPlayerInfo, 0);
        SysSoundPlayQueuedXA(42, gobj->id);
        *(uint32_t *)(gobj->player + 16) |= 4;
        gPlayerRadioFlag = 1;
        ((PoPl *)gobj->player)->f34 |= 1; /* FORCED (publisher r8): PoPl view; '*(uint32_t *)(gobj->player + 0x34) |= 1' does not match */
        break;
    case 42:
        PlayerCleanupBeforeNastiness(gobj);
        if (*(int32_t *)(*(uint8_t **)(gobj->player + 248) + 308) != 17)
            InterfaceSetMode(*(uint8_t **)(gobj->player + 240), 1);
        JoystickSetCamtrollerModeRadio(gobj, 0, 1);
        JoystickCameraRequestGetBehind(gobj);
        (*(uint8_t **)(gobj->player + 244))[20] = 0;
        if (PoBit(gobj->bits, 31))
            CASRequestAction(gobj->id, 99);
        else
            CASRequestAction(gobj->id, 93);
        gPlayerRadioFlag = 0;
        break;
    case 44:
        if (!PoBit(gobj->bits, 37)) {
            CASRequestAction(gobj->id, 125);
            CASRequestAction(gobj->id, 123);
        }
        break;
    case 45:
        CASRequestAction(gobj->id, 126);
        CASRequestAction(gobj->id, 124);
        D_80121DE8 = 0;
        break;
    case 15: {
        int32_t a, b;

        UseGetFirstObjIDMsgID(gobj->id, &a, &b);
        if (a && *(int32_t *)(sh + 172))
            CASRequestAction(gobj->id, 132);
        break;
    }
    }
}
/* SF3 unit: player_land_cas_anim_cb | PlayerLandCASAnimCB */
/* SF3 MAIN 0x8003C590: ported from SF2 src/recovered/sf2_sweep_round5.c (sf_func_8003B5FC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 drops SF2's level-8 deep-footprint test (texture classes 3/0x13); the footprint flag stays 0.
 * Renamed SF2-address labels: D_8011F6B0->D_80122400, D_8011F828->D_80122578. */
#include "sf2/recovered.h"

void PlayerLandCASAnimCB(int16_t id) {
    typedef struct { int32_t w[4]; } FootPos;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern uint8_t *gLevData2;
    extern int16_t D_80122400;
    extern uint8_t D_80122578;
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void EGSDisplayRegisterFootprint(uint8_t *, uint8_t *, FootPos *);
    uint8_t *gobj;
    FootPos pos;
    uint8_t deep;
    void *face;
    int32_t cls;
    int32_t pad;

    gobj = (uint8_t *)gGobjArray[id];
    pos = *(FootPos *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x88);
    deep = 0;
    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        face = CollisionGobjGetFaceBelow(gobj);
        if (face != 0) {
            cls = CollisionAnimFaceGetTextureClass(face);
            SysPlaySong(0, ((uint8_t *)&gSysInfo)[cls + 0x68] + 2, gobj, 0);
            if (D_80122400 != -1 && (cls == 0x12 || D_80122578 == 1)) {
                SysPostMessage(0x18, 4, 1, D_80122400, 0, 0, 0, 0);
            }
        } else if (D_80122400 != -1 && D_80122578 == 1) {
            SysPostMessage(0x18, 4, 1, D_80122400, 0, 0, 0, 0);
        }
        pad = (gobj != gPlayerInfo) * 4;
        if (*(*(uint8_t **)(gobj + 0x10) + 0xC) == 6) {
            EGSDeviceControllerVibrate(0, pad, 1, 3);
        }
        EGSDeviceControllerVibrate(1, pad, 200, 3);
    } else {
        SysPlaySong(0, ((uint8_t *)&gSysInfo)[gLevData2[0x13] + 0x68] + 2, gobj, 0);
    }
    if (deep || D_80122578 == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x1C), SpriteFootFxTextureGet(0), &pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 4), SpriteFootFxTextureGet(1), &pos);
    }
}

/* SF3 unit: player_foot_cb | PlayerFootCB */
/* SF3 MAIN 0x8003C7C0: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_8003B85C) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 has no AirbasexLeafActive branch, plays footstep songs 0x16/0x17 (SF2 0x2B/0x2A) when save bit 0x24 is set, and drops SF2's level-8 deep-footprint test.
 * Renamed SF2-address labels: D_8011F6B0->D_80122400, D_8011F828->D_80122578, D_8012B094->D_8012E32C. */
#include "sf2/recovered.h"

void PlayerFootCB(int16_t idx, int32_t unused1, int32_t unused2, uint8_t right) {
    typedef struct {
        int32_t w[4];
    } SfFootPos;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern int16_t D_80122400;
    extern uint8_t D_80122578;
    extern uint8_t *gLevData2;
    extern uint8_t D_8012E32C[];
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysSoundGetSongVolPan(int32_t, int32_t, uint8_t *, int16_t *, int16_t *);
    extern void SysSoundPlaySongVolPan(int32_t, int32_t, int32_t, int32_t);
    extern void EGSDisplayRegisterFootprint(int32_t, uint8_t *, SfFootPos *);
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
    uint8_t *g;
    void *face;
    int32_t cls;
    int32_t song;
    uint8_t fx;
    int16_t vol;
    int16_t pan;
    int32_t tex;

    g = (uint8_t *)gGobjArray[idx];
    fx = 0;
    if (!(*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 2)) {
        return;
    }
    if (g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) {
        face = CollisionGobjGetFaceBelow(g);
        if (face) {
            uint8_t *bits;
            cls = CollisionAnimFaceGetTextureClass(face);
            bits = *(uint8_t **)(g + 0x10);
            if (!BFT(bits, 0x14)) {
                if (!BFT(bits, 0x24)) {
                    song = D_8012E32C[cls] + (right != 0);
                } else {
                    song = right ? 0x16 : 0x17;
                }
                SysPlaySong(0, song, g, 0);
            }
            if (!fx && D_80122400 != -1 && (cls == 0x12 || D_80122578 == 1)) {
                SysPostMessage(0x18, 4, right, D_80122400, 0, 0, 0, 0);
            }
        } else if (D_80122400 != -1 && D_80122578 == 1) {
            SysPostMessage(0x18, 4, right, D_80122400, 0, 0, 0, 0);
        }
    } else {
        uint8_t *bits = *(uint8_t **)(g + 0x10);
        if (!BFT(bits, 0x14)) {
        int32_t s2 = D_8012E32C[gLevData2[0x13]] + (right != 0);
        if (BFT(bits, 2)) {
            SysSoundGetSongVolPan(0, s2, g, &vol, &pan);
            vol >>= 1;
            SysSoundPlaySongVolPan(0, s2, vol, pan);
        } else {
            SysPlaySong(0, s2, g, 0);
        }
        }
    }
    if (fx || D_80122578 == 2) {
        SfFootPos pos;
        tex = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 8) + 0x18) + (right ? 0x1C : 4));
        { uint8_t *spr = SpriteFootFxTextureGet(right == 0);
        pos = *(SfFootPos *)(*(uint8_t **)(*(uint8_t **)(g + 0xC) + 0x158) + 0x88);
        EGSDisplayRegisterFootprint(tex, spr, &pos); }
    }
}

/* SF3 unit: player_change_wpn_cas | PlayerChangeWpnCAS */
/* SF3 MAIN 0x8003E0C4: ported from SF2 src/recovered/sf2_sweep_round14.c (sf_func_8003D1CC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: the gobj sub-object weapon field is at +0xE4 (SF2 +0xCC); weapon ids renumbered 0x12->0x17, 0x13/0x14->0x1D/0x1E, 0x16/0x17->0x1F/0x20.
 * Renamed SF2-address labels: D_8012F630->D_80132B7C. */
#include "sf2/recovered.h"

/* PlayerChangeWpnCAS: Player/NPC weapon message handler: cancels a taser pause, re-opens the weapon menu on message 0x34 when the sniper/menu flags allow, and on message 0x26 cleans up, replaces the weapon and requests the matching CAS holster actions by weapon class. */
void PlayerChangeWpnCAS(int16_t id, int32_t msg) {
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t particleTaserState;
    extern uint8_t D_80132B7C[];
    extern void iPlayerOpenWeaponMenuCheck();
    extern void SniperSetMode(uint8_t *gobj, int32_t mode);
    extern void PlayerCleanupBeforeNastiness(uint8_t *gobj);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int16_t id, int32_t action);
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
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t kind;
    int32_t ok;
    int32_t mode;

    if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4) == 0x17 &&
        (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && particleTaserState != 0) {
        WeaponTaser((SfAddress)gobj, 0);
    }
    if (msg != 0x26) {
        if (msg == 0x34) {
            uint32_t flags = *(uint32_t *)(gobj + 0x10);
            if (!BIT_ARRAY_TEST(flags, 24) || !BIT_ARRAY_TEST(flags, 9)) {
                if (BIT_ARRAY_TEST(*(uint32_t *)(gobj + 0x10), 9)) {
                    SniperSetMode(gobj, 0);
                }
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 8) = 0;
                EGSDisplayQueueInterrupt((SfAddress)iPlayerOpenWeaponMenuCheck, 1, (uint32_t)gobj);
            }
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            PlayerCleanupBeforeNastiness(gobj);
        }
        WeaponReplace(gobj);
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        ok = 0;
        if (kind == 0 || kind == 0x1D || kind == 0x1E || D_80132B7C[kind * 0x24] == 0 || kind == 0x1F || kind == 0x20) {
            ok = 1;
        }
        if (ok) {
            CASRequestAction(id, 0x2C);
        }
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        mode = ({ uint32_t t_ = *(uint32_t *)(D_80132B7C + kind * 0x24); (t_ >> 27) & 7; });
        switch (mode) {
        case 0:
            CASRequestAction(id, 0x27);
            break;
        case 1:
        c1:
            CASRequestAction(id, 0x28);
            break;
        case 2:
            CASRequestAction(id, 0x29);
            break;
        case 4:
            goto c1;
        }
    }
}

/* SF3 unit: sf3_player_target_los_update | sf3_player_target_los_update */
/* sf3_player_target_los_update (SF3 0x8003F190, 1068 bytes; no SF1/SF2 counterpart or MAP name, placeholder name).
 * If the player's control record holds a target gobj id, runs _LOSPoint2Point from the player to the target and
 * drops the target (-1) when the line is blocked; otherwise an awareness-2 NPC target is forced to level 0 and
 * flagged. Then, for each active player (both in multiplayer), picks a +/-20 nudge from the other player's
 * stance/yaw difference and writes it to the camera or the target record.
 * Authored layout: the LOS record and the two yaw vectors share one stack union (retail frame reuse);
 * the yaw difference lives in a two-word local; abs() is the gcc ABS_EXPR expansion.
 * The subtraction is written -b + a, the operand order that reproduces retail's load order.
 * Built -G8 --dont-force-G0 with every global except D_80121DF0 named in --absolute-externs. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfKVec;
typedef struct {
    SfKVec *from;
    SfKVec *to;
    uint8_t *gobj;
    int32_t flags;
    int32_t pad10[3];
    int32_t hit[6];
} SfKLos;
typedef struct {
    uint8_t *gobj;
    uint8_t pad_4[0x594 - 4];
} SfKPlayer;

extern uint8_t **gGobjArray;
extern int32_t D_80121DF0;
extern uint8_t gMultiPlayerFlag;
extern int32_t gSystemTick;
extern uint8_t gPlayerRadioFlag;
extern int32_t losSortedCount;
extern int16_t losMaxDistance;
extern SfKPlayer gPlayerInfo[];
extern uint8_t *losHitsSorted;
extern int abs(int);
extern void _LOSPoint2Point(SfKLos *los);
extern void npcForceAwarenessLevel(uint8_t *npc, int32_t level);

void sf3_player_target_los_update(uint8_t *gobj)
{
    uint8_t *ctl = *(uint8_t **)(gobj + 0x20);
    uint8_t *state = ctl + 4;
    int32_t player = 0;
    int32_t pass = 0;
    int32_t id = *(int32_t *)(ctl + 0x14);
    int32_t delta;
    uint8_t *target;
    uint8_t *other;
    uint8_t *ref;
    int32_t shake;
    SfKVec from;
    SfKVec to;
    union {
        SfKLos los;
        struct { SfKVec a, b; } v;
    } u;
    int32_t d[2];
    int32_t v;

    if (id != -1 && !(*(uint32_t *)(ctl + 0x34) & 0x10000)) {
        target = gGobjArray[id];
        from = **(SfKVec **)(gobj + 0xC);
        to = **(SfKVec **)(target + 0xC);
        u.los.from = &from;
        u.los.to = &to;
        u.los.gobj = gobj;
        u.los.flags = 0;
        u.los.hit[0] = 0;
        u.los.hit[1] = 0;
        u.los.hit[2] = 0;
        u.los.hit[3] = 0;
        u.los.hit[4] = 0;
        u.los.hit[5] = 0;
        _LOSPoint2Point(&u.los);
        if ((losSortedCount == 0 && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21C) != 0) ||
            (*(int32_t *)(losHitsSorted + 0x48) != *(int32_t *)(target + 8) &&
             *(uint32_t *)(losHitsSorted + 4) < (uint32_t)losMaxDistance))
            *(int32_t *)(state + 0x10) = -1;
        else if (target[0x26] == 2 && *(int16_t *)(*(uint8_t **)(target + 0x18) + 8) != 0x7FFF) {
            npcForceAwarenessLevel(target, 0);
            *(uint32_t *)(*(uint8_t **)(target + 0x1C) + 0xC) |= 0x1000;
        }
    }
    *(uint32_t *)(state + 0x30) |= 0x10000;
    do {
        if (gMultiPlayerFlag) {
            if (pass == 0) {
                if (gobj == gPlayerInfo[0].gobj)
                    player = 0;
                else if (gobj == gPlayerInfo[1].gobj)
                    player = 1;
                else
                    player = -1;
            } else if (player == 0)
                player = 1;
            else
                player = 0;
        }
        other = gPlayerInfo[player].gobj;
        shake = -1;
        if ((*(uint32_t *)(*(uint8_t **)(other + 0x10) + 8) & 0x80) || (*(uint8_t **)(other + 0x10))[0xC] == 8) {
            u.v.a = *(SfKVec *)(*(uint8_t **)(other + 0xC) + 0x80);
            u.v.b = *(SfKVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF8) + 0x40);
            d[0] = (-u.v.b.vy + u.v.a.vy) & 0xFFF;
            if (d[0] > 0x800)
                d[0] -= 0x1000;
            v = abs(d[0]);
            d[0] = v;
            if (v < 0x44C && (*(uint8_t **)(other + 0x10))[0xC] == 8)
                shake = -0x14;
            else if (v > 0x44C && (*(uint8_t **)(other + 0x10))[0xC] != 8)
                shake = -0x14;
            else {
                D_80121DF0 = gSystemTick;
                shake = 0x14;
            }
        } else if ((*(uint8_t **)(other + 0x10))[0xC] == 5 || (*(uint8_t **)(other + 0x10))[0xC] == 0xA) {
            if ((uint32_t)(gSystemTick - D_80121DF0) < 5)
                shake = 0x14;
        } else {
            if (gPlayerRadioFlag)
                shake = -0x14;
            D_80121DF0 = 0;
        }
        if (shake != -1) {
            ref = **(uint8_t ***)(*(uint8_t **)(gobj + 0x20) + 0xF8);
            if (*(uint8_t **)(other + 8) == *(uint8_t **)(ref + 0x9C))
                *(int16_t *)(ref + 0x1A2) = shake;
            else
                *(int8_t *)(*(uint8_t **)(other + 8) + 0x16) = shake;
        }
        pass++;
    } while (gMultiPlayerFlag && pass != 2);
}

/* SF3 unit: player_sniper_shoot | PlayerSniperShoot */
/* PlayerSniperShoot: name is a GUESS (SF3 routine after the 0x8003FC28 callback, which is named
 * iPlayerSniperShotCB here as a guess); copies the sniper target into the shot record and queues the callback. */
#include <stdint.h>
typedef struct { int32_t vx, vy, vz, pad; } VECTOR_;
extern VECTOR_ *SniperGetTarget(uint8_t *sniper, int32_t *hit);
extern void iPlayerSniperShotCB();
extern void EGSDisplayQueueInterrupt(void (*fn)(), int a, void *b);

void PlayerSniperShoot(uint8_t *sniper)
{
    uint8_t *obj = *(uint8_t **)(sniper + 32);
    uint8_t *link = obj + 4;
    int32_t hit;

    if (!(*(int32_t *)(obj + 52) & 0x10)) {
        *(VECTOR_ *)(obj + 32) = *SniperGetTarget(sniper, &hit);
        obj[53] = 8;
        EGSDisplayQueueInterrupt(iPlayerSniperShotCB, 1, link);
    }
}


/* SF3 unit: player_reinit | PlayerReinit */
/* SF3 MAIN 0x80041DA0: ported from SF2 src/recovered/sf2_sweep_round13.c (sf_func_80040CBC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: the gobj sub-object weapon fields are at +0xE4/+0xEC/+0xF0 (SF2 +0xCC/+0xD4/+0xD8). SF2's header-only SfWeaponPickupView view and iSaveBitArrayTest inline are restated in the source (SF3's include tree lacks them). */
#include "sf2/recovered.h"

/* Weapon pickup table view (same layout as SF2 SfWeaponPickupView). */
typedef struct SfWeaponPickupView {
    uint8_t ammo_00;
    uint8_t pad_01[2];
    uint8_t clips_03;
    uint8_t pad_04[12];
    uint8_t message_10;
    uint8_t pad_11[19];
} SfWeaponPickupView;

/* Save-bit test helper (same body as SF2 include/sf/recovered.h iSaveBitArrayTest). */
static inline int32_t iSaveBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

/* PlayerReinit: Level-start player loadout: copies two level values into the player record, picks the Gabe or Lian loadout row (always row 1 in multiplayer), adds up to five weapons with their ammo scaled by the weapon table, then selects the first weapon, sets its CAS type and refreshes the HUD; saves the preserved player state in single player. */
void PlayerReinit(uint8_t *gobj) {
    extern uint8_t *gLevData2;
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void PlayerCASInit(uint8_t *gobj, int32_t type);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponReplace(uint8_t *gobj);
    extern void InterfaceWeaponChange(int32_t weapon);
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t i;
    int32_t idx;
    int32_t weapon;
    int32_t count;
    uint8_t *slot;
    uint8_t *info;

    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[4] = ((uint16_t *)gLevData2)[23];
    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[3] = ((uint16_t *)gLevData2)[24];
    if (gMultiPlayerFlag != 0) {
        gabe = 1;
    } else {
        gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    }
    for (i = 0; (gLevData2 + (idx = i + gabe * 10))[0x15] != 0 && i < 10; i += 2) {
        int32_t w;
        int32_t ammo;
        int32_t total;
        slot = gLevData2 + (i + gabe * 10);
        w = slot[0x15];
        ammo = gWeaponPickupAmmo[w].ammo_00;
        count = slot[0x16];
        if (ammo != 0) {
            if (gWeaponPickupAmmo[w].clips_03 & 7) {
                total = ammo * count;
            } else {
                total = gWeaponPickupAmmo[w].pad_01[1] * count;
            }
        } else {
            total = count;
        }
        WeaponAdd(gobj, w, total);
    }
    { uint8_t *p = gLevData2 + gabe * 10; weapon = p[0x15]; }
    *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4) = weapon;
    info = *(uint8_t **)(gobj + 0x20);
    *(int32_t *)(info + 0xEC) = *(int32_t *)(info + 0xE4);
    PlayerCASInit(gobj, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(gobj, weapon, 1);
    WeaponReplace(gobj);
    InterfaceWeaponChange(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xF0));
    if (gMultiPlayerFlag == 0) {
        SavePlayerPreserve();
    }
}

/* SF3 unit: i_parachute_modify_player_collision_radius_callback | iParachuteModifyPlayerCollisionRadius_Callback */
/* iParachuteModifyPlayerCollisionRadius_Callback: ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_80041920, SF2 0x80041920, 160 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from SF2 SYPHON.MAP by position and size (0xA0 bytes between iParachuteRevertPlayerCollisionRadiusAfterDetached and MultiPlayerLensFlare in both). */
#include "sf2/recovered.h"

void iParachuteModifyPlayerCollisionRadius_Callback(uint8_t *gobj) {
    extern void iParachuteIncreasePlayerCollisionRadiusWhileAttached(uint8_t *);
    extern void iParachuteRevertPlayerCollisionRadiusAfterDetached(uint8_t *);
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
    uint8_t *g = gobj;

    if (BFT(*(uint8_t **)(gobj + 0x10), 0x22)) {
        iParachuteIncreasePlayerCollisionRadiusWhileAttached(gobj);
        EGSDisplayQueueInterrupt((SfAddress)iParachuteModifyPlayerCollisionRadius_Callback, 1, (uint32_t)gobj);
    } else {
        iParachuteRevertPlayerCollisionRadiusAfterDetached(g);
    }
}

/* SF3 unit: sf3_player_return_to_saved_point | sf3_player_return_to_saved_point */
#include "sf3/recovered.h"

/* sf3_player_return_to_saved_point: SF3-only routine (no SF2 prototype counterpart between
 * ObjectTeleportPlayer and ObjectDoQuip); the name is the guess already used by the matched caller
 * ssGabeReturnToSavedPoint. Teleports the player to the saved point and faces it along the saved
 * direction. Saved-point global names are guesses. */
extern int16_t gSavedPointSector;    /* guess (gp) */
extern int32_t gSavedPointDir[4];    /* guess */
extern int32_t gSavedPointPos[4];    /* guess */
extern void TerrainZoom(SfAddress gobj, int32_t *point, int sector, int flag);
extern int32_t ratan2(int32_t y, int32_t x);

void sf3_player_return_to_saved_point(SfAddress player)
{
    SfOffset4 rot;

    if (gSavedPointSector == -1)
        return;
    TerrainZoom(player, gSavedPointPos, gSavedPointSector, 1);
    rot.word[1] = ratan2(gSavedPointDir[0], gSavedPointDir[2]);
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)gSavedPointDir, rot.word);
    rot.word[2] = 0;
    *(SfOffset4 *)(*(uint8_t **)((uint8_t *)player + 12) + 192) = rot;
    gSavedPointSector = -1;
}

