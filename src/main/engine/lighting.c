/* SF3 unit: sf_func_80016bd4 | sf_func_80016BD4 */
#include "sf3/main_names.h"
/* SF3 MAIN 0x80016BD4: ported from SF2 src/recovered/sf2_sweep_round11.c (sf_func_80016778) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: sf_func_800169C8->EGSFastInitFaceList. */
#include "sf2/recovered.h"

/* sf_func_80016BD4: Updates the point light sources for a camera, following their attached objects and the player light. */
void LightingUpdatePointLights(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        uint8_t *w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t h22;
        int32_t w24;
        int32_t w28;
        int32_t w32;
        int32_t w36;
        uint8_t *obj;
    } PointSource;
    typedef struct { int32_t vx, vy, vz; } Vec;
    extern int32_t gPointSourceCount;
    extern PointSource gPointSourceArray[];
    extern void EGSFastInitFaceList(uint8_t *cam);
    int32_t i;

    for (i = 0; i < gPointSourceCount; i++) {
        PointSource *ps = &gPointSourceArray[i];
        uint8_t *obj = ps->obj;
        uint8_t *src = ps->w8;
        int32_t v;

        if (i == 1 || obj != 0) {
        int32_t *pos = 0;
        if (i == 1) {
            pos = (int32_t *)(*(int32_t *)(src + 12) + 20);
            *(int32_t *)(src + 40) = 0;
            src[10] |= 2;
            ps->w4 = *(int32_t *)(src + 12);
        } else {
            ps->w4 = *(int32_t *)(obj + 12);
            pos = (int32_t *)(ps->w4 + 20);
            if (obj == *(uint8_t **)(cam + 156)) {
                *(int32_t *)(obj + 40) = 0;
                obj[10] |= 2;
            } else {
                ps->w8 = 0;
            }
        }
        ps->w12 = 0;
        ps->x = pos[0];
        v = pos[1];
        if (i != 1)
            if (i != 0)
                v += 128;
        ps->y = v;
        ps->z = pos[2];
        ps->w24 = 0;
        ps->w36 = 0;
        ps->w32 = 0;
        ps->w28 = 0;
        if (i != 1) {
            v = gCollideXZ;
            ps->h22 = v;
            if (i != 0)
                ps->h22 = v - 140;
        } else
            ps->h22 = gCollideXZ + 64;
        if (obj != 0 && (obj[10] & 0x10)) {
            ps->w12 = *(int32_t *)(*(int32_t *)(obj + 16) + 28);
            if (i != 0) {
                int16_t *p = **(int16_t ***)(obj + 24);
                Vec t;
                t.vx = p[2];
                t.vy = p[5];
                t.vz = p[8];
                t.vy = -t.vy;
                ps->x -= t.vx >> 5;
                ps->z -= t.vz >> 5;
            }
        }
    }
    }
    gPointSourceArray[gPointSourceCount].w4 = 0;
    EGSFastInitFaceList(cam);
}

/* SF3 unit: egs_face_list_init | EGSFaceListInit */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsface_list_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSFaceListInit(char *list, short count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (i < count - 1)
            *(char **)(list + i * 48 + 4) = list + (i + 1) * 48;
        else
            *(char **)(list + i * 48 + 4) = 0;
    }
}

/* SF3 unit: egs_fast_init_face_list | EGSFastInitFaceList */
/* EGSFastInitFaceList: name from the SF1/SF2 prototype maps; the display-info struct layout is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad[0xf4]; uint8_t *faceList; } DisplayInfo;
extern uint8_t *gFaceCache;
void EGSFaceListInit(uint8_t *, int);
void EGSFastInitFaceList(DisplayInfo *d)
{
    gFaceCache = d->faceList;
    EGSFaceListInit(d->faceList, 150);
}

/* SF3 unit: egs_display_set_flash_time | EGSDisplaySetFlashTime */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_set_flash_time.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSDisplaySetFlashTime(int t)
{
    extern int gFlashEffect;
    extern int gFlashIntensity[];
    gFlashEffect = t;
    gFlashIntensity[0] = 120;
}

/* SF3 unit: egs_display_init_texture_animation | EGSDisplayInitTextureAnimation */
/* EGSDisplayInitTextureAnimation: names from the SF2 prototype SYPHON.MAP (0x80016998); struct field names are guesses. */
#include <stdint.h>

