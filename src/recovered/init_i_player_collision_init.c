/* SF3 retail BIN/INIT.OVL +0xB078..+0xB35C: iPlayerCollisionInit (740 bytes); the assembler pads its .text to 752 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iPlayerCollisionInit (SF2 twin): player collision detectors; character-info collision block at +0x120 (SF2 +0x108). Renamed labels: InitFunction_0AE08->InitFunction_0AFCC, func_8016327C->CollisionGobjInit, func_8016648C->FaceListGobjInit. */
struct DetParams { int32_t f0, f4, f8, fc, f10; int16_t s14, s16, s18, s1a, s1c, s1e; int32_t f20, f24, f28, f2c; };
struct ColBlock { SfAddress det[4]; uint8_t buffer[0x45E8 - 0x10]; };
struct Ext160 { uint8_t f0; char pad[0x127]; int32_t f128; int32_t f12c; int32_t f130; };
struct Ext158 { int32_t f0; int32_t f4; };
struct Coll { char pad[0x102]; uint8_t f102; char pad2[0x158 - 0x103]; struct Ext158 *f158; char pad3[4]; struct Ext160 *f160; };
struct Hier { int32_t f0; int32_t f4; char pad[0x14]; int32_t f1c; char pad2[0x18]; int32_t f38; };
struct Anim { char pad[0xc]; int32_t fc; char pad2[8]; struct Hier *f18; };
struct Info { char pad[0x120]; struct ColBlock *f120; };
struct Gobj { char pad[8]; struct Anim *anim; struct Coll *coll; char pad2[0x10]; struct Info *info; };
struct Init { uint8_t f0; };

/* iPlayerCollisionInit: Player collision setup: allocates the 0x45E8-byte collision block, runs the edge and pre-init helpers, creates the four player collision detectors (body, head and the two limb detectors) from one parameter block, links three of them into the push list and sets the push detector state. Returns 1. */
int32_t iPlayerCollisionInit(void *object)
{
    struct Gobj *gobj = object;
    extern void EdgeGobjInit();
    extern void FaceListGobjInit();
    extern void CollisionGobjInit();
    extern int32_t CollisionDetectorCreate(SfAddress *, const void *, void *, uint8_t *);
    extern int32_t CollisionDetectorAddToList();
    extern void InitFunction_0AFCC();
    extern void CollisionGobjSetPushDetector();
    struct DetParams p;
    struct Init x;
    struct ColBlock *cb;
    int32_t list;

    x.f0 = 3;
    cb = (struct ColBlock *)EGSMemMalloc(0x45E8);
    gobj->info->f120 = cb;
    EdgeGobjInit(gobj);
    FaceListGobjInit(gobj);
    CollisionGobjInit(gobj, &x);
    gobj->coll->f102 = 1;
    p.f0 = gobj->anim->fc;
    p.f4 = 0;
    p.f8 = -0x39;
    p.fc = 0;
    p.s14 = 0x30;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[0], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f38;
    p.f4 = 0;
    p.f8 = -4;
    p.fc = 0;
    p.s14 = 0x14;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[3], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f1c;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[1], &p, gobj, cb->buffer);
    p.f0 = gobj->anim->f18->f4;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[2], &p, gobj, cb->buffer);
    gobj->coll->f160->f130 = 0;
    gobj->coll->f160->f128 = cb->det[0];
    gobj->coll->f160->f12c = cb->det[0];
    list = 0;
    CollisionDetectorAddToList(cb->det[1], 0, &list);
    CollisionDetectorAddToList(cb->det[2], 1, &list);
    CollisionDetectorAddToList(cb->det[3], 2, &list);
    InitFunction_0AFCC(gobj, list);
    CollisionGobjSetPushDetector(gobj, -1);
    gobj->coll->f160->f0 = 3;
    gobj->coll->f158->f4 = 0x599;
    return 1;
}
