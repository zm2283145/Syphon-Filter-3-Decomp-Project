/* SF3 retail BIN/INIT.OVL +0xB6E4: InitFunction_0B6E4 (2,004 bytes), the SF3 counterpart of SF2 PlayerInit (normalized shape 0.904;
 * SF2 main src/recovered/sf2_player_init.c, used only as a structural guide - its body is register/asm forced). Written for SF3 from
 * the retail disassembly. The assembler pads its .text to 2,016 (12 unowned alignment bytes before NPCInit, flagged on the row). */#include <stdint.h>

typedef struct SfPiBounds {
    uint8_t unknown00[0x18];
    int32_t extent;
    uint8_t unknown1C[8];
    uint32_t model;
} SfPiBounds;

typedef struct SfPiAnim {
    uint8_t unknown00[9];
    uint8_t mode;
    uint8_t flags;
    uint8_t unknown0B;
    uint32_t frame;
    SfPiBounds *bounds;
    uint16_t id;
    int8_t b16;
    uint8_t unknown17;
    int32_t f18;
} SfPiAnim;

typedef struct SfPiCollision {
    uint8_t unknown000[0x102];
    uint8_t type;
} SfPiCollision;

typedef struct SfPiGobj {
    uint8_t active;
    uint8_t unknown01;
    int16_t id;
    int32_t kind;
    SfPiAnim *anim;
    SfPiCollision *collision;
    int32_t f10;
    uint8_t unknown14[4];
    struct SfPiState *info;
    uint8_t unknown1C[4];
    struct SfPiPlayer *player;
    uint8_t unknown24;
    int8_t link;
    uint8_t b26;
    uint8_t b27;
} SfPiGobj;

typedef struct SfPiOptions {
    uint8_t unknown00[8];
    uint32_t flags;
    int32_t f0C;
    uint32_t tick;
    int32_t f14;
    int32_t f18;
    int32_t f1C;
    int32_t f20;
    int32_t f24;
    uint8_t unknown28[0x44 - 0x28];
} SfPiOptions;

typedef struct SfPiCamera {
    uint8_t *camera;
} SfPiCamera;

typedef struct SfPiPlayer {
    SfPiGobj *actor;
    uint8_t attach[0x34];
    uint32_t hmd;
    uint8_t unknown03C[0xF0 - 0x3C];
    uint32_t inter;
    uint8_t unknown0F4[4];
    SfPiCamera *view;
    uint8_t unknown0FC[0x124 - 0xFC];
    uint8_t b124;
    uint8_t unknown125[0x3B1 - 0x125];
    uint8_t flight;
    uint8_t unknown3B2[0x564 - 0x3B2];
    SfPiOptions *options;
    uint8_t unknown568[0x594 - 0x568];
} SfPiPlayer;

typedef struct SfPiMatrix {
    int16_t m[10];
    int32_t x, y, z;
} SfPiMatrix;

typedef struct SfPiVec {
    int32_t x, y, z, pad;
} SfPiVec;

typedef struct SfPiState {
    uint8_t unknown00[0xE];
    int16_t hE;
    uint8_t unknown10[76 - 0x38 - 0x10];
} SfPiState;

typedef struct SfPiObjectInfo {
    uint8_t unknown00[0x38];
    SfPiState state;
} SfPiObjectInfo;

typedef struct SfPiCameraArray {
    uint8_t unknown000[0x9C];
    SfPiAnim *anim;
    uint8_t unknown0A0[0x1A2 - 0xA0];
    int16_t h1A2;
} SfPiCameraArray;

