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