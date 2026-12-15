/* SF3 unit: joystick_rel_timer_cb | iJoystickRelTimerCB */
#include "sf3/recovered.h"

void iJoystickRelTimerCB(short *timer)
{
    extern void CASRequestAction(int, int);
    SfAddress gobj = gGobjArray[timer[11]];
    if (timer[10] > 0)
        CASRequestAction(*(short *)(gobj + 2), *(int *)(timer + 2));
}

/* SF3 unit: i_joystick_clear_info | iJoystickClearInfo */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_clear_info.c; names from the SF2 SYPHON.MAP. */

void iJoystickClearInfo(int joystick, int player)
{
    struct button { int a; int b; char c; char pad[3]; int d; int e; short f; short g; };
    extern struct button mJoyBtnInfo[][8][16];
    unsigned int i;
    struct button *buttons = mJoyBtnInfo[player][joystick];
    for (i = 9; i < 16; i++) {
        buttons[i].a = 0;
        buttons[i].b = 0;
        buttons[i].c = 0;
        buttons[i].d = 0;
        buttons[i].f = 0;
        buttons[i].g = -1;
    }
}

/* SF3 unit: i_joystick_set_default_mode | iJoystickSetDefaultMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_set_default_mode.c; names from the SF2 SYPHON.MAP. */

void iJoystickSetDefaultMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickDefaultMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][0][i] = mJoystickDefaultMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(0, player);
}

/* SF3 unit: i_joystick_set_fixed_hang_mode | iJoystickSetFixedMode iJoystickSetHangMode */
/* iJoystickSetFixedMode / iJoystickSetHangMode: names by position from the SF2 prototype SYPHON.MAP (the two
 * routines between iJoystickSetDefaultMode and iJoystickSetSniperMode); each copies the default button map
 * (mode 0) into its own mode slot. */
#include <stdint.h>
struct btn { int32_t f[6]; };
extern struct btn mJoyBtnInfo[][8][16];

void iJoystickSetFixedMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][1][i] = mJoyBtnInfo[player][0][i];
}

void iJoystickSetHangMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][3][i] = mJoyBtnInfo[player][0][i];
}


/* SF3 unit: i_joystick_set_sniper_mode | iJoystickSetSniperMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_set_sniper_mode.c; names from the SF2 SYPHON.MAP. */

void iJoystickSetSniperMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickSniperMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    unsigned int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][2][i] = mJoystickSniperMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(2, player);
}

/* SF3 unit: i_joystick_set_weapon_sel_mode | iJoystickSetWeaponSelMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_set_weapon_sel_mode.c; names from the SF2 SYPHON.MAP. */

void iJoystickSetWeaponSelMode(int player)
{
    struct btn { int f[6]; };
    extern struct btn mJoyBtnInfo[][8][16];
    extern struct btn mJoystickWeaponSelectMapInfo[];
    extern int gJoyMap[][9];
    extern void iJoystickClearInfo(int, int);
    int i;
    for (i = 0; i < 9; i++)
        mJoyBtnInfo[player][6][i] = mJoystickWeaponSelectMapInfo[gJoyMap[player][i]];
    iJoystickClearInfo(6, player);
}

/* SF3 unit: i_joystick_set_deactivate_dir_input_mode | iJoystickSetDeactivateDirInputMode */
/* iJoystickSetDeactivateDirInputMode: name by position from the SF2 prototype SYPHON.MAP (follows
 * iJoystickSetWeaponSelMode); copies the default button map into mode slot 7. */
#include <stdint.h>
struct btn { int32_t f[6]; };
extern struct btn mJoyBtnInfo[][8][16];

void iJoystickSetDeactivateDirInputMode(int player)
{
    int i;
    for (i = 0; i < 16; i++)
        mJoyBtnInfo[player][7][i] = mJoyBtnInfo[player][0][i];
}


/* SF3 unit: sys_joystick_init | SysJoystickInit */
#include "sf3/recovered.h"

/* SysJoystickInit: SF2 SYPHON.MAP name (same slot: right after iJoystickSetDeactivateDirInputMode in both games). SF3
 * runs it per player: resets gDemoJoyIndex (SF2 name of the gp word), fills each player's control-mapping table
 * (gPlayerInfo[i] +244, entry gJoyMap[i][j] + 7 = j for the 9 actions) and re-installs the six joystick modes. */
void SysJoystickInit(void)
{
    extern int32_t gDemoJoyIndex;
    extern int32_t gJoyMap[2][9];
    extern uint8_t gPlayerInfo[2856];
    extern void iJoystickSetDefaultMode(int32_t player);
    extern void iJoystickSetFixedMode(int32_t player);
    extern void iJoystickSetHangMode(int32_t player);
    extern void iJoystickSetSniperMode(int32_t player);
    extern void iJoystickSetWeaponSelMode(int32_t player);
    extern void iJoystickSetDeactivateDirInputMode(int32_t player);
    int32_t i;
    int32_t off;
    int32_t *map;

    gDemoJoyIndex = -1;
    for (i = 0, map = gJoyMap[0], off = 0; i < 2; i++, off += 1428) {
        int32_t *table = *(int32_t **)(gPlayerInfo + off + 244);
        if (table != NULL) {
            int32_t j;
            for (j = 0; j < 9; j++)
                table[map[j] + 7] = j;
        }
        iJoystickSetDefaultMode(i);
        iJoystickSetFixedMode(i);
        iJoystickSetHangMode(i);
        iJoystickSetSniperMode(i);
        iJoystickSetWeaponSelMode(i);
        iJoystickSetDeactivateDirInputMode(i);
        map += 9;
    }
}
/* SF3 unit: joystick_info_reset | JoystickInfoReset */
#include "sf3/recovered.h"

/* JoystickInfoReset: SYPHON.MAP name. Restores player 'player''s joystick info to defaults: button table from gJoyMap,
 * mJoyBtnInfo slot, default mode, direction-input / virtual-stick / camtroller tables and cleared state. */