typedef struct EGSTextureAnimation {
    struct EGSTextureAnimation *node;
    uint8_t type;
    uint8_t speed;
    uint8_t count;
    uint8_t pad;
    short frame;
    short pad2;
    int32_t timer;
    void *textures;
    void *target;
    int32_t user;
} EGSTextureAnimation; /* 28 bytes; field names are guesses */

extern EGSTextureAnimation *gTextureAnimationList;
extern void *EGSMemMalloc(int size);
extern EGSTextureAnimation *EGSListAdd(EGSTextureAnimation **list, EGSTextureAnimation *node);

EGSTextureAnimation *EGSDisplayInitTextureAnimation(void *textures, void *target, int type, int32_t user, int frame)
{
    EGSTextureAnimation *anim = EGSMemMalloc(sizeof(EGSTextureAnimation));

    anim->speed = 16;
    anim->textures = textures;
    anim->target = target;
    anim->type = type;
    anim->count = 64;
    if (frame >= 0) {
        anim->frame = frame;
    } else {
        anim->frame = 0;
    }
    anim->user = user;
    anim->timer = 0;
    anim->node = EGSListAdd(&gTextureAnimationList, anim);
    return anim;
}



/* SF3 unit: egs_display_get_sector_rot_box_list | EGSDisplayGetSectorRotBoxList */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_get_sector_rot_box_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSDisplayGetSectorRotBoxList(int *anim, int *count, int **boxes)
{
    int *list = 0;
    char *sector;
    if (anim == 0)
        return;
    sector = *(char **)(anim[4] + 0x20);
    if (sector != (char *)-1)
        list = *(int **)(sector + 0x84);
    if (list == 0 || anim[0] == 0) {
        *count = 0;
        *boxes = 0;
    } else {
        *count = list[0];
        *boxes = list + 1;
    }
}

/* SF3 unit: egs_display_stop_level | EGSDisplayStopLevel */
#include "sf3/recovered.h"

typedef struct {
    uint8_t pad[480];
} Camera;

void EGSDisplayStopLevel(void)
{
    extern volatile uint16_t displayFlags;
    extern volatile uint16_t monitorCount;
    extern volatile uint8_t displayDirty;
    extern void *volatile displayTarget, *volatile displayBuffer;
    extern void *volatile displayCamera, *volatile displayQueue;
    extern volatile uint16_t displayDrawMode;
    extern void *volatile displayOrderingTable;
    extern Camera displayMonitors[];
    uint32_t framePadding[2];
    uint16_t oldFlags = displayFlags;
    register int count __asm__("$2");
    register int monitor __asm__("$17");
    register Camera *camera __asm__("$16");

    /* Preserve the native split prologue and its stack reservation. */
    __asm__ ("" : "=r"(oldFlags), "=m"(framePadding[0]) : "0"(oldFlags) : "$17");
    displayFlags = oldFlags & 0xffce;
    displayFlags = oldFlags & 0xff0e;
    count = monitorCount;
    __asm__ ("" : "=r"(count) : "0"(count));
    __asm__ ("" : : : "memory");
    displayDirty = 0;
    displayTarget = 0;
    displayBuffer = 0;
    displayCamera = 0;
    displayQueue = 0;
    displayDrawMode = 0;
    displayOrderingTable = 0;
    __asm__ ("" : "=m"(framePadding));
    if (count > 0) {
        monitor = 0;
        camera = displayMonitors;
        do {
            EGSDisplayFlushCamera(camera->pad);
            count = monitorCount;
            __asm__ ("" : "=r"(count) : "0"(count), "r"(monitor));
            monitor++;
            if (monitor >= count)
                break;
            camera++;
        } while (1);
    }
}

/* SF3 unit: flash | EndFlash */
#include "sf3/recovered.h"

uint32_t EndFlash(uint8_t *display)
{
    uint32_t result;
    *(uint32_t *)(uintptr_t)*(SfAddress *)(display + 0x1c) = 0;
    result = display[0x0a] & 0xef;
    display[0x0a] = (uint8_t)result;
    return result;
}

/* SF3 unit: egs_anim_gun_flash | EGSAnimGunFlash */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsanim_gun_flash.c; names from the SF2 SYPHON.MAP. */

