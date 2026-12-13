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