void JoystickInfoReset(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[240]; uint8_t *joy; uint8_t pad2[1180]; } PlayerRec;
    typedef struct { int map[9]; } JoyMap;
    typedef struct {
        uint32_t b0 : 1; uint32_t b1 : 1; uint32_t b2 : 1; uint32_t b3 : 1;
        uint32_t b4 : 1; uint32_t b5 : 1; uint32_t b6 : 1; uint32_t rest : 25;
    } JoyFlags;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern JoyMap gJoyMap[];
    extern uint8_t mJoyBtnInfo[];
    extern uint8_t mJoystickDirInput[];
    extern uint8_t mJoystickDirInputToVirtualStickMaps[];
    extern uint8_t mJoystickMap_DirInputMapType_To_RotationMode[];
    extern uint8_t mJoystickCamtrollerModeMaps[];
    extern void JoystickSetMode(uint8_t *info, int mode);
    extern int iJoystickSetCamtrollerMode(uint8_t *info, int mode, int flag);
    uint8_t *info = gPlayerInfo_r[player].joy;
    int i;

    for (i = 0; i < 9; i++) {
        ((int *)(info + 28))[((JoyMap *)((int)gJoyMap + player * 36))->map[i]] = i;
    }
    *(uint8_t **)(info + 16) = mJoyBtnInfo + player * 3072;
    *(int *)(info + 8) = 0;
    *(int *)(info + 12) = 0;
    ((JoyFlags *)(info + 24))->b4 = 0;
    ((JoyFlags *)(info + 24))->b5 = 0;
    ((JoyFlags *)(info + 24))->b6 = 0;
    info[25] = 0;
    info[26] = 0;
    JoystickSetMode(info, 0);
    *(int16_t *)(info + 92) = 4055;
    *(int16_t *)(info + 94) = 1644;
    *(uint8_t **)(info + 96) = mJoystickDirInput;
    ((JoyFlags *)(info + 24))->b1 = 0;
    ((JoyFlags *)(info + 24))->b2 = 0;
    ((JoyFlags *)(info + 24))->b3 = 0;
    for (i = 0; i < 6; i++) {
        *(int *)(info + i * 60 + 144) = 0;
        *(int *)(info + i * 60 + 148) = 0;
        *(int *)(info + i * 60 + 152) = 0;
    }
    *(uint8_t **)(info + 460) = mJoystickDirInputToVirtualStickMaps;
    *(uint8_t **)(info + 464) = mJoystickMap_DirInputMapType_To_RotationMode;
    *(uint8_t **)(info + 468) = mJoystickCamtrollerModeMaps;
    *(int *)(info + 472) = 0;
    *(int *)(info + 476) = 0;
    iJoystickSetCamtrollerMode(info, *(int *)(info + 472), 1);
    *(int *)(info + 480) = -1;
    *(int *)(info + 484) = -1;
    *(int *)(info + 488) = 0;
    *(int *)(info + 492) = 0;
    *(int *)(info + 496) = 0;
    *(int *)(info + 500) = 0;
    *(int *)(info + 504) = 0;
    *(int *)(info + 508) = 0;
    info[512] = 0;
    info[20] = 0;
    info[21] = 0;
    *(int *)(info + 516) = 0;
    *(int *)(info + 520) = 0;
    *(int *)(info + 524) = 0;
    info[528] = 1;
    info[529] = 1;
    *(int *)(info + 532) = 0;
    *(int *)(info + 536) = 0;
    *(int *)(info + 540) = 0;
    *(int *)(info + 544) = 0;
    *(int *)(info + 548) = 0;
    *(int *)(info + 552) = 0;
    *(int *)(info + 556) = 0;
    *(int *)(info + 564) = 0;
    *(int *)(info + 568) = 0;
    *(int *)(info + 572) = 0;
    *(int *)(info + 580) = -1;
    *(int *)(info + 584) = 0;
    *(int *)(info + 588) = 0;
    *(uint8_t **)(info + 592) = info + 444;
    *(uint8_t **)(info + 596) = info + 100;
    *(int16_t *)(info + 600) = 0;
    *(int16_t *)(info + 602) = 0;
    *(int16_t *)(info + 604) = 0;
    *(int16_t *)(info + 608) = 0;
    *(int16_t *)(info + 610) = 0;
    *(int16_t *)(info + 612) = 0;
    *(int16_t *)(info + 700) = 0;
    *(int16_t *)(info + 702) = 0;
    *(int16_t *)(info + 704) = 0;
    *(int16_t *)(info + 708) = 0;
    *(int16_t *)(info + 710) = 0;
    *(int16_t *)(info + 712) = 0;
    *(int16_t *)(info + 716) = 0;
    *(int16_t *)(info + 718) = 0;
    *(int16_t *)(info + 720) = 0;
    *(int16_t *)(info + 724) = 0;
    *(int16_t *)(info + 726) = 0;
    *(int16_t *)(info + 728) = 0;
    *(int16_t *)(info + 732) = 0;
    *(int16_t *)(info + 22) = 0;
}



/* SF3 unit: joystick_init | JoystickInit */
#include "sf3/recovered.h"

/* JoystickInit: SYPHON.MAP name. Allocates player 'player''s 736-byte joystick info, links it to the player record
 * (+220) and the player gobj, selects the pad port (0 for player 1, 4 for player 2), enables it and resets it. */
uint8_t *JoystickInit(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[240]; uint8_t *joy; uint8_t pad2[1180]; } PlayerRec;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern void JoystickInfoReset(int player);
    uint8_t *gobj = gPlayerInfo_r[player].gobj;
    uint8_t *info;

    info = (uint8_t *)EGSMemMalloc(736);
    gPlayerInfo_r[player].joy = info;
    *(uint8_t **)(info + 4) = gobj;
    if (player == 0) {
        info[0] = 0;
    } else if (player == 1) {
        info[0] = 4;
    }
    *(uint32_t *)(info + 24) |= 1;
    JoystickInfoReset(player);
    return info;
}

/* SF3 unit: i_joystick_gobj_reset | iJoystickGobjReset */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_gobj_reset.c; names from the SF2 SYPHON.MAP. */