void EGSAnimGunFlash(unsigned char *anim, int type)
{
    extern char gDLA_npc_gun_flash[];
    int *flash = *(int **)(anim + 0x1c);
    if (flash[0] == 0) {
        flash[0] = (int)gDLA_npc_gun_flash;
        anim[10] |= 0x10;
        if (type != 666)
            EGSDisplayQueueInterrupt((SfAddress)EndFlash, type, (uint32_t)anim);
        *(int *)(*(char **)(anim + 0x10) + 0x1c) = 0x304050;
    }
}

/* SF3 unit: egs_anim_gun_flash2 | EGSAnimGunFlash2 */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsanim_gun_flash2.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSAnimGunFlash2(char *anim, int b, unsigned int color)
{
    extern void EGSAnimGunFlash(char *, int, unsigned int);
    EGSAnimGunFlash(anim, b, color);
    *(unsigned int *)(*(char **)(anim + 0x10) + 0x1c) = color & 0xffffff;
}

/* SF3 unit: display_point_sector | EGSDisplayGetPointSector */
#include "sf3/recovered.h"

SfAddress EGSDisplayGetPointSector(const uint8_t *display,
                                   const int32_t *position)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)
        *(const SfAddress *)(display + 0x8c);
    while (node != NULL) {
        SfAddress object = node->value;
        const uint8_t *region = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(uintptr_t)(object + 0x10u);
        if ((*(const uint32_t *)(region + 0x28) & 0x01000000u) != 0u) {
            int32_t type = *(const int16_t *)(uintptr_t)
                (*(const SfAddress *)(region + 0x20) + 2u);
            if (type != -1 && type != 240) {
                int32_t x = position[0];
                if (*(const int32_t *)region < x &&
                    x < *(const int32_t *)(region + 0x10)) {
                    int32_t z = position[2];
                    if (*(const int32_t *)(region + 8) < z &&
                        z < *(const int32_t *)(region + 0x18))
                        return object;
                }
            }
        }
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}

/* SF3 unit: init_damage_polys | InitDamagePolys */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_init_damage_polys.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void InitDamagePolys(void)
{
    extern char gDamagePolys[];
    extern int gDamagePolyPtr;
    int i;
    for (i = 59 * 56; i >= 0; i -= 56)
        *(int *)(gDamagePolys + i + 0x20) = 0;
    gDamagePolyPtr = 0;
}

/* SF3 unit: egs_display_register_damage | EGSDisplayRegisterDamage */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80017200 (908 bytes). EGSDisplayRegisterDamage: SF2 prototype SYPHON.MAP name; SF1 retail twin 0x800CCDD0
 * (908 B, opcode shape 1.000). Port of the SF1 Claude match-main round-4 form (SF1 claude-match-main
 * src/recovered/claude_main_r4.c, 2026-12-06): takes the next of the 60 damage decals (gDamagePolyPtr wraps, the pool
 * is re-initialised when D_80121A28 is set), stores owner, UVs and CLUT/tpage of the texture and builds the decal quad
 * around the hit position from two normalised cross products (scaled by 1/512, or 1/256 for owner 666). SF3
 * adaptation: SF3 addresses only (gDamagePolys 0x80124CA0, D_80121A28, InitDamagePolys, OuterProduct12,
 * GTEMath_VectorNormal with the SF3 pointer prototype). Whole function rebuilds byte-exact. */

