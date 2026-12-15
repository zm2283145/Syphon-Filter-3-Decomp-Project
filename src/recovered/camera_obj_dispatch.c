#include "sf3/recovered.h"

/* CAMERAObjDispatch (SF3 0x80039C18, 2524 bytes; SF2 0x80038DD0 twin, SYPHON.MAP name).
   Ported from SF2 claude/sf2-match-main 4bf8870a sf2_sweep_round37.c with the SF3 changes: a taser shutdown
   (WeaponTaser(player, 0) while particleTaserState is set) before the sniper check, fade start for fade >= 10,
   interface modes 12/11, a fade 5/15 guard in case 43, SF3 state/camera offsets (iface +0xF4, sniper +0x21C,
   camera obj +0x1580, point +0x1D3E); absolute globals through --absolute-externs, jump table at 0x8010C1B8.
   Scripted-camera object messages: 16 starts the cut (or a fade first when the object asks for one), 9 runs the
   path until the camera settles and any quip ends, 17/43 end it, 2 sets the object up. */
void CAMERAObjDispatch(uint8_t *message)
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
        mask_ = 1u << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define NEAR(a, b) ((a) - (b) >= -1 && (a) - (b) <= 1)
    typedef struct SfCoVec { int32_t x; int32_t y; int32_t z; int32_t pad; } SfCoVec;
    typedef struct SfCoParam { int32_t mode; int32_t pad04; SfCoVec value; uint8_t pad18[32]; SfCoVec target; } SfCoParam;
    typedef struct SfCoCtl { uint8_t pad[0x3D0]; SfCoParam eye; } SfCoCtl;
    typedef struct SfCoHealth { uint8_t pad[8]; int16_t hp; } SfCoHealth;
    typedef struct SfCoAnim { uint8_t pad[12]; uint8_t *frame; int32_t unk10; } SfCoAnim;
    typedef struct SfCoObj {
        uint8_t scripted; uint8_t pad01; int16_t id; int32_t partner; SfCoAnim *anim; uint8_t pad0c[12];
        SfCoHealth *health; uint8_t pad1c[10]; uint8_t unk26; uint8_t flags27;
    } SfCoObj;
    typedef struct SfCoInfo {
        int32_t pad00; uint8_t matrix[32]; int32_t unk24; uint8_t pad28[2]; uint8_t type; uint8_t pad2b[5];
        int32_t ref; uint8_t pad34[20]; int16_t other; int16_t fade;
    } SfCoInfo;
    typedef struct SfCoIface { uint8_t pad[20]; uint8_t busy; } SfCoIface;
    typedef struct SfCoState { uint8_t pad[0xF4]; SfCoIface *iface; uint8_t pad2[0x21C - 0xF8]; int32_t sniper; } SfCoState;
    typedef struct SfCoPlayer {
        uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; void *flags; uint8_t pad14[4]; SfCoHealth *health;
        uint8_t pad1c[4]; SfCoState *state;
    } SfCoPlayer;
    typedef struct SfCoCam {
        uint8_t pad[0xA4]; SfCoCtl *ctl; uint8_t pad2[0x1580 - 0xA8]; SfCoObj *obj; SfCoObj *target;
        uint8_t pad3[0x1D3E - 0x1588]; int16_t point;
    } SfCoCam;
    typedef struct SfCoMsg { uint16_t id; uint16_t priority; int32_t from; int32_t to; } SfCoMsg;
    extern SfCoObj **sfCo_gGobjArray __asm__("gGobjArray");
    extern SfCoInfo *sfCo_gameObjectsInfo __asm__("gameObjectsInfo");
    extern SfCoPlayer *sfCo_gPlayerInfo __asm__("gPlayerInfo");
    extern SfCoPlayer *sfCo_sf_gPlayer2Info __asm__("sf_gPlayer2Info");
    extern SfCoCam *sfCo_gPlayerCameraF8 __asm__("gPlayerCameraF8");
    extern uint8_t sfCo_gMissionFailed __asm__("gMissionFailed");
    extern uint8_t sfCo_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern uint8_t sfCo_sf_sys_demo_flag_8011F684 __asm__("sf_sys_demo_flag_8011F684");
    extern uint8_t sfCo_sf_camera_fade_flag_8011f650 __asm__("sf_camera_fade_flag_8011f650");
    extern int32_t sfCo_mScriptedCamInUse __asm__("mScriptedCamInUse");
    extern int32_t sfCo_mFadeGobjID __asm__("mFadeGobjID");
    extern uint8_t sfCo_mFadeCameraFlag __asm__("mFadeCameraFlag");
    extern int32_t sfCo_mStartCamID __asm__("mStartCamID");
    extern void sfCo_iGameCamFadeStartCB(void) __asm__("iGameCamFadeStartCB");
    extern int16_t sfCo_particleTaserState __asm__("particleTaserState");
    extern void sfCo_WeaponTaser(SfCoPlayer *player, int32_t mode) __asm__("WeaponTaser");
    extern void sfCo_iEndScriptedCam(SfCoObj *gobj, uint8_t flag) __asm__("iEndScriptedCam");
    extern void sfCo_PlayerCleanupBeforeNastiness(SfCoPlayer *player) __asm__("PlayerCleanupBeforeNastiness");
    extern void sfCo_CASRequestAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfCo_InterfaceSetMode(int32_t a, int32_t mode) __asm__("InterfaceSetMode");
    extern void sfCo_InterfaceSetDoneCallback(int32_t a, void (*cb)(void)) __asm__("InterfaceSetDoneCallback");
    extern void sfCo_InterfaceForceOff(int32_t a, int32_t b) __asm__("InterfaceForceOff");
    extern void sfCo_UseRemoveUseStringsForScriptCamBegin(int32_t id) __asm__("UseRemoveUseStringsForScriptCamBegin");
    extern void sfCo_JoystickSetCamtrollerModeScripted(SfCoPlayer *player, int32_t on, SfCoObj *obj, SfCoObj *target, int32_t mode) __asm__("JoystickSetCamtrollerModeScripted");
    extern void sfCo_iGameCameraScriptedCamSetupPath(SfCoCam *cam, int32_t a, int32_t reset, int32_t point) __asm__("iGameCameraScriptedCamSetupPath");
    extern uint8_t sfCo_sf_func_80039534(SfCoCam *cam) __asm__("sf_func_80039534");
    extern void sfCo_GameCameraGetCurrentPosition(SfCoCam *cam, SfCoVec *out) __asm__("GameCameraGetCurrentPosition");
    extern void sfCo_GameCameraGetTargetPosition(SfCoCam *cam, SfCoVec *out) __asm__("GameCameraGetTargetPosition");
    extern uint8_t sfCo_SysSoundIsXAPlaying(void) __asm__("SysSoundIsXAPlaying");
    extern void sfCo_SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern SfCoAnim *sfCo_EGSMemMalloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfCo_EGSFrameCreate(uint8_t **frame) __asm__("EGSFrameCreate");
    extern void sfCo_EGSFrameSetMatrix(uint8_t *frame, int32_t ref, uint8_t *matrix) __asm__("EGSFrameSetMatrix");
    extern void sfCo_PathSetupEX_NoMoveInfo(SfCoObj *gobj, int32_t move) __asm__("PathSetupEX_NoMoveInfo");
    SfCoPlayer *player = sfCo_gPlayerInfo;
    SfCoCam *cam = sfCo_gPlayerCameraF8;
    SfCoObj *gobj = sfCo_gGobjArray[((SfCoMsg *)message)->to];
    SfCoObj *target;
    SfCoInfo *infos;
    int32_t ref;
    int32_t ref2;
    int32_t other;
    int32_t other2;
    uint8_t ok;
    uint8_t dead;
    /* FORCED (2 constructs, as in SF2): retail keeps this never-set flag in s4 and tests it once in case 2; the
       register hint (1) and the empty asm use after the test (1) keep it a live s4 value. Natural form: the
       constant is folded (2,508/2,524 bytes, 20 aligned diff lines; hint alone: 3 lines). */
    register uint8_t noMove __asm__("$20") = 0;
    SfCoVec pos;
    SfCoVec tgt;
    SfCoVec eye;
    SfCoVec eyeTarget;

    switch (((SfCoMsg *)message)->id) {
    case 16:
        if (player->health->hp == -1 || sfCo_gMissionFailed != 0) {
            break;
        }
        if (sfCo_gameObjectsInfo[gobj->id].type != 0x4C || gobj->health->hp <= 0 || sfCo_sf_sys_demo_flag_8011F684 != 0) {
            if (gobj->health->hp == -1) {
                sfCo_iEndScriptedCam(gobj, 1);
            }
            break;
        }
        sfCo_PlayerCleanupBeforeNastiness(sfCo_gPlayerInfo);
        if (sfCo_gMultiPlayerFlag != 0) {
            sfCo_PlayerCleanupBeforeNastiness(sfCo_sf_gPlayer2Info);
        }
        if (sfCo_particleTaserState) {
            sfCo_WeaponTaser(player, 0);
        }
        if (player->state->sniper != 0) {
            sfCo_CASRequestAction(sfCo_gPlayerInfo->id, 14);
            if (sfCo_gMultiPlayerFlag != 0) {
                sfCo_CASRequestAction(sfCo_sf_gPlayer2Info->id, 14);
            }
        }
        sfCo_CASRequestAction(player->id, 44);
        if (BIT_ARRAY_TEST(player->flags, 20)) {
            sfCo_CASRequestAction(player->id, 12);
        }
        if (sfCo_gameObjectsInfo[gobj->id].fade >= 10 && sfCo_mFadeGobjID == -1) {
            player->state->iface->busy = 1;
            sfCo_InterfaceSetMode(0, 12);
            sfCo_InterfaceSetDoneCallback(0, sfCo_iGameCamFadeStartCB);
            sfCo_mFadeCameraFlag = 1;
            sfCo_mFadeGobjID = gobj->id;
            break;
        }
        sfCo_mScriptedCamInUse = 1;
        sfCo_UseRemoveUseStringsForScriptCamBegin(player->id);
        gobj->partner = 0;
        if (sfCo_mStartCamID == -1) {
            sfCo_mStartCamID = gobj->id;
        }
        infos = sfCo_gameObjectsInfo;
        ref = infos[gobj->id].ref;
        if (ref == -1 || infos[ref].type == 0x4C) {
            other = infos[gobj->id].other;
            /* Retail also reads the type byte for the -1 sentinel. That
               byte precedes the info array in the loaded world image. */
            if (*(uint8_t *)((uintptr_t)infos + (uint32_t)ref * sizeof(*infos)
                             + offsetof(SfCoInfo, type)) == 0x4C) {
                gobj->partner = ref;
            }
            if (other != -1) {
                target = sfCo_gGobjArray[other];
            } else {
                target = gobj;
            }
        } else {
            target = sfCo_gGobjArray[ref];
            if (infos[ref].type == 0x4D) {
                ref2 = infos[ref].ref;
                other2 = infos[ref].other;
                if (ref2 != -1) {
                    if (infos[ref2].type == 0x4C) {
                        gobj->partner = ref2;
                    }
                    if (sfCo_gameObjectsInfo[ref2].type != 0x4C) {
                        target = sfCo_gGobjArray[ref2];
                        goto setmode;
                    }
                }
                if (other2 != -1) {
                    target = sfCo_gGobjArray[other2];
                }
            }
        }
    setmode:
        sfCo_JoystickSetCamtrollerModeScripted(player, 1, gobj, target, 1);
        cam->obj = gobj;
        cam->target = target;
        sfCo_iGameCameraScriptedCamSetupPath(cam, 0, gobj->scripted == 0, 0);
        if (gobj->scripted == 0) {
            sfCo_InterfaceForceOff(0, 0);
            sfCo_InterfaceSetMode(0, 11);
        }
        /* fall through */
    case 9:
        ok = 1;
        if (gobj->health->hp > 0) {
            if (gobj->scripted == 0) {
                sfCo_iGameCameraScriptedCamSetupPath(cam, 0, 1, cam->point);
            }
            ok = sfCo_sf_func_80039534(cam);
            dead = 0;
        } else {
            dead = 1;
        }
        sfCo_GameCameraGetCurrentPosition(cam, &pos);
        sfCo_GameCameraGetTargetPosition(cam, &tgt);
        if (cam->ctl->eye.mode == 0) {
            eye.x = cam->ctl->eye.value.x;
        } else {
            eye = cam->ctl->eye.value;
        }
        if (cam->ctl->eye.mode == 0) {
            eyeTarget.x = cam->ctl->eye.target.x;
        } else {
            eyeTarget = cam->ctl->eye.target;
        }
        if (ok && gobj->health->hp > 0
            && (gobj->scripted != 0
                || (NEAR(pos.x, tgt.x) && NEAR(pos.y, tgt.y) && NEAR(pos.z, tgt.z)
                    && NEAR(eye.x, eyeTarget.x) && NEAR(eye.y, eyeTarget.y) && NEAR(eye.z, eyeTarget.z)))
            && (gobj->partner != 0 || !sfCo_SysSoundIsXAPlaying())) {
            gobj->health->hp = 0;
        }
        if (sfCo_gPlayerInfo->health->hp > 0) {
            if (gobj->health->hp > 0) {
                sfCo_sf_camera_fade_flag_8011f650 = 1;
                sfCo_SysPostMessage(9, 4, gobj->id, gobj->id, 0, 0, 0, 0);
            } else {
                sfCo_sf_camera_fade_flag_8011f650 = 0;
                if (gobj->partner != 0 && gobj->health->hp == 0) {
                    if (gobj->scripted != 0) {
                        uint8_t *partner = (uint8_t *)sfCo_gGobjArray[gobj->partner];

                        if (*partner == 0) {
                            *partner = 1;
                        }
                    }
                    sfCo_SysPostMessage(16, 4, gobj->partner, gobj->partner, 0, 0, 0, 0);
                } else {
                    sfCo_iEndScriptedCam(gobj, dead);
                }
            }
        }
        break;
    case 17:
        sfCo_mStartCamID = -1;
        sfCo_sf_camera_fade_flag_8011f650 = 0;
        gobj->health->hp = -1;
        break;
    case 43:
        if (sfCo_gameObjectsInfo[gobj->id].fade == 5 || sfCo_gameObjectsInfo[gobj->id].fade == 15) {
            break;
        }
        sfCo_sf_camera_fade_flag_8011f650 = 0;
        gobj->health->hp = -1;
        sfCo_SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)sfCo_mStartCamID | 0x120000, 0, 0, 0);
        sfCo_mStartCamID = -1;
        break;
    case 2:
        if (sfCo_gameObjectsInfo[gobj->id].type == 0x4C || sfCo_gameObjectsInfo[gobj->id].type == 0x4D) {
            sfCo_mFadeGobjID = -1;
            sfCo_mStartCamID = -1;
            sfCo_mFadeCameraFlag = 0;
            gobj->unk26 = 0;
            gobj->health->hp = 10;
            gobj->partner = 0;
            if (sfCo_gameObjectsInfo[gobj->id].fade != 0) {
                gobj->scripted = 1;
            } else {
                gobj->scripted = 0;
            }
            gobj->flags27 |= 2;
            gobj->anim = sfCo_EGSMemMalloc(28);
            gobj->anim->unk10 = 0;
            sfCo_EGSFrameCreate(&gobj->anim->frame);
            sfCo_gameObjectsInfo[gobj->id].unk24 = 0;
            sfCo_EGSFrameSetMatrix(gobj->anim->frame, 0, sfCo_gameObjectsInfo[gobj->id].matrix);
            sfCo_mScriptedCamInUse = 0;
            if (noMove == 0) {
                sfCo_PathSetupEX_NoMoveInfo(gobj, 1);
            } else {
                sfCo_PathSetupEX_NoMoveInfo(gobj, 0);
            }
            __asm__ __volatile__("" : : "r"(noMove));
        }
        break;
    }
#undef BIT_ARRAY_TEST
#undef NEAR
}