void iJoystickGobjReset(char *joystick)
{
    extern void iJoystickResetRotationInfo(char *, int *);
    iJoystickResetRotationInfo(joystick, 0);
    *(int *)(joystick + 0x234) = 0;
    *(int *)(joystick + 0x238) = 0;
    *(int *)(joystick + 0x23c) = 0;
    *(int *)(joystick + 0x20c) = 0;
    *(short *)(joystick + 0x2c4) = 0;
    *(short *)(joystick + 0x2c6) = 0;
    *(short *)(joystick + 0x2c8) = 0;
    *(short *)(joystick + 0x2cc) = 0;
    *(short *)(joystick + 0x2ce) = 0;
    *(short *)(joystick + 0x2d0) = 0;
    *(short *)(joystick + 0x2d4) = 0;
    *(short *)(joystick + 0x2d6) = 0;
    *(short *)(joystick + 0x2d8) = 0;
    *(unsigned int *)(joystick + 0x18) &= ~2;
    *(unsigned int *)(joystick + 0x18) &= ~4;
}

/* SF3 unit: i_joystick_fade_cb | iJoystickFadeCB */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_joystick_fade_cb.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iJoystickFadeCB(void)
{
    SysStatePop();
    SysHalt(5);
}

/* SF3 unit: joystick_process | JoystickProcess */
#include "sf3/recovered.h"

/* JoystickProcess: SF2 SYPHON.MAP name (SF2 main c7c3889 src/recovered/sf2_joystick_process.c, blob dbc249a7;
 * opcode shape identical in SF3). SF3 shifts (claude match-main round 11): player info joystick record +244 (SF2 +220),
 * camera +248 (+224), display +240 (+216), pause guard +540 (+516); interface mode field +104 (+100) with scope mode 14
 * (13). gSystemState / gExeTick declared here (SF2 header); D_80121E38, D_801223D4 and D_801223EC are the SF3 globals SF2
 * names skipTicks, demoFlag and demoData. No register variables, asm statements or volatile.
 */
/* Keep the tagged-bit helper on the declaration line for single-function extraction. */
static inline int32_t joyBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1u << (index & 0x1f); return (bits[word] & mask) != 0; } void JoystickProcess(uint8_t *obj)
{
    typedef struct {
        int press, release;
        uint8_t once, pad[3];
        uint32_t delay, ticks;
        int16_t timer, id;
    } Button;
    typedef struct {
        int8_t x, y, z, pad;
        int16_t buttons;
    } Demo;
    typedef struct {
        uint8_t port, pad[7];
        int mode, last;
        Button *buttons;
        uint8_t lock, noPause;
        uint16_t previous;
    } Joy;
    extern int32_t gSystemState[];
extern uint32_t gExeTick;
extern uint16_t D_80121E38;
    extern int gDemoJoyIndex;
    extern uint8_t D_801223D4[], gPlayerRadioFlag[];
    extern Demo *D_801223EC;
    extern uint8_t *gPlayerInfo[], *gOtherPlayerInfo[];
    extern int32_t EGSDeviceControllerRead(void *, uint32_t);
    extern void srand(unsigned);
    extern void PlayerConfirmOrders(void);
    extern void CASRequestAction(int, int);
    extern void iJoystickFadeCB(void);
    extern void iJoystickRelTimerCB(short *);
    extern void iJoystickHandleDirectionalInput(uint8_t *, const uint8_t *);
    extern int iJoystickDoWeaponSel(uint8_t *);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define U(o, n) (*(uint16_t *)((o) + (n)))
#define DOWN(n) joyBit(&buttons, n)
#define LAST(n) joyBit(&joy->previous, n)
    uint8_t *input;
    uint16_t buttons;
    Joy *joy = 0;
    int port = 0, old, i;
    uint8_t *camera;
    if (obj) {
        joy = (Joy *)P(P(obj, 32), 244);
        if (joy)
            port = joy->port;
    }
    EGSDeviceControllerRead(&input, port);
    buttons = U(input, 4);
    if (*gSystemState == 3) {
        if (D_80121E38++ > 40 && (DOWN(6) || buttons == 2048)) {
            D_80121E38 = 0;
            SysStopMovie();
        }
        return;
    }
    if (!obj || !joy || *gSystemTick < 4)
        return;
    camera = P(P(obj, 32), 248);
    old = joy->mode;
    if (*D_801223D4) {
        Demo *d;
        int index;
        int y;
        if (!D_801223EC)
            return;
        if (gDemoJoyIndex == -1) {
            gDemoJoyIndex = 0;
            srand(1);
        }
        index = gDemoJoyIndex;
        d = (Demo *)(index * sizeof(Demo) + (uintptr_t)D_801223EC);
        if (d->buttons == -1 || U(input, 4) || H(P(obj, 24), 6) < 6) {
            int display;
            uint8_t *p = P(obj, 32);
            *D_801223D4 = 0;
            D_801223EC = 0;
            display = W(p, 240);
            gDemoJoyIndex = -1;
            InterfaceForceOff(display, 0);
            TextInitialize(0);
            SysStall(0, 7, (SfAddress)iJoystickFadeCB);
            return;
        }
        H(input, 4) = d->buttons;
        W(input, 12) = d->x;
        y = d->y;
        gDemoJoyIndex = index + 1;
        W(input, 16) = y;
        W(input, 20) = d->z;
        input[2] = 0;
    }
    if (*gPlayerRadioFlag) {
        if (D_80121E38++ > 40 && buttons != joy->previous) {
            if (buttons > joy->previous && DOWN(6)) {
                D_80121E38 = 0;
                PlayerConfirmOrders();
            } else if (buttons != joy->previous && buttons < joy->previous)
                joy->previous = buttons;
        }
        return;
    }
    if (joy->mode == 5 && W(camera, 308) == 17) {
        if (D_80121E38++ > 40 && buttons && buttons != joy->previous) {
            if (buttons > joy->previous && DOWN(6)) {
                int id = H((uint8_t *)GameCameraGetPrimaryGobj(camera), 2);
                SysPostMessage(43, 4, id, id, 0, 0, 0, 0);
                D_80121E38 = 0;
            } else if (buttons < joy->previous)
                joy->previous = buttons;
        } else
            joy->previous = buttons;
    } else
        D_80121E38 = 0;
    iJoystickHandleDirectionalInput(obj, input);
    if (joy->mode == 5 || joy->lock)
        return;
    if (W(P(P(obj, 32), 240), 104) == 14 && DOWN(4))
        return;
    /* A counter of 666 marks a press that has already fired. */
    for (i = 0; i < 16; i++) {
        Button *b = &joy->buttons[i];
        if (DOWN(i)) {
            if (b->once && LAST(i) && b->delay < b->ticks)
                continue;
            if (!b->delay || (b->ticks >= b->delay && b->ticks != 666)) {
                b->ticks = 666;
                b->timer = -(b->timer < 0 ? -b->timer : b->timer);
                CASRequestAction(H(obj, 2), b->press);
            } else if (b->ticks != 666)
                ++b->ticks;
        } else if (LAST(i)) {
            if (!b->delay || b->ticks >= b->delay) {
                if (b->timer) {
                    b->timer = b->timer < 0 ? -b->timer : b->timer;
                    joy->buttons[i].id = H(obj, 2);
                    EGSDisplayQueueInterrupt((SfAddress)iJoystickRelTimerCB, b->timer,
                                             (SfAddress)&joy->buttons[i]);
                } else
                    CASRequestAction(H(obj, 2), b->release);
            }
            b->ticks = 0;
        }
    }
    if (old == 6)
        iJoystickDoWeaponSel(obj);
    if (joy->mode != 5 &&
        (!gMultiPlayerFlag || (H(P(*gPlayerInfo, 24), 8) > 0 && P(*gPlayerInfo, 16)[12] != 6 &&
                               P(*gOtherPlayerInfo, 16)[12] != 6 && H(P(*gOtherPlayerInfo, 24), 8) > 0)) &&
        ((DOWN(11) && !LAST(11) && !W(P(obj, 32), 540)) || (input[0] == 255 && *gSystemState != 3)) &&
        !*D_801223D4 && !joy->noPause && gExeTick > 10) {
        joy->previous = buttons | 2048;
        SysStatePush(7);
    } else
        joy->previous = buttons;
    joy->last = joy->mode;
#undef P
#undef W
#undef H
#undef U
#undef DOWN
#undef LAST
}