void EGSDisplayRegisterDamage(void *posPtr, void *dirPtr, void *normalPtr, void *texPtr, void *ownerPtr)
{
    typedef struct SfRdVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfRdVec;
    typedef struct SfRdSVec {
        int16_t vx;
        int16_t vy;
        int16_t vz;
        int16_t pad;
    } SfRdSVec;
    typedef struct SfRdPoly {
        SfRdSVec v[4];
        int32_t active;
        void *owner;
        int32_t uv[4];
    } SfRdPoly;
    typedef struct SfRdTex {
        uint8_t pad00[16];
        uint16_t px;
        uint16_t py;
        uint16_t pw;
        uint16_t ph;
        uint8_t pad18[4];
        uint16_t cx;
        int16_t cy;
    } SfRdTex;
    extern int32_t sfRdPtr __asm__("gDamagePolyPtr");
    extern SfRdPoly sfRdPolys[] __asm__("gDamagePolys");
    extern uint8_t D_80121A28;
    extern void InitDamagePolys(void);
    extern void OuterProduct12(void *v0, void *v1, void *v2);
#define pos ((SfRdVec *)posPtr)
#define dir ((SfRdVec *)dirPtr)
#define normal ((SfRdVec *)normalPtr)
#define tex ((SfRdTex *)texPtr)
#define ownerId ((int32_t)ownerPtr)
    SfRdVec a;
    SfRdVec b;
    SfRdPoly *d;
    int32_t shift;
    int32_t u;
    int32_t w;
    uint16_t py;
    int16_t h;
    int32_t v;
    int32_t t;
    int32_t x;
    int32_t s;
    int32_t tp;

    d = &sfRdPolys[sfRdPtr++];
    shift = 9;
    u = tex->px & 0x3F;
    w = tex->pw * 2 - 1;
    py = tex->py;
    h = tex->ph - 1;
    if (ownerId == 666) {
        shift = 8;
    }
    if (D_80121A28) {
        InitDamagePolys();
        D_80121A28 = 0;
    }
    if (sfRdPtr == 60) {
        sfRdPtr = 0;
    }
    d->active = 1;
    d->owner = ownerPtr;
    t = ((tex->cy << 6) | ((tex->cx >> 4) & 0x3F)) << 16;
    v = py & 0xFF;
    d->uv[0] = t + (v << 8) + u * 2;
    x = ((v + h) << 8) + u * 2;
    tp = ((tex->px & 0x3FF) >> 6) | 0x80;
    s = ((((py >> 4) & 0x10) | tp | ((py & 0x200) * 4)) << 16) + (v << 8) + u * 2
        + (int16_t)w;
    d->uv[2] = x;
    d->uv[3] = x + (int16_t)w;
    d->uv[1] = s;
    OuterProduct12(dir, normal, &a);
    if (a.vx == 0 && a.vy == 0 && a.vz == 0) {
        OuterProduct12(dir, pos, &a);
    }
    GTEMath_VectorNormal((const uint32_t *)&a, (uint32_t *)&a);
    OuterProduct12(&a, dir, &b);
    GTEMath_VectorNormal((const uint32_t *)&b, (uint32_t *)&b);
    a.vx >>= shift;
    a.vy >>= shift;
    a.vz >>= shift;
    b.vx >>= shift;
    b.vy >>= shift;
    b.vz >>= shift;
    d->v[0].vx = pos->vx - a.vx + b.vx;
    d->v[0].vy = -(pos->vy - a.vy + b.vy);
    d->v[0].vz = pos->vz - a.vz + b.vz;
    d->v[1].vx = pos->vx + a.vx + b.vx;
    d->v[1].vy = -(pos->vy + a.vy + b.vy);
    d->v[1].vz = pos->vz + a.vz + b.vz;
    d->v[2].vx = pos->vx + a.vx - b.vx;
    d->v[2].vy = -(pos->vy + a.vy - b.vy);
    d->v[2].vz = pos->vz + a.vz - b.vz;
    d->v[3].vx = pos->vx - a.vx - b.vx;
    d->v[3].vy = -(pos->vy - a.vy - b.vy);
    d->v[3].vz = pos->vz - a.vz - b.vz;
#undef pos
#undef dir
#undef normal
#undef tex
#undef ownerId
}

/* SF3 unit: egs_display_register_footprint | EGSDisplayRegisterFootprint */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. A footprint is registered as
 * "damage" (decal type 666) at its position with Y flipped, facing the
 * reversed normal. */
typedef struct SfFootVector { int x, y, z; } SfFootVector;
extern void EGSDisplayRegisterDamage(SfFootVector *position, int sector, SfFootVector *normal, int texture, int type);

void EGSDisplayRegisterFootprint(uint8_t *footprint, int texture, int sector)
{
    SfFootVector normal;
    SfFootVector position;
    position.x = *(int *)(footprint + 20);
    position.y = *(int *)(footprint + 24);
    position.z = *(int *)(footprint + 28);
    position.y = -position.y;
    normal.x = *(short *)(footprint + 4);
    normal.y = *(short *)(footprint + 10);
    normal.z = *(short *)(footprint + 16);
    normal.y = -normal.y;
    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    EGSDisplayRegisterDamage(&position, sector, &normal, texture, 666);
}
/* SF3 unit: egs_display_remove_damage | EGSDisplayRemoveDamage */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_remove_damage.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSDisplayRemoveDamage(int object)
{
    extern struct { char pad[0x20]; int active; int object; char pad2[0x10]; } gDamagePolys[];
    int i;
    for (i = 0; i < 60; i++) {
        if (gDamagePolys[i].object == object)
            gDamagePolys[i].active = 0;
    }
}

