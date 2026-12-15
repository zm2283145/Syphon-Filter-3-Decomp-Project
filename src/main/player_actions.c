/* SF3 unit: player_change_sniper_wpn_cas | PlayerChangeSniperWpnCAS */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern uint8_t **gGobjArray;
extern int SniperSetMode(uint8_t *player, unsigned char on);

void PlayerChangeSniperWpnCAS(short id)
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
    uint8_t *gobj = gGobjArray[id];
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 9))
        SniperSetMode(gobj, 1);
}
/* SF3 unit: player_reload_cas | PlayerReloadCAS */
#include <stdint.h>

/* PlayerReloadCAS: SF2 SYPHON.MAP name by position (PlayerChangeSniperWpnCAS area: PlayerReloadCAS, PlayerReinit;
 * 280 bytes in both games). CAS callback for the reload animation of game object id: event 100 plays the reload
 * sound; otherwise (with a scope-less sniper mode) it reloads the current weapon (+228 of the object info) and, if
 * that worked or the weapon is one of types 16/24/27, requests action 6 when the CAS state is 6 and then action 85
 * (types 16/24/27) or 62. */
void PlayerReloadCAS(int16_t id, int32_t event)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty);
    extern uint8_t SniperModeHasNoZoomScope(uint8_t *owner);
    extern uint8_t WeaponReload(uint8_t *gobj, int weapon);
    extern void CASRequestAction(int16_t id, int32_t action);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    uint8_t special;

    if (event == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
        return;
    }
    if (SniperModeHasNoZoomScope(gobj)) {
        special = 0;
        if (weapon == 16 || weapon == 24 || weapon == 27)
            special = 1;
        if (WeaponReload(gobj, weapon) || special) {
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56) == 6)
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            if (!special)
                CASRequestAction(*(int16_t *)(gobj + 2), 62);
            else
                CASRequestAction(*(int16_t *)(gobj + 2), 85);
        }
    }
}
/* SF3 unit: player_confirm_orders | PlayerConfirmOrders */
#include "sf3/recovered.h"

/* Adapted from SF2 src/recovered/sf2_player_confirm_orders.c: SF3 player
 * records are 0x594 bytes with the camera at +0xf8; gPlayerRadioFlag uses an
 * incomplete type (absolute addressing). Names from the SF2 SYPHON.MAP. */

void PlayerConfirmOrders(void)
{
    extern void SysStopXA(void);
    extern unsigned char gPlayerRadioFlag[];
    extern struct { short *gobj; char pad[0xf4]; char *camera; char pad2[0x498]; } gPlayerInfo[];
    char *camera;
    SysStopXA();
    if (gPlayerRadioFlag[0]) {
        camera = gPlayerInfo[0].camera;
        SysPostMessage(42, 4, gPlayerInfo[0].gobj[1], gPlayerInfo[0].gobj[1], 0, 0, 0, 0);
        if (*(int *)(camera + 0x134) == 17) {
            short *gobj = GameCameraGetPrimaryGobj(camera);
            SysPostMessage(43, 4, gobj[1], gobj[1], 0, 0, 0, 0);
        }
    }
}

/* SF3 unit: player_fail_mission | PlayerFailMission */
/* PlayerFailMission: name by position from the SF2 prototype SYPHON.MAP; empty in SF3 retail. */
void PlayerFailMission(void)
{
}

/* SF3 unit: player_roll_snd_cas_anim_cb | PlayerRollSndCASAnimCB */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_player_roll_snd_casanim_cb.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PlayerRollSndCASAnimCB(void)
{
    extern void SysPlaySong(int, int, int, int);
    SysPlaySong(0, 7, 0, 0);
}

/* SF3 unit: player_exit_sniper_mode | PlayerExitSniperMode */
#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_player_exit_sniper_mode.c: SF3 player
 * records are 0x594 bytes with the sniper flag at +0x21c; gMultiPlayerFlag
 * uses an incomplete type to keep absolute addressing. Names from the SF2
 * SYPHON.MAP. */