void InitFunction_0B6E4(SfPiGobj *gobj, uint32_t *frame, uint8_t *move)
{
    /* FORCED: one empty asm statement (scheduling barrier) between the gobj->info store and the gobj->b26 = 1 store.
     * Natural C reaches 5 differing words (r10 sched1 dump: both stores use the same base register, so gcc 2.7.2 sees no
     * dependence and launches li/sb b26 above the info chain; retail keeps it after the info store). ~30 natural variants tried
     * (statement order, pointer/slot forms, inline helpers, bitfield, global struct, -fno-schedule-insns). */
    extern SfPiPlayer gPlayerInfo[2];
    extern uint8_t D_80121B78, gMultiPlayerFlag;
    extern uint32_t D_8012240C[2];
    extern char D_8015EC0C[], D_8015EC70[], D_8015EC7C[], D_8015EC88[], D_8015EC94[];
    extern uint32_t D_8016EB60;
    extern uint8_t initBuffer_8012D3C8[];
    extern SfPiOptions gMpInfo[3];
    extern uint32_t gSystemTick;
    extern uint32_t sf3_level_permanent_hog_word;
    extern SfPiCamera *D_80121D54[2];
    extern uint32_t D_801173F0;
    extern SfPiCameraArray gCameraArray;
    extern SfPiGobj *D_8012E2CC[];
    extern uint32_t D_8012E348[];
    extern SfPiGobj *gInEOLState;
    extern SfPiObjectInfo *gameObjectsInfo;
    extern uint8_t D_8012241C, D_80122420, D_801223DC, sf3_player_no_fall_flag;
    extern int32_t playerWeaponActionPending;
    extern uint32_t InterfaceCreate(SfPiPlayer *player);
    extern void InitFunction_AB18(uint32_t hog, const char *name, uint32_t *out);
    extern void EGSDisplayFixupMPC(uint32_t hmd, int32_t a, int32_t b);
    extern void EGSAnimHMDCreate(uint32_t hmd, uint8_t *buffer, int32_t a, int32_t b, SfPiAnim **out, int32_t c);
    extern void InitBxv(SfPiBounds *bounds);
    extern void GameCameraActivateAndDisplay(SfPiCamera *view, int32_t on, SfPiGobj *gobj);
    extern void EGSCameraSetReferenceAnim(uint8_t *camera, SfPiAnim *anim);
    extern void EGSLensFlareInitCamera(uint8_t *camera, int32_t count, uint32_t textures);
    extern void JoystickInit(int32_t port);
    extern void EGSDeviceControllerVibrate(int32_t mode, int32_t port, int32_t a, int32_t b);
    extern void JoystickSetFlightControls(SfPiGobj *gobj, uint32_t on);
    extern void EGSDisplayAddAnim(SfPiCameraArray *camera, SfPiAnim *anim);
    extern void CobjAddBulletCollisionBoxGobj(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c);
    extern void CobjAddCollisionBoxGobj(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void LevelGetGameObjectMatrix(int32_t id, SfPiMatrix *matrix);
    extern void MovementGobjInit(SfPiGobj *gobj, SfPiMatrix *matrix, int32_t a, int32_t b, int32_t c);
    extern void MovementGobjInitCAS(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);
    extern void PhysicsGobjBasicInit(SfPiGobj *gobj, int32_t a, int32_t b);
    extern int32_t iPlayerCollisionInit(void *object);
    extern void JoystickCameraRequestCutToBehind(SfPiGobj *gobj);
    extern void LevelGetModel(const char *name, uint32_t *model);
    extern void *EGSMemMalloc(int32_t size);
    extern void EGSFrameCreate(uint32_t *frame);
    extern void EGSAnimSimpleCreate(uint32_t model, uint32_t frame, uint32_t flags, SfPiAnim **out);
    extern void CollisionGobjBasicInit(SfPiGobj *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void InitFunction_0B68C(uint8_t *attach, SfPiGobj *gobj, uint32_t frame);
    extern void SysSoundClearCBINFO(void);
    extern void InitFunction_0C6B4(SfPiGobj *gobj);
    extern void InitFunction_0DEC0(SfPiGobj *gobj);
    SfPiMatrix matrix;
    uint32_t hmd[2];
    SfPiVec pos;
    uint32_t model;
    uint32_t objFrame;
    SfPiPlayer *player;
    SfPiOptions *options;
    SfPiBounds *bounds;
    SfPiGobj *obj;
    int32_t index;
    int32_t extent;
    int32_t count;
    int32_t i;

    (void)move;
    for (i = 0; i < 2; i++) {
        if (gPlayerInfo[i].actor == 0) {
            gPlayerInfo[i].actor = gobj;
            gobj->player = &gPlayerInfo[i];
            break;
        }
    }
    player = gobj->player;
    player->inter = InterfaceCreate(player);
    index = player != &gPlayerInfo[0];
    if (D_80121B78) {
        if (index == 0 || gMultiPlayerFlag) {
            if (gMultiPlayerFlag) {
                InitFunction_AB18(D_8012240C[index], D_8015EC0C, &hmd[0]);
                EGSDisplayFixupMPC(hmd[0], index ? 15 : 14, index ? 510 : 490);
            } else {
                hmd[0] = D_8016EB60;
                EGSDisplayFixupMPC(hmd[0], 15, 510);
            }
            EGSAnimHMDCreate(hmd[0], initBuffer_8012D3C8, 0, 30, &gobj->anim, 0);
            if (gMultiPlayerFlag) {
                InitFunction_AB18(D_8012240C[index], D_8015EC70, &hmd[1]);
                EGSDisplayFixupMPC(hmd[1], index ? 15 : 14, index ? 510 : 490);
                gobj->anim->bounds->model = hmd[1];
                gobj->anim->flags |= 8;
                gobj->player->options = gobj == gPlayerInfo[0].actor ? &gMpInfo[1]
                                      : gobj == gPlayerInfo[1].actor ? &gMpInfo[2] : &gMpInfo[0];
                gobj->player->options->f0C = 0;
                gobj->player->options->tick = gSystemTick;
                gobj->player->options->f14 = 0;
                gobj->player->options->f20 = 0;
                gobj->player->options->f24 = 0;
                gobj->player->options->f1C = 0;
                gobj->player->options->f18 = 0;
                gobj->info->hE = 0;
            }
        }
    } else {
        InitFunction_AB18(sf3_level_permanent_hog_word, D_8015EC7C, &gobj->player->hmd);
        EGSAnimHMDCreate(gobj->player->hmd, initBuffer_8012D3C8, 0, 30, &gobj->anim, 0);
    }
    gobj->anim->id = gobj->id + 0x2000;
    bounds = gobj->anim->bounds;
    extent = bounds->extent;
    bounds->extent = 32;
    InitBxv(gobj->anim->bounds);
    bounds->extent = (int16_t)extent;
    gobj->player->view = D_80121D54[index];
    GameCameraActivateAndDisplay(gobj->player->view, 1, gobj);
    EGSCameraSetReferenceAnim(gobj->player->view->camera, gobj->anim);
    EGSLensFlareInitCamera(gobj->player->view->camera, 4, D_801173F0);
    JoystickInit(index);
    options = &gMpInfo[index + 1];
    EGSDeviceControllerVibrate(options->flags & 0x400 ? 3 : 4, index ? 4 : 0, 0, 0);
    JoystickSetFlightControls(gobj, (options->flags >> 9) & 1);
    gPlayerInfo[index].flight = (options->flags >> 11) & 1;
    EGSDisplayAddAnim(&gCameraArray, gobj->anim);
    if (gobj->anim == gCameraArray.anim)
        gCameraArray.h1A2 = -1;
    else
        gobj->anim->b16 = -1;
    CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
    CobjAddCollisionBoxGobj(gobj, 1, 0, 1, 0);
    *frame = gobj->anim->frame;
    LevelGetGameObjectMatrix(gobj->id, &matrix);
    pos.x = matrix.x;
    pos.y = matrix.y;
    pos.z = matrix.z;
    pos.y += 0x69;
    matrix.x = pos.x;
    matrix.y = pos.y;
    matrix.z = pos.z;
    MovementGobjInit(gobj, &matrix, 0, 0, 1);
    MovementGobjInitCAS(gobj, 0x75C0, 0x18500, 0x1000, 0xE66, 0x599, 1);
    PhysicsGobjBasicInit(gobj, 0x1000, 1);
    iPlayerCollisionInit(gobj);
    JoystickCameraRequestCutToBehind(gobj);
    LevelGetModel(D_8015EC88, &model);
    count = gobj == gPlayerInfo[0].actor ? 4 : 1;
    for (i = 0; i < count; i++) {
        obj = EGSMemMalloc(0x28);
        EGSFrameCreate(&objFrame);
        EGSAnimSimpleCreate(model, objFrame, 0x4010000, &obj->anim);
        obj->anim->f18 = 0;
        obj->anim->mode = 0x11;
        obj->anim->f18 = 0;
        obj->collision = 0;
        MovementGobjInit(obj, &matrix, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0x1000, 1);
        CollisionGobjBasicInit(obj, -0x7FFF, 0x199, 0xF99, -1, -1);
        obj->collision->type = 5;
        obj->id = 0x29A;
        obj->b26 = 9;
        obj->active = 1;
        obj->f10 = 0;
        obj->kind = 0x1F;
        if (i == 0) {
            InitFunction_0B68C(gobj->player->attach, obj, objFrame);
        } else {
            D_8012E2CC[i] = obj;
            D_8012E348[i] = objFrame;
            obj->link = i - 1;
        }
    }
    LevelGetModel(D_8015EC94, &model);
    if (model) {
        gInEOLState = EGSMemMalloc(0x28);
        EGSAnimSimpleCreate(model, gobj->anim->frame, 0x4010000, &gInEOLState->anim);
        gInEOLState->anim->f18 = 0;
        gInEOLState->anim->mode = 0x11;
        gInEOLState->anim->f18 = 0;
    }
    gobj->b27 = 0;
    gobj->info = &gameObjectsInfo[gobj->id].state;
    __asm__("");
    gobj->b26 = 1;
    D_8012241C = 0;
    D_80122420 = 0;
    playerWeaponActionPending = 0;
    D_801223DC = 0;
    SysSoundClearCBINFO();
    sf3_player_no_fall_flag = 0;
    InitFunction_0C6B4(gobj);
    player->b124 = 0;
    InitFunction_0DEC0(gobj);
}