/* SF3 unit: joystick_set_mode | JoystickSetMode */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_joystick_set_mode.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

int JoystickSetMode(char *joy, int mode)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    struct btn { int f[4]; int value; int f5; };
    extern struct btn mJoyBtnInfo[][8][16];
    int player;
    int old = *(int *)(joy + 8);
    int i;
    player = *(char **)(joy + 4) == gPlayerInfo[0].gobj ? 0 : *(char **)(joy + 4) == gPlayerInfo[1].gobj ? 1 : -1;
    *(int *)(joy + 8) = mode;
    *(struct btn **)(joy + 16) = mJoyBtnInfo[player][mode];
    for (i = 0; i < 16; i++)
        (*(struct btn **)(joy + 16))[i].value = mJoyBtnInfo[player][old][i].value;
    return old;
}

/* SF3 unit: joystick_deactivate | JoystickDirInputDeactivate */
#include "sf3/recovered.h"

void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    *(uint32_t *)(input + 0x1fc) = value;
    input[0x200] = state;
}

/* SF3 unit: joystick_dir_deactivated | JoystickIsDirInputDeactivated */
#include "sf3/recovered.h"

int32_t JoystickIsDirInputDeactivated(const uint8_t *object)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    const uint8_t *input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xf4);
    int32_t result = 0;
    if (*(const uint32_t *)(input + 0x1fc) ||
        input[0x200] == 1 ||
        *(const uint32_t *)(input + 8) == 5 ||
        *(const uint32_t *)(input + 8) == 7 ||
        !(uint8_t)iJoystickGobjShouldAllowTurning(object) ||
        input[0x14] == 1)
        result = 1;
    return result;
}

/* SF3 unit: joystick_pure_strafe | JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall */
#include "sf3/recovered.h"

uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    register const uint8_t *input __asm__("$5") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xf4);
    register uint32_t matched __asm__("$6") = 0;
    if (*(const uint32_t *)(input + 8) != 5 &&
        *(const uint32_t *)(input + 0x1f4) - 2u < 2u) {
        const uint8_t *action =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x10);
        uint8_t state = action[0x0c];
        if (state == 1 || state == 2 || state == 9) {
            const uint8_t *movement =
                (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
            if (!(*(const uint32_t *)(movement + 0x154) & 0x04000000)) {
                matched = 1;
            }
        }
    }
    return matched;
}

/* SF3 unit: joystick_strafe | JoystickGobjIsStrafeKeyPressedAndInPureStrafe */
#include "sf3/recovered.h"

int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(const uint8_t *object)
{
    const uint8_t *state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    register const uint8_t *movement __asm__("$4") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(state + 0xf4);
    register int32_t result __asm__("$3") = 0;
    if (movement[0x1a]) {
        register uint32_t mode __asm__("$2") =
            *(const uint32_t *)(movement + 0x1f4);
        result = (mode - 2u) < 2u;
    }
    return result;
}

/* SF3 unit: joystick_retreat | JoystickGobjIsInFullRetreat JoystickGobjIsInRetreat */
#include "sf3/recovered.h"

extern SfAddress sf3_joystick_actor_0;
extern SfAddress sf3_joystick_actor_1;