void PlayerExitSniperMode(void)
{
    extern struct { short *gobj; char pad[0x218]; int sniper; char pad2[0x374]; } gPlayerInfo[];
    extern unsigned char gMultiPlayerFlag[];
    extern void CASRequestAction(int, int);
    if (gPlayerInfo[0].sniper)
        CASRequestAction(gPlayerInfo[0].gobj[1], 14);
    if (gMultiPlayerFlag[0] && gPlayerInfo[1].sniper)
        CASRequestAction(gPlayerInfo[1].gobj[1], 14);
}
/* SF3 unit: player_request_radio | PlayerRequestRadio */
/* PlayerRequestRadio: name by position from the SF2 prototype SYPHON.MAP; PlayerInfo layout is a guess
 * (SF3 record is 1428 bytes). 0x80066E58 is WeaponTaser (taser off with fire = 0). */
#include <stdint.h>
typedef struct { uint8_t *gobj; uint8_t pad4[240]; int32_t joystick; void *camera; uint8_t pad252[1176]; } PlayerInfo;
extern PlayerInfo gPlayerInfo[];
extern uint8_t gMultiPlayerFlag;
extern void SysSoundQueueXA(int xa, int arg);
extern void CASRequestAction(int id, int action);
extern void WeaponTaser(uint8_t *gobj, uint8_t fire);
extern void StringContactMeiXingMsg(void);

void PlayerRequestRadio(int xa, int mode, int arg)
{
    uint8_t *gobj = gPlayerInfo[0].gobj;

    SysSoundQueueXA(xa, arg);
    if (mode == 1) {
        CASRequestAction(*(int16_t *)(gobj + 2), 98);
        WeaponTaser(gobj, 0);
    } else if (mode == 0) {
        CASRequestAction(*(int16_t *)(gobj + 2), 92);
        WeaponTaser(gobj, 0);
    } else {
        StringContactMeiXingMsg();
    }
}

/* SF3 unit: weapon_flame_thrower | WeaponFlameThrower */
#include <stdint.h>

/* WeaponFlameThrower: SF2 prototype SYPHON.MAP name (same routine between PlayerRequestRadio and
 * PlayerBeatCASAnimCB in both games; SF3 uses weapon 25). Turning it on remembers the current
 * weapon (SF2 MAP: function-local static wpnID, here an extern of the same name), adds and selects
 * the flamethrower, resets the sniper mode and plays CAS actions 118/43; turning it off removes it,
 * reselects the remembered weapon and plays action 118. The flag byte is gPlayerInfo+536 (guess). */
extern uint8_t gPlayerInfo[];
extern int32_t wpnID;
extern void WeaponAdd(uint8_t *gobj, int weapon, int flag);
extern void WeaponRemove(uint8_t *gobj, int weapon);
extern void WeaponSelect(uint8_t *gobj, int weapon, int quiet);
extern void SniperSetMode(uint8_t *gobj, int mode);
extern void CASRequestAction(int id, int action);

void WeaponFlameThrower(uint8_t *gobj, uint8_t on)
{
    int cur;

    if (on) {
        gPlayerInfo[536] = 0;
        cur = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
        if (cur == 25)
            return;
        wpnID = cur;
        WeaponAdd(gobj, 25, 0);
        WeaponSelect(gobj, 25, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 1);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    } else {
        gPlayerInfo[536] = 1;
        if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) != 25)
            return;
        WeaponRemove(gobj, 25);
        WeaponSelect(gobj, wpnID, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
    }
}

/* SF3 unit: player_beat_cas_anim_cb | PlayerBeatCASAnimCB */
#include "sf3/recovered.h"

void PlayerBeatCASAnimCB(int id)
{
    extern short gSysInfo[];
    extern void SysPlaySong(int, int, SfAddress, int);
    extern void CASRequestAction(int, int);
    if (gSysInfo[0] == 1)
        SysPlaySong(0, 43, gGobjArray[(short)id], 0);
    CASRequestAction(*(int *)(gameObjectsInfo + (short)id * 76 + 0x30), 138);
    CASRequestAction((short)id, 141);
}

/* SF3 unit: player_peek_cas_anim_cb | PlayerPeekCASAnimCB */
#include "sf3/recovered.h"