/* SF3 unit: egs_display_ha_set_current_frame | EGSDisplayHASetCurrentFrame */
#include "sf3/recovered.h"

/* SF2 SYPHON.MAP names this routine. Scan the animation stream for a frame
 * and save its cursor and number on the display animation. */
int32_t EGSDisplayHASetCurrentFrame(uint8_t *display, int32_t id, uint32_t frame)
{
    uint8_t *ha = (uint8_t *)EGSDisplayGetHA(display, id);
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(display + 16) + 32);
    uint8_t *p;

    if (ha == 0)
        return 45;
    p = *(uint8_t **)(ha + 12);
    for (;;) {
        uint32_t f;
        uint32_t mask;
        int32_t i;
        uint8_t c;

        if ((p[0] >> 4) != 15)
            return 0;
        f = p[1];
        if (f == frame) {
            *(uint8_t **)(ha + 16) = p;
            *(uint32_t *)(ha + 20) = f;
            return 0;
        }
        p += 2;
        if (f == 252)
            return 46;
        {
            const volatile uint8_t *bytes = p;
            uint32_t high = bytes[0];
            uint32_t low = bytes[1];
            mask = low | (high << 8);
        }
        p += 2;
        for (i = 0; i < *(int32_t *)(model + 4); i++) {
            c = p[0];
            if (mask & 1) {
                if (!(c & 0x80))
                    p += 2;
                else if (c & 0x40)
                    p += 4;
                else if (!(c & 0x20))
                    p += 3;
                else
                    p += 6;
                if (f == 1 || i == 0)
                    p += 3;
            }
            mask >>= 1;
        }
    }
}

/* SF3 unit: egs_display_set_alternate_viewpoint | EGSDisplaySetAlternateViewpoint */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8001778C (556 bytes). EGSDisplaySetAlternateViewpoint: SF2 prototype SYPHON.MAP name (0x800172A0,
 * opcode-shape ratio 1.000 with the prototype body of that name). Own SF3 reconstruction. Mirrors the view matrix
 * (negates its first and third columns, m[i][0] and m[i][2]), clears the alternate-view flag at 0x801235B0 and copies the
 * matrix into the view record behind it, sets the view (GsSetView2 on 0x801228E4) and the GTE (EGSDisplaySetupGTE with
 * the identity matrix) and saves GsWSMATRIX to 0x80123600; then undoes the mirror, sets the view again and saves the
 * plain GsWSMATRIX to 0x80123640. The flag and the view matrix are one record (flag at +0, matrix at +4), which keeps
 * retail's per-access address forms. The data record names are placeholders (sf_*). */
void EGSDisplaySetAlternateViewpoint(void *view)
{
    typedef struct SfAltMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAltMatrix;
    typedef struct SfAltView { int32_t flag; SfAltMatrix view; } SfAltView;
    extern SfAltView sf_view_flag_801235B0;
    extern uint8_t sf_view_801228E4[];
    extern SfAltMatrix sf_ws_matrix_80123600;
    extern SfAltMatrix sf_ws_matrix_80123640;
    extern SfAltMatrix GsWSMATRIX;
    extern void GsSetView2(void *view);
    extern void EGSDisplaySetupGTE(void *matrix);
    extern uint8_t gEGSIdentityMatrix[];
    SfAltMatrix *m = view;

    sf_view_flag_801235B0.flag = 0;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    sf_view_flag_801235B0.view = *m;
    GsSetView2(sf_view_801228E4);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
    sf_ws_matrix_80123600 = GsWSMATRIX;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    sf_view_flag_801235B0.view = *m;
    GsSetView2(sf_view_801228E4);
    sf_ws_matrix_80123640 = GsWSMATRIX;
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}

/* SF3 unit: point_source_init | EGSDisplayPointSourceInit */
#include "sf3/recovered.h"