int32_t JoystickGobjIsInRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf3_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf3_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xf4);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t JoystickGobjIsInFullRetreat(const uint8_t *object)
{
    register int32_t result __asm__("$2");
    if ((SfAddress)(uintptr_t)object == sf3_joystick_actor_0 ||
        (SfAddress)(uintptr_t)object == sf3_joystick_actor_1) {
        const uint8_t *owner = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(object + 0x20);
        const uint8_t *input = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(owner + 0xf4);
        result = *(const uint32_t *)(input + 0x1ec) >= 2u;
    } else {
        result = 0;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

/* SF3 unit: joystick_fast_walk_back | JoystickGobjIsInFastWalkBack */
#include "sf3/recovered.h"

extern SfAddress sf3_joystick_actor_0;
extern SfAddress sf3_joystick_actor_1;

int32_t JoystickGobjIsInFastWalkBack(const uint8_t *object)
{
    const uint8_t *state, *owner;
    register const uint8_t *input __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    uint32_t retreat;
    if ((SfAddress)(uintptr_t)object != sf3_joystick_actor_0 &&
        (SfAddress)(uintptr_t)object != sf3_joystick_actor_1)
        goto no_walk;
    state = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x10);
    if (state[0x0c] != 1)
        goto no_walk;
    retreat = (uint8_t)JoystickGobjIsInFullRetreat(object);
    __asm__("" : "=r"(retreat) : "0"(retreat));
    if (!retreat)
        goto no_walk;
    owner = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(object + 0x20);
    input = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(owner + 0xf4);
    type = input[0x211];
    expected = 2;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_walk;
    result = 1;
    goto done;
no_walk:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

/* SF3 unit: joystick_gobj_should_collide_with_edges | JoystickGobjShouldCollideWithEdges */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800519A8 (676 bytes). JoystickGobjShouldCollideWithEdges: SF2 prototype SYPHON.MAP name (PSRM0135.10,
 * 0x8004FC90). Port of SF2 JoystickGobjShouldCollideWithEdges (zm2283145/Syphon-Filter-2-Decomp-Project branch
 * claude/sf2-match-main 96394ab, src/recovered/sf2_claude_main_r15.c, SF2 0x80050448, 676 bytes, all opcodes equal)
 * with the SF3 layout shift only: the gobj sub-object joystick pointer is at +0xF4 (SF2 +0xDC). for a player gobj
 * (gPlayerInfo / player-2 record gobj): edge collision applies when the movement type byte (+0x10 -> +0xC) is 10, 12
 * or 2 (or 1 with camera byte +0x211 == 2), when type bits 0x29/0x28/0x0F are set, or when bit 0x21 is set and the
 * type is not 4, bits 0x0C/0x20 are clear and camera word +0x18 has no bit 8; then it is refused while fast-walking
 * back, while flag 0x80 of the +0xC record is set with its +0x24 above -94662, while flag 0x20000 or 0x20000000 is
 * set, or when the type is 9 or 6. Bit tests use the tagged bit-array statement-expression macro (pointer low bits add
 * 8 per tag step). Fresh C */
int32_t JoystickGobjShouldCollideWithEdges(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        uint32_t one_ = 1; \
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
    extern uint8_t *sfEdgePlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfEdgePlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t sfFastWalkBack(uint8_t *gobj) __asm__("JoystickGobjIsInFastWalkBack");
    uint8_t *type;
    uint8_t *cam;
    uint8_t t;
    uint32_t flags;

    if (gobj != sfEdgePlayer1 && gobj != sfEdgePlayer2)
        return 0;
    type = *(uint8_t **)(gobj + 0x10);
    t = type[0xc];
    cam = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf4);
    if (t == 10 || BIT_ARRAY_TEST(type, 0x29) || BIT_ARRAY_TEST(type, 0x28) || BIT_ARRAY_TEST(type, 0xf)
        || t == 12 || t == 2 || (t == 1 && cam[0x211] == 2)
        || (BIT_ARRAY_TEST(type, 0x21) && t != 4 && !BIT_ARRAY_TEST(type, 0xc) && !BIT_ARRAY_TEST(type, 0x20)
            && !(*(int32_t *)(cam + 0x18) & 8))) {
        if (sfFastWalkBack(gobj))
            return 0;
        flags = *(uint32_t *)(*(uint8_t **)(gobj + 0xc) + 0x154);
        if ((flags & 0x80) && *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0x24) > -94662)
            return 0;
        if (flags & 0x20000)
            return 0;
        t = (*(uint8_t **)(gobj + 0x10))[0xc];
        if (t != 9 && t != 6 && !(flags & 0x20000000))
            return 1;
    }
    return 0;
#undef BIT_ARRAY_TEST
}

/* SF3 unit: joystick_gobj_alter_hip_motion | JoystickGobjAlterHipMotion */
/* SF3 MAIN 0x80051C4C (772 bytes). JoystickGobjAlterHipMotion: SF2 prototype SYPHON.MAP name by position (just
 * after JoystickGobjShouldCollideWithEdges). For a player gobj (gPlayerInfo / player-2 record) it scales the stick
 * value at +8: with joystick mode (+0xF4 block +0x1EC) 2 or more it negates it unless fast-walking back, or doubles and
 * negates it when type bit 2 is set; otherwise it takes 3/4 for type bit 0x24 or 3/2 for movement byte 1 with bit 2.
 * Then, for movement byte 1 with bit 3 and no bit 0x24, it limits the hip speed (+0x20C) by
 * (0x155555 - |vy|) / 341 of the +0xC record's +0xA0 vector (clamped at zero against the clear bit-test result)
 * and multiplies the stick by it with EGSMathFIXMul. Fresh C from the SF3 disassembly. Keys: abs() folds to the
 * single abssi2 pattern, the result is a copy of the limit, and one documented local register hint (no
 * instructions) keeps the limit read in $9 to fix the leftover allocation order. */
#include <stdint.h>

typedef struct {
    int32_t vx;
    int32_t vy;
    int32_t vz;
    int32_t pad;
} SfHipVec;

extern uint8_t *gPlayerInfo;
extern uint8_t *sf_gPlayer2Info;
extern uint8_t JoystickGobjIsInFastWalkBack(uint8_t *gobj);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);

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
        bits_[word_] & mask_; \
    })