void PlayerPeekCASAnimCB(short id)
{
    struct vec4 { int x, y, z, w; };
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern void EGSMathINT_VectorClipToLength(struct vec4 *, int, struct vec4 *);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    struct vec4 pos;
    struct vec4 d;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        pos = **(struct vec4 **)(gobj + 12);
        d.x = *(int *)(*(uint8_t **)(gobj + 32) + 1384) - pos.x;
        d.y = *(int *)(*(uint8_t **)(gobj + 32) + 1388) - pos.y;
        d.z = *(int *)(*(uint8_t **)(gobj + 32) + 1392) - pos.z;
        EGSMathINT_VectorClipToLength(&d, 12, &d);
        pos.x += d.x;
        pos.y += d.y;
        pos.z += d.z;
        *(struct vec4 *)(*(uint8_t **)(gobj + 12) + 64) = pos;
    }
}

/* SF3 unit: parachute_cas | ParachuteCAS */
#include "sf3/recovered.h"

/* ParachuteCAS: name from the SF2 original MAP (ParachuteCAS, 96 bytes, directly before
 * PlayerClearNoFallFlag; not C-matched in SF2). Decompiled for SF3 from retail bytes.
 * Forwards the parachute open/close CAS actions (0x72/0x73) to the parachute system
 * object as messages 0x10/0x11. */

extern int32_t gParachuteSystemGobjID;

