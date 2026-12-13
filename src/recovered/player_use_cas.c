/* Adapted from SF2 player_use_cas.c and SF1 demo_map_matches.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

/* CAS callback for player use events. The object and player views describe the
 * fields read by the retail executable. */
void PlayerUseCAS(int16_t id, uint32_t action)
{
    typedef struct {
        uint8_t bytes[12];
        uint8_t active;
    } Cas;
    typedef struct {
        uint8_t pad[56];
        int32_t stance;
    } Stance;
    typedef struct {
        uint8_t pad[340];
        uint32_t edgeFlags;
        Stance *state;
    } Move;
    typedef struct {
        uint8_t pad[168];
        int32_t current, saved;
    } Inventory;
    typedef struct {
        uint8_t pad[60];
        Inventory inv;
        uint8_t gap[4];
        int32_t screen;
        uint8_t *control, *camera;
        uint8_t slot[288];
        int32_t sniper;
    } Player;
    typedef struct {
        int16_t pad, id;
        uint8_t gap[8];
        Move *move;
        Cas *cas;
        uint8_t rest[12];
        Player *player;
        uint8_t unknown[2], type;
    } Obj;
    typedef struct {
        uint8_t pad[42];
        uint8_t type;
        uint8_t gap[5];
        int32_t ref;
        uint8_t rest[20];
        int16_t camera, pad2;
    } Info;
    extern Obj *gPlayerInfo, *sf_gPlayer2Info;
    /* Only the leading level halfword of gSysInfo is read here. */
    extern int16_t gSysInfo, particleTaserState;
    extern uint8_t gMissionFailed;
    extern void WeaponFlameThrower(uint8_t *, uint8_t);
    extern void CASRequestAction(int, int);
    extern int32_t UseGetFirstObjIDMsgID(int32_t, int32_t *, int32_t *);
    extern void SysSoundClearQueuedInterrupt(void);
    extern void LevelRemoveContactMeiXingMsgForRadio(void);
    extern void WeaponSelect(uint8_t *, int, int);
    extern uint8_t PickupObjectIsNotMaxed(int32_t, int32_t);
    extern void PickupObjectOpenCrate(uint32_t, int32_t);
    extern uint32_t SniperModeHasNoZoomScope(const uint8_t *);
    extern int32_t FriendlyGobjEdgeProcess(uint8_t *, int32_t, uint8_t);
    extern void ObjectTeleportPlayer(uint8_t *, int32_t, int32_t, uint8_t);
    extern void iPlayerUseCamera(uint8_t *, int32_t, int32_t, int32_t);
    extern void JoystickCameraRequestGetBehind(uint8_t *);
    extern void JoystickSetCamtrollerModeFixedPosition(int, unsigned char, int, int, unsigned char);
#define BIT_ARRAY_TEST(ptr, idx)                                \
    ({                                                          \
        uint32_t *bits_ = (uint32_t *)(ptr);                    \
        int32_t index_ = (idx);                                 \
        int32_t word_;                                          \
        uint32_t mask_;                                         \
        uint32_t tag_ = (uintptr_t)bits_ & 3;                   \
        if (tag_) {                                             \
            index_ += tag_ << 3;                                \
            bits_ = (uint32_t *)((uintptr_t)bits_ & ~(uintptr_t)3); \
        }                                                       \
        word_ = index_ >> 5;                                    \
        mask_ = 1u << (index_ & 0x1f);                          \
        (bits_[word_] & mask_) != 0;                            \
    })
    uint8_t started = 0, done = 0, allowed = 0;
    Obj *gobj = (Obj *)(uintptr_t)gGobjArray[id];
    Inventory *inv = &gobj->player->inv;
    int32_t target, msg;
    void *slot;
    int32_t camera;
    Obj *used;
    Cas *cas = gobj->cas;
    if (!BIT_ARRAY_TEST(cas, 20) && cas->active != 2)
        allowed = 1;
    if (inv->current == 25 && action == 0x23) {
        WeaponFlameThrower((uint8_t *)gobj, 0);
        CASRequestAction(id, 0x24);
        return;
    }
    UseGetFirstObjIDMsgID(id, &target, &msg);
    if (gMissionFailed)
        return;
    switch (action) {
    case 0x23:
        if (!BIT_ARRAY_TEST(gobj->cas, 9) && !particleTaserState) {
            if ((uint8_t)SysSoundIsXAQueued() && !(gobj->move->edgeFlags & 128)) {
                SysSoundClearQueuedInterrupt();
                LevelRemoveContactMeiXingMsgForRadio();
                InterfaceSetMode(gobj->player->screen, 11);
                gobj->player->control[20] = 1;
                CASRequestAction(id, 0x24);
                CASRequestAction(id, 0x5c);
                started = 1;
            } else {
                switch (msg) {
                case 0x12:
                    if (allowed) {
                        CASRequestAction(id, 0x2f);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x13:
                    if (allowed) {
                        if (gSysInfo == 5 || gSysInfo == 12)
                            SysPostMessage(0x13, 4, id, target, 0, 0, 0, 0);
                        else
                            CASRequestAction(id, 0x32);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x14:
                    if (PickupObjectIsNotMaxed(gobj->id, target)) {
                        PickupObjectOpenCrate(gobj->id, target);
                        CASRequestAction(id, 0x25);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x15:
                    if (PickupObjectIsNotMaxed(gobj->id, target)) {
                        PickupObjectOpenCrate(gobj->id, target);
                        if (!allowed)
                            CASRequestAction(id, 0x25);
                        else
                            CASRequestAction(id, 0x41);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x16:
                    if (allowed) {
                        CASRequestAction(id, 0x30);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x21:
                    CASRequestAction(id, 0x24);
                    if (target != -1)
                        SysPostMessage(0x21, 3, id, target, -1, 0, 0, 0);
                    started = 1;
                    break;
                case 0x22:
                    CASRequestAction(id, 0x40);
                    started = 1;
                    done = 1;
                    break;
                }
            }
        }
        if (!started && (uint8_t)SniperModeHasNoZoomScope((uint8_t *)gobj)) {
            CASRequestAction(id, 0x24);
            if (!particleTaserState) {
                if (((uint8_t)FriendlyGobjEdgeProcess((uint8_t *)gobj, 4, 0) ||
                     (uint8_t)FriendlyGobjEdgeProcess((uint8_t *)gobj, 21, 0) ||
                     (uint8_t)FriendlyGobjEdgeProcess((uint8_t *)gobj, 6, 0)) && !gobj->player->sniper)
                    CASRequestAction(id, 0x18);
                else {
                    if (gobj->move->state->stance == 6)
                        CASRequestAction(id, 6);
                    CASRequestAction(id, 0x4f);
                }
            }
        } else if (gobj->player->sniper)
            CASRequestAction(id, 0x24);
        break;
    case 0x8f:
        done = 0;
        if (msg && target != -1)
            SysPostMessage((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        CASRequestAction(id, 0x24);
        break;
    case 0x84:
        done = 0;
        if (inv->saved) {
            WeaponSelect((uint8_t *)gobj, inv->saved, 0);
            inv->saved = 0;
        }
        if (msg && target != -1)
            SysPostMessage((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        CASRequestAction(id, 0x24);
        break;
    case 0x2f:
    case 0x32:
    case 0x40:
        done = 1;
        if (msg && target != -1)
            SysPostMessage((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        CASRequestAction(id, 0x24);
        break;
    case 0x25:
    case 0x41:
        done = 1;
        SysPostMessage((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        CASRequestAction(id, 0x24);
        break;
    case 0x31:
        done = 1;
        CASRequestAction(id, 0x24);
        break;
    case 0x24:
        if (!particleTaserState)
            done = 1;
        break;
    default:
        CASRequestAction(id, 0x24);
        break;
    }
    if (done && id != -1 && (gobj == gPlayerInfo || gobj == sf_gPlayer2Info)) {
        slot = gobj->player->slot;
        if (action == 0x23 && target != -1) {
            used = (Obj *)(uintptr_t)gGobjArray[target];
            camera = ((const Info *)gameObjectsInfo)[target].camera;
            if (camera != -1) {
                if (((const Info *)gameObjectsInfo)[camera].type == 0x5b) {
                    ObjectTeleportPlayer((uint8_t *)gobj, camera, used->type != 8 ? -2 : -1, 0);
                    camera = ((const Info *)gameObjectsInfo)[camera].ref;
                }
                if (((const Info *)gameObjectsInfo)[camera].type == 30)
                    iPlayerUseCamera((uint8_t *)gobj, target, (int32_t)(uintptr_t)slot, camera);
            }
            JoystickDirInputDeactivate((uint8_t *)gobj, -1, 0);
        } else {
            JoystickDirInputDeactivate((uint8_t *)gobj, 0, 0);
            if (*(int32_t *)(gobj->player->camera + 308) == 6)
                JoystickCameraRequestGetBehind((uint8_t *)gobj);
            JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)gobj, 0, 0, (int)(uintptr_t)slot, 1);
        }
    }
#undef BIT_ARRAY_TEST
}