void JoystickGobjAlterHipMotion(uint8_t *gobj, uint8_t *stick)
{
    uint8_t *joy;
    uint8_t *type;
    int32_t bit;
    int32_t lim;
    register int32_t max __asm__("$9");
    int32_t a;
    SfHipVec v;

    if (gobj != gPlayerInfo && gobj != sf_gPlayer2Info)
        return;
    joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf4);
    if (*(uint32_t *)(joy + 0x1ec) >= 2) {
        if (!JoystickGobjIsInFastWalkBack(gobj))
            *(int32_t *)(stick + 8) = -*(int32_t *)(stick + 8);
        else if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 0x10), 2))
            *(int32_t *)(stick + 8) = -(*(int32_t *)(stick + 8) * 2);
    } else {
        uint8_t *cur = *(uint8_t **)(gobj + 0x10);

        if (BIT_ARRAY_TEST(cur, 0x24))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 4;
        else if (cur[0xc] == 1 && BIT_ARRAY_TEST(cur, 2))
            *(int32_t *)(stick + 8) = *(int32_t *)(stick + 8) * 3 / 2;
    }
    type = *(uint8_t **)(gobj + 0x10);
    bit = BIT_ARRAY_TEST(type, 0x24);
    if (!bit && type[0xc] == 1 && BIT_ARRAY_TEST(type, 3)) {
        max = *(int32_t *)(joy + 0x20c);
        v = *(SfHipVec *)(*(uint8_t **)(gobj + 0xc) + 0xa0);
        lim = (0x155555 - __builtin_abs(v.vy)) / 341;
        lim &= -(lim > bit);
        a = max;
        if (lim < a)
            a = lim;
        *(int32_t *)(stick + 8) = EGSMathFIXMul(*(int32_t *)(stick + 8), a);
    }
}

/* SF3 unit: joystick_gobj_get_intended_climb_dir | JoystickGobjGetIntendedClimbDir */
#include "sf3/recovered.h"

void JoystickGobjGetIntendedClimbDir(uint8_t *gobj, int32_t *out, uint8_t flag)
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

    struct v4 { int32_t v[4]; };
    extern struct v4 sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *st = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 244);
    struct v4 dir = sf_joystick_climb_dir_default_8010a3d0;
    uint8_t *bits = *(uint8_t **)(gobj + 16);

    if ((uint32_t)(bits[12] - 1) < 2 && !BIT_ARRAY_TEST(bits, 15) && !BIT_ARRAY_TEST(bits, 23) && !flag) {
        dir.v[0] = *(int16_t *)(st + 724);
        dir.v[1] = *(int16_t *)(st + 726);
        dir.v[2] = *(int16_t *)(st + 728);
    }
    if (dir.v[0] == 0 && dir.v[1] == 0 && dir.v[2] == 0) {
        int16_t *m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir.v[0] = m[2];
        dir.v[1] = m[5];
        dir.v[2] = m[8];
        dir.v[1] = -dir.v[1];
    }
    *(struct v4 *)out = dir;
}

/* SF3 unit: joystick_allow_turning | iJoystickGobjShouldAllowTurning */
#include "sf3/recovered.h"

/* Bit numbering follows the byte pointer even when it is unaligned. */
#define SF_BITFIELD_TEST(flags_, bit_) \
    __extension__ ({ \
        const uint8_t *sf_flags = (flags_); \
        uint32_t sf_offset = (uint32_t)(uintptr_t)sf_flags & 3u; \
        uint32_t sf_address = (uint32_t)(uintptr_t)sf_flags; \
        int32_t sf_bit, sf_word, sf_index; \
        uint32_t sf_mask; \
        sf_bit = (bit_); \
        if (sf_offset) { \
            sf_bit += sf_offset << 3; \
            sf_address &= ~3u; \
        } \
        sf_word = sf_bit >> 5; \
        sf_index = sf_bit & 31; \
        sf_mask = 1u << sf_index; \
        ((const uint32_t *)(uintptr_t)sf_address)[sf_word] & sf_mask; \
    })

int32_t iJoystickGobjShouldAllowTurning(const uint8_t *object)
{
    const uint8_t *flags = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    register const uint8_t *current __asm__("$2");
    register uint32_t type __asm__("$3");
    register uint32_t expected __asm__("$2");
    register int32_t result __asm__("$2");
    if (flags[0x0c] == 5)
        goto no_turn;
    if (SF_BITFIELD_TEST(flags, 29) &&
        !SF_BITFIELD_TEST(flags, 41) &&
        !SF_BITFIELD_TEST(flags, 40))
        goto no_turn;
    current = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(object + 0x10);
    type = current[0x0c];
    expected = 16;
    __asm__("" : "=r"(expected) : "0"(expected), "r"(type));
    if (type == expected)
        goto no_turn;
    result = 1;
    goto done;
no_turn:
    result = 0;
done:
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

/* SF3 unit: i_joystick_is_there_any_directional_input | iJoystickIsThereAnyDirectionalInput */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_is_there_any_directional_input.c with SF3 field offsets/constants (220->244); names from the SF2 SYPHON.MAP. */

int iJoystickIsThereAnyDirectionalInput(uint8_t *joy)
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

    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 244) + 96);
    uint8_t *state = *(uint8_t **)(joy + 16);
    int i;
    if (state[12] == 9)
        return 1;
    if (BIT_ARRAY_TEST(state, 10))
        return 1;
    for (i = 0; i < 4; i++) {
        if (dirs[i].x || dirs[i].y || dirs[i].z)
            return 1;
    }
    return 0;
}

/* SF3 unit: i_joystick_update_strafe_dir | iJoystickUpdateStrafeDir */
#include "sf3/recovered.h"

void iJoystickUpdateStrafeDir(uint8_t *joy, uint8_t *buttons)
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

    typedef struct {
        uint8_t pad0[24];
        uint32_t b0 : 5;
        uint32_t left : 1;
        uint32_t right : 1;
        uint32_t b7 : 1;
        uint8_t prevDir;
        uint8_t dir;
        uint8_t pad2[13];
        int32_t rightButton;
        int32_t leftButton;
    } StrafeState;
    StrafeState *st = *(StrafeState **)(*(uint8_t **)(joy + 32) + 244);
    uint8_t wasLeft;
    uint8_t wasRight;

    st->prevDir = st->dir;
    wasLeft = st->left;
    wasRight = st->right;
    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 240) + 2852) <= 0) {
        uint8_t *bits = buttons + 4;
        st->left = BIT_ARRAY_TEST(bits, st->leftButton);
        st->right = BIT_ARRAY_TEST(bits, st->rightButton);
    } else {
        st->left = 0;
        st->right = 0;
    }
    if (st->left && st->right) {
        if (st->dir == 3 || st->dir == 4) {
            st->dir = 1;
        } else if (!wasLeft) {
            st->dir = 1;
        } else if (!wasRight) {
            st->dir = 2;
        }
    } else if (st->left) {
        st->dir = 1;
    } else if (st->right) {
        st->dir = 2;
    } else {
        st->dir = 0;
    }
}