void ParachuteCAS(int16_t id, int32_t action)
{
    if (action == 0x72)
        SysPostMessage(0x10, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
    else if (action == 0x73)
        SysPostMessage(0x11, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
}

/* SF3 unit: player_no_fall_clear | PlayerClearNoFallFlag */
#include "sf3/recovered.h"

extern uint8_t sf3_player_no_fall_flag;

void PlayerClearNoFallFlag(void)
{
    sf3_player_no_fall_flag = 0;
}

/* SF3 unit: game_cam_death_view_cas_anim_cb | GameCamDeathViewCASAnimCB */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800424EC (1144 bytes). GameCamDeathViewCASAnimCB: SF2 prototype SYPHON.MAP name (0x800401C4, unique best
 * opcode-shape twin, ratio 0.974). Port of SF2 GameCamDeathViewCASAnimCB (zm2283145/Syphon-Filter-2-Decomp-Project
 * branch claude/sf2-match-main a425eb4, src/recovered/sf2_claude_main_r9.c, SF2 0x8004141C, 1144 bytes, all opcodes
 * equal) with the SF3 layout shifts only: player-info camera/controller/camtroller fields +0x18 (0xDC/0xE0/0xE4/0xD8
 * -> 0xF4/0xF8/0xFC/0xF0) and death interface mode 11 (SF2 10); the anim-21 call goes to PlayerLandCASAnimCB
 * (0x8003C590). Player death-animation callback: picks the death camtroller (fixed position 320 units back, circle or
 * freeze), clears the camera collision for anim 96 and stops a playing XA. */
void GameCamDeathViewCASAnimCB(int16_t id, uint32_t anim, int32_t flag)
{
    typedef struct { int32_t x, y, z, pad; } DeathVec;
    extern uint8_t **death_gobjs[] __asm__("gGobjArray");
    extern uint8_t *death_p1[] __asm__("gPlayerInfo");
    extern uint8_t *death_p2[] __asm__("sf_gPlayer2Info");
    extern uint8_t death_multi[] __asm__("gMultiPlayerFlag");
    extern int rand(void);
    extern void PlayerLandCASAnimCB(int16_t id, int32_t anim, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFixedPosition(uint8_t *gobj, int32_t a1, DeathVec *eye, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFreeze(uint8_t *gobj, int32_t a1, int32_t a2, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathCircle(uint8_t *gobj, int32_t a1, int32_t flag);
    extern void SysStopXA(void);
    uint8_t *gobj;
    uint8_t *pi;
    uint8_t *camera;
    uint8_t *ctl;
    uint8_t *cam;
    DeathVec pos;
    DeathVec dir;
    DeathVec eye;
    DeathVec side;
    DeathVec *eyep;
    int32_t view;
    int32_t freeze;
    int16_t *m;

    eyep = 0;
    freeze = 0;
    gobj = death_gobjs[0][id];
    pi = *(uint8_t **)(gobj + 0x20);
    camera = *(uint8_t **)(pi + 0xF8);
    ctl = *(uint8_t **)(pi + 0xF4);
    cam = pi + 0xFC;
    if (gobj != death_p1[0] && gobj != death_p2[0]) {
        return;
    }
    if (death_multi[0] != 0) {
        return;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 15) < 2) {
        return;
    }
    if (anim != 20) {
        InterfaceSetMode(*(int32_t *)(pi + 0xF0), 11);
    }
    pos = **(DeathVec **)(gobj + 12);
    m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = m[2];
    dir.y = m[5];
    dir.z = m[8];
    dir.y = -dir.y;
    if (anim == 18 && (rand() & 1)) {
        dir.x = -dir.x;
        dir.y = dir.y;
        dir.z = -dir.z;
    }
    side.x = dir.z / 2;
    side.y = 0;
    side.z = -dir.x / 2;
    if (rand() & 1) {
        dir.x = dir.x + side.x;
        dir.y = dir.y + side.y;
        dir.z = dir.z + side.z;
    } else {
        dir.x = dir.x - side.x;
        dir.y = dir.y - side.y;
        dir.z = dir.z - side.z;
    }
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    switch (anim) {
    case 96:
        view = 15;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 77:
    case 81:
        if ((rand() & 1) || anim == 96) {
            view = 15;
            freeze = 1;
            if (anim == 96) {
                eye.x = EGSMathFIXMul(dir.x, 0);
                eye.y = EGSMathFIXMul(dir.y, 0);
                eye.z = EGSMathFIXMul(dir.z, 0);
            } else {
                eye.x = EGSMathFIXMul(dir.x, 320);
                eye.y = EGSMathFIXMul(dir.y, 320);
                eye.z = EGSMathFIXMul(dir.z, 320);
            }
            eye.x += pos.x;
            eye.y += pos.y;
            eye.z += pos.z;
            if (anim == 96) {
                eye.y += 624;
            }
            eyep = &eye;
        } else {
            view = 16;
        }
        break;
    case 20:
        view = 16;
        break;
    case 21:
        PlayerLandCASAnimCB(id, 21, flag);
        view = 16;
        break;
    case 142:
        view = 14;
        break;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 4) >= 2) {
        switch (view) {
        case 14:
            JoystickSetCamtrollerModeDeathFreeze(gobj, 1, 0, cam, freeze);
            break;
        case 15:
            JoystickSetCamtrollerModeDeathFixedPosition(gobj, 1, eyep, cam, freeze);
            break;
        case 16:
            JoystickSetCamtrollerModeDeathCircle(gobj, 1, freeze);
            break;
        }
    }
    if (anim == 96) {
        GameCameraSetCollision(camera, 0);
    }
    if (SysSoundIsXAPlaying() & 0xFF) {
        SysStopXA();
    }
}

/* SF3 unit: i_parachute_increase_player_collision_radius_while_attached | iParachuteIncreasePlayerCollisionRadiusWhileAttached */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_parachute_increase_player_collision_radius_while_attached.c; names from the SF2 SYPHON.MAP. */

void iParachuteIncreasePlayerCollisionRadiusWhileAttached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e) * 2, *(short *)(gLevData + 0x50) * 2);
    ((void (*)(int))EGSDisplaySetCollideY)((short)(gLevDataCollideY * 2));
}

/* SF3 unit: i_parachute_revert_player_collision_radius_after_detached | iParachuteRevertPlayerCollisionRadiusAfterDetached */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_parachute_revert_player_collision_radius_after_detached.c; names from the SF2 SYPHON.MAP. */

void iParachuteRevertPlayerCollisionRadiusAfterDetached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e), *(short *)(gLevData + 0x50));
    ((void (*)(int))EGSDisplaySetCollideY)(gLevDataCollideY);
}

/* SF3 unit: multi_player_lens_flare | MultiPlayerLensFlare */
#include "sf3/recovered.h"

/* MultiPlayerLensFlare: SYPHON.MAP name. Adds (on == 1) or removes a lens-flare light source on player 1's camera and,
 * in multiplayer, on player 2's camera (gPlayerInfo + 0x594 in SF3; 0x55C in SF2; camera pointer at +0xF8, SF2 +0xE0). gPlayerInfoP2 is a second local name for gPlayerInfo
 * (same symbol) so the player-2 access is addressed on its own, as in retail. */