void EGSDisplayPointSourceInit(uint8_t *light)
{
    *(uint32_t *)light = 0;
    *(uint32_t *)(light + 8) = 0;
    *(uint32_t *)(light + 12) = 0;
    *(uint16_t *)(light + 22) = 0;
}

/* SF3 unit: point_source_frame | EGSDisplayPointSourceFrame */
#include "sf3/recovered.h"

void EGSDisplayPointSourceFrame(uint32_t *light, SfAddress frame)
{
    light[1] = frame;
}

/* SF3 unit: point_source_params | EGSDisplayPointSourceParams */
#include "sf3/recovered.h"

void EGSDisplayPointSourceParams(uint8_t *light, int16_t scale, uint32_t color)
{
    *(uint16_t *)(light + 22) = scale;
    *(uint32_t *)(light + 12) = color;
}

/* SF3 unit: point_source_control | EGSDisplayPointSourceOff EGSDisplayPointSourceOn */
#include "sf3/recovered.h"

uint32_t EGSDisplayPointSourceOn(uint32_t *light)
{
    if (light[0] || !light[1])
        return 0;
    light[0] = EGSListAdd(&sf3_point_source_head, (SfAddress)(uintptr_t)light);
    return 1;
}

uint32_t EGSDisplayPointSourceOff(uint32_t *light)
{
    if (!light[0])
        return 0;
    EGSListRemove(&sf3_point_source_head, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}

/* SF3 unit: flashlight_init | EGSDisplayFlashlightInit */
#include "sf3/recovered.h"

void EGSDisplayFlashlightInit(uint32_t *light)
{
    uint32_t mask = 0x00ffffff;
    int32_t i = 3;
    uint32_t *field = light + 3;
    light[3] = 0x50;
    light[4] = 0x0e;
    light[0] = 0;
    light[2] = 0;
    light[1] = 0;
    light[5] = 6;
    light[6] = 0;
    light[7] = mask;
    do {
        field[16] = 0;
        --i;
        --field;
    } while (i >= 0);
}

/* SF3 unit: flashlight_frame | EGSDisplayFlashlightFrame */
#include "sf3/recovered.h"

void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                               uint8_t enabled)
{
    light[1] = enabled != 0;
    light[2] = frame;
}

/* SF3 unit: flashlight_params | EGSDisplayFlashlightParams */
#include "sf3/recovered.h"

void EGSDisplayFlashlightParams(uint32_t *light, uint32_t red,
                                uint32_t green, uint32_t blue)
{
    light[3] = red;
    light[4] = green;
    light[5] = blue;
}

/* SF3 unit: display_flashlight_control | EGSDisplayFlashlightOff EGSDisplayFlashlightOn */
#include "sf3/recovered.h"

/* gFlashlightList is the SF2 prototype SYPHON.MAP name of the GP-relative
 * flashlight list head. A light's first word holds its list node; the word
 * at +8 must be set before it can be switched on. */
extern SfAddress gFlashlightList;

uint32_t EGSDisplayFlashlightOn(uint32_t *light)
{
    if (light[0] || !light[2])
        return 0;
    light[0] = EGSListAdd(&gFlashlightList, (SfAddress)(uintptr_t)light);
    return 1;
}

uint32_t EGSDisplayFlashlightOff(uint32_t *light)
{
    if (!light[0])
        return 0;
    EGSListRemove(&gFlashlightList, (SfListNode *)(uintptr_t)light[0]);
    light[0] = 0;
    return 1;
}
/* SF3 unit: egs_display_flashlight_sector | EGSDisplayFlashlightSector */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_flashlight_sector.c; names from the SF2 SYPHON.MAP. */

void EGSDisplayFlashlightSector(uint8_t *sector, uint32_t index, unsigned char on)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })


#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })


    if (index < 128) {
        *(int *)(sector + 4) |= 2;
        if (on) {
            BIT_ARRAY_SET(sector + 64, index);
        } else {
            BIT_ARRAY_CLEAR(sector + 64, index);
        }
    }
}

/* SF3 unit: display_collide | EGSDisplaySetCollideXZ EGSDisplaySetCollideY */
#include "sf3/recovered.h"

extern uint32_t gCollideXZ;
extern uint16_t gCollideY;
extern uint32_t gFineCollideXZ;

void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(uint16_t collide)
{
    gCollideY = collide;
}

