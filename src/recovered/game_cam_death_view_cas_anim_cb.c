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