void MultiPlayerLensFlare(void *source, uint8_t on, int32_t offset, int32_t flag, uint8_t occlude)
{
    typedef struct {
        void *source;
        int16_t offset;
        int16_t unknown_06;
        int32_t id : 16;
        uint32_t flag : 1;
        uint32_t unknown_bit17 : 1;
        uint32_t unknown_bit18 : 1;
        uint32_t occlude : 1;
    } SfLensFlareSource;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gPlayerInfoP2[] __asm__("gPlayerInfo");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void EGSLensFlareAddLightSourceToCamera(void *camera, void *light);
    extern void EGSLensFlareRemoveLightSourceFromCamera(void *camera, void *light);
    SfLensFlareSource light;
    SfLensFlareSource *p;

    if (on == 1) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = -1;
        light.flag = flag;
        light.unknown_bit17 = 0;
        light.unknown_bit18 = 0;
        light.occlude = occlude;
        p = &light;
        EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfo + 0xF8), p);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfoP2 + 0x594 + 0xF8), p);
    } else {
        EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfo + 0xF8), source);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfoP2 + 0x594 + 0xF8), source);
    }
}
/* SF3 unit: multi_player_ir_lens_flare | MultiPlayerIRLensFlare */
#include "sf3/recovered.h"

/* MultiPlayerIRLensFlare: SF2 SYPHON.MAP name by position (follows MultiPlayerLensFlare in both games, same 288 bytes).
 * Infrared variant of MultiPlayerLensFlare: adds (on != 0) a lens-flare source with the caller's id and flag bits 16-18 set
 * to player 1's camera and, in multiplayer, player 2's camera (gPlayerInfo + 0x594, camera pointer +0xF8), or removes it. */
void MultiPlayerIRLensFlare(void *source, uint8_t on, int32_t offset, int32_t id)
{
    typedef struct {
        void *source;
        int16_t offset;
        int16_t unknown_06;
        int32_t id : 16;
        uint32_t flag : 1;
        uint32_t unknown_bit17 : 1;
        uint32_t unknown_bit18 : 1;
        uint32_t occlude : 1;
    } SfLensFlareSource;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gPlayerInfoP2[] __asm__("gPlayerInfo");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void EGSLensFlareAddLightSourceToCamera(void *camera, void *light);
    extern void EGSLensFlareRemoveLightSourceFromCamera(void *camera, void *light);
    SfLensFlareSource light;
    SfLensFlareSource *p;
    int32_t set = 1; /* flag bits are stored from a variable: retail clears each bit before setting it */

    if (on) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = id;
        light.flag = set;
        light.unknown_bit17 = set;
        light.unknown_bit18 = set;
        light.occlude = 0;
        p = &light;
        EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfo + 0xF8), p);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfoP2 + 0x594 + 0xF8), p);
    } else {
        EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfo + 0xF8), source);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfoP2 + 0x594 + 0xF8), source);
    }
}
/* SF3 unit: player_get_joystick_from_game_camera | PlayerGetJoystickFromGameCamera PlayerResetWeaponMode */
/* PlayerGetJoystickFromGameCamera: name from the SF2 prototype SYPHON.MAP. PlayerResetWeaponMode (next routine,
 * no SF2 counterpart) is a GUESSED name. PlayerInfo layout is a guess (SF3 record is 1428 bytes). */
#include <stdint.h>
typedef struct { uint8_t *gobj; uint8_t pad4[240]; int32_t joystick; void *camera; uint8_t pad252[1176]; } PlayerInfo;
extern PlayerInfo gPlayerInfo[];
extern uint8_t gMultiPlayerFlag;
extern void SysSoundQueueXA(int xa, int arg);
extern void CASRequestAction(int id, int action);
extern void WeaponTaser(uint8_t *gobj, uint8_t fire);
extern void StringContactMeiXingMsg(void);

int PlayerGetJoystickFromGameCamera(void *camera)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (gPlayerInfo[i].camera == camera)
            return gPlayerInfo[i].joystick;
    }
    return 0;
}

void PlayerResetWeaponMode(void)
{
    if (!gMultiPlayerFlag) {
        WeaponTaser(gPlayerInfo[0].gobj, 0);
    }
}