/* SF3 unit: egs_display_split_screen | EGSDisplaySplitScreen */
/* EGSDisplaySplitScreen: names from the SF2 prototype SYPHON.MAP (0x800177B0); EGSCamera layout is a guess. */
#include <stdint.h>

typedef struct { int16_t x, y, w, h; } RECT;
typedef struct {
    uint8_t pad0[6];
    uint16_t flags;
    uint8_t mode;
    uint8_t pad1[3];
    RECT *viewport;
} EGSCamera; /* layout guess */

extern uint8_t gPlayerInfo[]; /* player info records, 1428 bytes each; +248 holds the camera handle */
extern uint8_t gSplitVertical;
extern RECT hR1;
extern RECT hR2;
extern RECT vR1;
extern RECT vR2;
extern void EGSCameraSetReferenceAnim(EGSCamera *camera, int anim);

void EGSDisplaySplitScreen(int anim1, int anim2)
{
    EGSCamera *cam1 = **(EGSCamera ***)(gPlayerInfo + 248);
    EGSCamera *cam2 = **(EGSCamera ***)(gPlayerInfo + 1428 + 248);

    cam1->flags |= 0x200;
    if (gSplitVertical) {
        cam1->viewport = &vR1;
    } else {
        cam1->viewport = &hR1;
    }
    EGSCameraSetReferenceAnim(cam1, anim1);
    cam2->flags |= 0x200;
    if (gSplitVertical) {
        cam2->viewport = &vR2;
    } else {
        cam2->viewport = &hR2;
    }
    cam2->mode = 0;
    EGSCameraSetReferenceAnim(cam2, anim2);
}


/* SF3 unit: display_text_over_movies | EGSDisplayTextOverMovies */
#include "sf3/recovered.h"

void EGSDisplayTextOverMovies(uint8_t *display, uint8_t enabled)
{
    if (enabled)
        *(uint16_t *)(display + 6) |= 4u;
    else
        *(uint16_t *)(display + 6) &= ~4u;
}

/* SF3 unit: egs_display_get_fuzzy_fogged_out_distance | EGSDisplayGetFuzzyFoggedOutDistance */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdisplay_get_fuzzy_fogged_out_distance.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned int EGSDisplayGetFuzzyFoggedOutDistance(void)
{
    extern unsigned int gTerrainFog;
    unsigned int fog = gTerrainFog;
    unsigned int near = fog & 0xffff;
    unsigned int shift = (fog >> 16) - 1;
    unsigned int dist = near + ((4096 - near) >> shift);
    if (near >= 4096)
        return 15000;
    return dist + (dist >> 2);
}

/* SF3 unit: display_flush_camera | EGSDisplayFlushCamera */
#include "sf3/recovered.h"

void EGSDisplayFlushCamera(uint8_t *display)
{
    EGSListFlush((SfAddress *)(display + 0x8C));
    EGSListFlush((SfAddress *)(display + 0x90));
    EGSListFlush((SfAddress *)(display + 0x94));
    EGSListFlush((SfAddress *)(display + 0x98));
    *(uint32_t *)(display + 0x9C) = 0;
}

/* SF3 unit: display_no_sort | EGSDisplayNoSort */
#include "sf3/recovered.h"

void EGSDisplayNoSort(void)
{
    DrawSync(0);
}

/* SF3 unit: display_reset_ots | EGSDisplayResetOTs */
#include "sf3/recovered.h"

/* gCameraID and gOtbl are SF2 prototype SYPHON.MAP names; ordering-table
 * entries are 20 bytes, two per camera (authored view). */
typedef struct SfOrderingTable20 {
    uint32_t head;
    uint32_t unknown_04[4];
} SfOrderingTable20;

extern uint16_t gCameraID;
extern SfOrderingTable20 gOtbl[];

void EGSDisplayResetOTs(void)
{
    int32_t unused[1];
    int32_t i;
    for (i = 0; i < gCameraID * 2; i++)
        gOtbl[i].head = 0;
}
/* SF3 unit: egs_display_fog_sprite | EGSDisplayFogSprite */
#include <stdint.h>

/* EGSDisplayFogSprite: SF2 SYPHON.MAP name by position (follows EGSDisplayResetOTs; SF3 324 vs SF2 316 bytes).
 * Fades a sprite's RGB (+20..+22) towards black with depth z between the terrain fog near distance (gTerrainFog low
 * half) and its far distance (near + ((4096 - near) >> (shift - 1))); black beyond far. Only while fog is enabled.
 * gTerrainFogEnable is a guessed name. */