/* SF3 unit: joystick_rescale_directional_input | iJoystickRescaleDirectionalInput */
/* SF3 MAIN 0x80052424: ported from SF2 src/recovered/sf2_sweep_round13.c (sf_func_80050EC4) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* iJoystickRescaleDirectionalInput: Builds a steering vector: scales the input by 4096 with Y cleared, then shrinks it by the object's radius relative to its modulus; otherwise returns a sign-based diagonal or axis vector. */
void iJoystickRescaleDirectionalInput(uint8_t *obj, int32_t *in, int32_t flag, int32_t *out) {
    int32_t mod;
    int32_t r;
    int32_t d;
    int32_t k;
    int32_t s;
    /* Register hint: retail keeps the second sign in a1 (in is dead by then); emits no instructions. */
    register int32_t t __asm__("$5");
    int32_t x;
    int32_t h;

    if (flag & 0xFF) {
        h = *(int16_t *)(obj + 0x5E);
        out[0] = in[0] << 12;
        out[1] = in[1] << 12;
        out[2] = in[2] << 12;
        out[1] = 0;
        r = h * 0x7F;
        EGSMath_VectorModulus((int32_t)out, (int32_t)&mod);
        if (r >= mod) {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
            return;
        }
        if (mod > 0x7EFFF) {
            GTEMath_VectorNormal((int32_t)out, (int32_t)out);
            return;
        }
        d = mod - r;
        k = EGSMathFIXMul(mod, 0x7F000 - r);
        out[0] = EGSMathFIXMul(out[0], d);
        out[1] = out[1];
        out[2] = EGSMathFIXMul(out[2], d);
        out[0] = EGSMathFIXDiv(out[0], k);
        out[1] = out[1];
        out[2] = EGSMathFIXDiv(out[2], k);
        return;
    }
    out[1] = 0;
    if (in[0] != 0 && in[2] != 0) {
        s = 1; if (in[0] <= 0) s = in[0] >> 31;
        out[0] = s * 0xB50;
        t = 1; if (in[2] <= 0) t = in[2] >> 31;
        out[2] = t * 0xB50;
    } else {
        x = in[0]; if (x > 0) x = 1; else x >>= 31;
        out[0] = x << 12;
        x = in[2]; if (x > 0) x = 1; else x >>= 31;
        out[2] = x << 12;
    }
}

/* SF3 unit: i_joystick_handle_directional_input_deactivation | iJoystickHandleDirectionalInputDeactivation */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_joystick_handle_directional_input_deactivation.c; names from the SF2 SYPHON.MAP. */

void iJoystickHandleDirectionalInputDeactivation(uint8_t *joy)
{
    struct dir { int a, b, x, y, z, c, d; };
    struct dir *dirs = *(struct dir **)(joy + 96);
    int i;
    if (joy[512] == 1) {
        joy[512] = 0;
        for (i = 0; i < 4; i++) {
            if (dirs[i].x || dirs[i].y || dirs[i].z) {
                joy[512] = 1;
                break;
            }
        }
    }
    if ((unsigned char)JoystickIsDirInputDeactivated(*(uint8_t **)(joy + 4))) {
        for (i = 0; i < 4; i++) {
            dirs[i].x = 0;
            dirs[i].y = 0;
            dirs[i].z = 0;
        }
        joy[26] = 0;
    }
    if (*(int *)(joy + 508) > 0)
        *(int *)(joy + 508) -= 1;
}

/* SF3 unit: i_joystick_modify_virtual_stick_destination | iJoystickModifyVirtualStickDestination */
#include <stdint.h>

/* iJoystickModifyVirtualStickDestination: SF2 prototype SYPHON.MAP name (same 688-byte routine
 * before iJoystickHandleBothStrafeKeysPressed in both games). Refreshes the four virtual-stick
 * button records from the current control map (unless locked by bit 7), collects the active
 * destination bits, then walks the destination list from the current entry to the first one whose
 * bit is set and stores its value as the new destination. Field names are guesses. */
static inline uint8_t sfBitTest(uint32_t *bits, int32_t index)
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

typedef struct { int32_t id; int32_t bit; int32_t value; } DestEntry;
typedef struct { int32_t a; int32_t b; uint8_t pad8[16]; int32_t map; } StickButton;

typedef struct {
    uint8_t pad0[96];
    StickButton *buttons;
    uint8_t pad100[360];
    int32_t *maps;
    DestEntry *list;
    DestEntry *table;
    int32_t tableIdx;
    uint32_t active[1];
    uint8_t pad480[100];
    int32_t mapIdx;
    int32_t prevDest;
    int32_t dest;
} JoyState;

void iJoystickModifyVirtualStickDestination(uint8_t *gobj)
{
    uint32_t bits[1];
    JoyState *js = *(JoyState **)(*(uint8_t **)(gobj + 32) + 244);
    StickButton *b = js->buttons;
    int32_t *map = (int32_t *)((uint8_t *)js->maps + js->mapIdx * 32);
    DestEntry *list;
    int i;
    int j;
    int k;
    int e;
    int w;
    int32_t idx;

    for (i = 0; i < 4; i++) {
        int32_t *src = map + b[i].map * 2;
        if (!sfBitTest((uint32_t *)&b[i].a, 7))
            b[i].a = src[0];
        if (!sfBitTest((uint32_t *)&b[i].b, 7))
            b[i].b = src[1];
    }
    idx = js->tableIdx;
    bits[0] = 0;
    js->prevDest = js->dest;
    for (j = 0; j < 19; j++) {
        if (sfBitTest(js->active, j)) {
            int32_t n = js->table[idx].value;
            uint32_t *p = bits;
            int32_t word;

            if ((uint32_t)bits & 3) {
                n += ((uint32_t)bits & 3) << 3;
                p = (uint32_t *)((uint32_t)bits & ~3u);
            }
            word = n >> 5;
            n &= 0x1f;
            p[word] |= 1 << n;
        }
    }
    list = js->list;
    for (k = 0; (e = list[k].id) != js->mapIdx; k++) {
        if (e == -1)
            break;
    }
    if (e != js->mapIdx)
        return;
    w = list[k].bit;
    while (!sfBitTest(bits, w) && w != -1) {
        if (e != js->mapIdx)
            return;
        k++;
        e = list[k].id;
        w = list[k].bit;
    }
    if (e != js->mapIdx)
        return;
    js->dest = list[k].value;
}

/* SF3 unit: joystick_modify_virtual_stick_turn | iJoystickModifyVirtualStickTurn */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800529A0. Own SF3 C reconstruction (draft from claude/sf3-main-a, finished with one register hint).
 * iJoystickModifyVirtualStickTurn: SF2 prototype SYPHON.MAP name (shape ratio 1.000) (284 bytes in both games). While either stick
 * mode (+256/+260) is 0 or 2 and a turn vector is pending (+220), drops the turn when its angle is well inside the
 * dead band (|ratan2| between the limit 227/284 and 2048 - limit); otherwise, when the stick shares the turn's id,
 * re-normalises the stick vector (+160) and releases it, then clears the pending turn. Field names are guesses. */
void iJoystickModifyVirtualStickTurn(uint8_t *joy)
{
    extern int ratan2(int y, int x);
    int32_t *turn = (int32_t *)(joy + 220);
    /* Register hint (SF1-derived technique): retail keeps the stick vector in s1. */
    register int32_t *stick __asm__("$17") = (int32_t *)(joy + 160);
    int32_t mode = *(int32_t *)(joy + 256);
    int32_t lim;
    int32_t a;

    if (mode == 0 || mode == 2 || (mode = *(int32_t *)(joy + 260)) == 0 || mode == 2) {
        if (turn[0] == 0)
            return;
        lim = 284;
        if (*(int32_t *)(joy + 472) == 0)
            lim = 227;
        a = __builtin_abs(ratan2(turn[0], turn[2]));
        if (a > lim && a < 2048 - lim)
            return;
        if (stick[9] == turn[9]) {
            stick[0] = 0;
            GTEMath_VectorNormal((uint32_t *)stick, (uint32_t *)(stick + 4));
            stick[8] = stick[2];
            stick[9] = -1;
        }
        turn[0] = 0;
        turn[1] = 0;
        turn[2] = 0;
        turn[4] = 0;
        turn[5] = 0;
        turn[6] = 0;
        turn[8] = 0;
        turn[9] = -1;
        turn[10] = -1;
    }
}
/* SF3 unit: joystick_set_camtroller_mode_strafe | JoystickSetCamtrollerModeStrafe */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_strafe.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeStrafe(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 1, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_hang | JoystickSetCamtrollerModeHang */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_hang.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeHang(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 6, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_target | JoystickSetCamtrollerModeTarget */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_target.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeTarget(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 2, -1, enable ? joystick : 0, enable ? target : 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_elevator | JoystickSetCamtrollerModeElevator */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_elevator.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeElevator(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 3, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_fixed_position | JoystickSetCamtrollerModeFixedPosition */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_fixed_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 4, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_taser | JoystickSetCamtrollerModeTaser */
#include <stdint.h>
#include <stddef.h>

/* Same shape as the SF2-derived camtroller mode setters; mode 7. */
void JoystickSetCamtrollerModeTaser(int joystick, unsigned char enable, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 7, -1, enable ? target : 0, enable ? joystick : 0, 0, 0, 0, enable, arg);
}
/* SF3 unit: joystick_set_camtroller_mode_look | JoystickSetCamtrollerModeLook */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_look.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeLook(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 9, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_aim | JoystickSetCamtrollerModeAim */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_aim.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeAim(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 10, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_sniper | JoystickSetCamtrollerModeSniper */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_sniper.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeSniper(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 11, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_grenade | JoystickSetCamtrollerModeGrenade */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_grenade.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeGrenade(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 12, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_parachute | JoystickSetCamtrollerModeParachute */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_parachute.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeParachute(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 8, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_radio | JoystickSetCamtrollerModeRadio */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_radio.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeRadio(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 14, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_interaction | JoystickSetCamtrollerModeInteraction */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_interaction.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeInteraction(int joystick, unsigned char enable, int object, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 13, -1, enable ? object : 0, 0, position, 0, target, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_scripted | JoystickSetCamtrollerModeScripted */
#include <stdint.h>
#include <stddef.h>

/* Same shape as the SF2-derived camtroller mode setters; mode 18. */
void JoystickSetCamtrollerModeScripted(int joystick, unsigned char enable, int first, int second, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 18, -1, enable ? first : 0, enable ? second : 0, 0, 0, 0, enable, arg);
}
/* SF3 unit: joystick_set_camtroller_mode_death_freeze | JoystickSetCamtrollerModeDeathFreeze */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_death_freeze.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeDeathFreeze(int joystick, unsigned char a, int b, int c, unsigned char d)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 15, -1, 0, 0, 0, b, c, a, d);
}

/* SF3 unit: joystick_set_camtroller_mode_death_fixed_position | JoystickSetCamtrollerModeDeathFixedPosition */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_death_fixed_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeDeathFixedPosition(int joystick, unsigned char enable, int position, int target, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 16, -1, enable ? joystick : 0, 0, position, 0, target, enable, arg);
}

/* SF3 unit: joystick_set_camtroller_mode_death_circle | JoystickSetCamtrollerModeDeathCircle */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_joystick_set_camtroller_mode_death_circle.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void JoystickSetCamtrollerModeDeathCircle(int joystick, unsigned char enable, unsigned char arg)
{
    extern void JoystickSetCamtrollerMode(int, int, int, int, int, int, int, int, int, int);
    JoystickSetCamtrollerMode(joystick, 17, -1, enable ? joystick : 0, 0, 0, 0, 0, enable, arg);
}