extern int32_t gTerrainFog;
extern int32_t gTerrainFogEnable; /* name is a guess */

void EGSDisplayFogSprite(uint8_t *sprite, int32_t z)
{
    int32_t fog = gTerrainFog;
    int32_t near = fog & 0xFFFF;
    int32_t shift = (fog >> 16) - 1;
    int32_t far = near + ((4096 - near) >> shift);
    int32_t range = far - near;

    if (gTerrainFogEnable != 0 && near < z && range > 0) {
        int32_t left = far - z;
        int32_t r, g, b;

        if (z >= far) {
            sprite[22] = 0;
            sprite[21] = 0;
            sprite[20] = 0;
            return;
        }
        r = sprite[20] * left / range;
        g = sprite[21] * left / range;
        b = sprite[22] * left / range;
        sprite[20] = r;
        sprite[21] = g;
        sprite[22] = b;
    }
}
/* SF3 unit: egs_display_monitor_init | EGSDisplayMonitorInit */
#include "sf3/recovered.h"

/* EGSDisplayMonitorInit: SF2 SYPHON.MAP name by position (EGSDisplayFogSprite, EGSDisplayMonitorInit,
 * EGSDisplayMonitorOn in both games; SF3 348 vs SF2 272 bytes). Allocates a 92-byte monitor record for 'owner'
 * (size 140, two cleared tables at +12 and +28) and creates the shared monitor camera (gMonitorCam) on first use from
 * the default position and angles (sf3_monitor_camera_position / sf3_monitor_camera_angles: AUTHORED names). */
typedef struct {
    int16_t v[4];
} SfMonitorAngles;

extern const SfOffset4 sf3_monitor_camera_position; /* AUTHORED name */
extern SfMonitorAngles sf3_monitor_camera_angles;   /* AUTHORED name */
extern SfAddress gMonitorCam;

uint8_t *EGSDisplayMonitorInit(int32_t owner)
{
    uint8_t *mon = (uint8_t *)EGSMemMalloc(92);
    int32_t i;

    if (gMonitorCam == 0) {
        SfOffset4 position = sf3_monitor_camera_position;
        SfMonitorAngles angles = sf3_monitor_camera_angles;

        EGSCameraCreate(0, &position, 0, (uint8_t *)&angles, 4, 11, 100, &gMonitorCam);
    }
    mon[0] = 0;
    *(int16_t *)(mon + 4) = 0;
    *(int16_t *)(mon + 6) = 140;
    *(int32_t *)(mon + 8) = owner;
    for (i = 3; i >= 0; i--)
        ((int32_t *)(mon + 12))[i] = 0;
    for (i = 15; i >= 0; i--)
        ((int32_t *)(mon + 28))[i] = 0;
    return mon;
}
/* SF3 unit: egsdisplay_monitor_on | EGSDisplayMonitorOn */
#include "sf3/recovered.h"

/* EGSDisplayMonitorOn: SYPHON.MAP name. Turns the monitor camera (gMonitorCam) on for 'anim': screen rectangle
 * (sf_egs_display_monitor_rect_8011ed6c, AUTHORED name), mode 3, size 140, the animation and its frame, flag bit 0 and the
 * current level serial (sf_level_serial_8012099c, AUTHORED name). */
void EGSDisplayMonitorOn(uint8_t *anim)
{
    typedef struct {
        int32_t frame;
        int16_t size;
        uint16_t flags;
        uint8_t mode;
        uint8_t pad9[3];
        void *rect;
        uint8_t pad16[4];
        int32_t active;
        uint8_t pad24[132];
        int32_t serial;
        uint8_t *anim;
    } EGSMonitor;
    extern EGSMonitor *gMonitorCam;
    extern uint8_t sf_egs_display_monitor_rect_8011ed6c[8];
    extern int32_t sf_level_serial_8012099c[];
    EGSMonitor *m = gMonitorCam;

    m->rect = sf_egs_display_monitor_rect_8011ed6c;
    m->active = 1;
    m->mode = 3;
    m->size = 140;
    m->frame = *(int32_t *)(anim + 8);
    m->anim = anim;
    m->serial = sf_level_serial_8012099c[0];
    m->flags |= 1;
}
