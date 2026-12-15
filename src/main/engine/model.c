/* SF3 unit: loop_through_bit_field | LoopThroughBitField */
#include <stdint.h>
#include "sf3/gte.h"

/* LoopThroughBitField: name from the SF2 prototype SYPHON.MAP (caller CreateMonitorAnimList). Walks 'count' words
 * of a bit field, each from its highest set bit down (GTE leading-zero count), and adds the object that belongs
 * to each set bit to the list with EGSListAdd: flag != 0 -> gTerrSector[index] (64-byte records) +0, skipped when its
 * header (+16) -> +32 is -1; flag == 0 -> gameObjectsInfo[index] (76-byte records) +52 -> +8.
 * As in retail, the leading-zero count is skipped for words with bit 31 set and 'bit' keeps its previous value.
 * Globals named from the prototype map: gTerrSector (64-byte sector records), gameObjectsInfo. */
extern uint8_t *gTerrSector;
extern uint8_t *gameObjectsInfo;
extern void *EGSListAdd(void *list, void *item);

void LoopThroughBitField(void *list, uint32_t *bits, int count, uint8_t flag)
{
    int base = 0;
    int bit = 0;
    int32_t w;
    uint8_t *item;
    int idx;

    for (; count > 0; count--, base += 32) {
        w = *bits++;
        for (;;) {
            if (w >= 0) {
                bit = 0;
                gte_lzc(bit, w);
            }
#ifdef SF_PS1_MATCHING
            /* empty register barrier (listed in ASM-BARRIER-FUNCTIONS.txt): keeps the "li v0,31" below out of the
             * bltz delay slot, as in retail */
            __asm__ volatile ("" : : : "$2");
#endif
            bit = 31 - bit;
            if (bit < 0) break;
            idx = base + bit;
            if (flag) {
                item = *(uint8_t **)(gTerrSector + idx * 64);
            } else {
                item = *(uint8_t **)(*(uint8_t **)(gameObjectsInfo + idx * 76 + 52) + 8);
            }
            if (!flag || *(int32_t *)(*(uint8_t **)(item + 16) + 32) != -1) {
                EGSListAdd(list, item);
            }
            w &= ~(1 << bit);
        }
    }
}
/* SF3 unit: create_monitor_anim_list | CreateMonitorAnimList */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_create_monitor_anim_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int CreateMonitorAnimList(char *monitor)
{
    extern void LoopThroughBitField(int *, char *, int, int);
    int list = 0;
    LoopThroughBitField(&list, monitor + 12, 4, 1);
    LoopThroughBitField(&list, monitor + 28, 16, 0);
    return list;
}

/* SF3 unit: egs_display_monitor_off | EGSDisplayMonitorOff */
/* EGSDisplayMonitorOff: name by position from the SF2 prototype SYPHON.MAP; monitor layout and the
 * global name gEGSMonitor are guesses. */
#include <stdint.h>
typedef struct {
    int32_t active;
    uint16_t pad4;
    uint16_t flags;
    uint8_t pad8[152];
    int32_t anim;
} EGSMonitor;
extern EGSMonitor *gEGSMonitor;

void EGSDisplayMonitorOff(void)
{
    EGSMonitor *m = gEGSMonitor;
    m->anim = 0;
    m->active = 0;
    m->flags &= ~1;
}


/* SF3 unit: animation | EGSAnimGetBox */
#include "sf3/recovered.h"

int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output)
{
#ifdef SF_PS1_MATCHING
    const SfOffset4 *source = (const SfOffset4 *)(uintptr_t)animation->bounds;
    SfOffset4 *destination = (SfOffset4 *)output;
    (void)reserved;
    destination[0] = source[0];
    destination[1] = source[1];
#else
    const volatile uint32_t *source = (const volatile uint32_t *)(uintptr_t)animation->bounds;
    volatile uint32_t *destination = output->word;
    uint32_t a, b, c, d;
    (void)reserved;
    /* The two 16-byte groups are sequential. A single 32-byte copy would
     * change behavior for overlapping source and output buffers. */
    a = source[0]; b = source[1];
    c = source[2]; d = source[3];
    destination[0] = a; destination[1] = b;
    destination[2] = c; destination[3] = d;
    a = source[4]; b = source[5];
    c = source[6]; d = source[7];
    destination[4] = a; destination[5] = b;
    destination[6] = c; destination[7] = d;
#endif
    return 0;
}

/* SF3 unit: anim_get_frame | EGSAnimGetFrame */
#include "sf3/recovered.h"

int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame)
{
    if (animation == 0)
        return 1;
    *frame = animation->frame;
    return 0;
}

/* SF3 unit: egs_anim_init_box | EGSAnimInitBox */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsanim_init_box.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSAnimInitBox(int *box, short *def)
{
    extern void EGSDisplayGetSectorBox(short *, int *);
    unsigned int flags = box[10];
    if (flags & 0x4000000) {
        box[0] = def[5];
        box[1] = def[6];
        box[2] = def[7];
        box[4] = def[8];
        box[5] = def[9];
        box[6] = def[10];
    } else if (flags & 0x1000000) {
        EGSDisplayGetSectorBox(def, box);
    }
    return 0;
}

/* SF3 unit: egs_anim_show_detail_def | EGSAnimShowDetailDef */
/* EGSAnimShowDetailDef: name from SF3 linker symbols / SF2 prototype map naming; layout is a guess. */
#include <stdint.h>
extern void EGSAnimInitBox(void *anim, void *def);

void EGSAnimShowDetailDef(uint8_t *detail)
{
    uint8_t *anim = *(uint8_t **)(detail + 16);
    detail[10] |= 4;
    EGSAnimInitBox(anim, *(void **)(anim + 36));
}


/* SF3 unit: egs_anim_hide_detail_def | EGSAnimHideDetailDef */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsanim_hide_detail_def.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSAnimHideDetailDef(char *def)
{
    extern void EGSAnimInitBox(char *, int);
    char *anim;
    def[10] &= ~4;
    anim = *(char **)(def + 0x10);
    EGSAnimInitBox(anim, *(int *)(anim + 0x20));
}

/* SF3 unit: egs_anim_hmd_link_model | EGSAnimHMDLinkModel */
#include "sf3/recovered.h"

/* EGSAnimHMDLinkModel: SYPHON.MAP name. Finds tmd in the zero-terminated masterAnimTMDs list (at most maxMasterAnims
 * entries) and links the matching masterAnims entry into the anim (+16); returns 0, or 15 when it is not found. */
int EGSAnimHMDLinkModel(char *anim, int tmd)
{
    struct anim_hmd { int pad[4]; int model; };
    extern short maxMasterAnims;
    extern int *masterAnims;
    extern int *masterAnimTMDs;
    int i;
    short count = maxMasterAnims;
    for (i = 0; i < count; i++) {
        if (masterAnimTMDs[i] == 0)
            break;
        if (masterAnimTMDs[i] == tmd) {
            ((struct anim_hmd *)anim)->model = masterAnims[i];
            return 0;
        }
    }
    return 15;
}
/* SF3 unit: anim_face_calculate_unit_normal | EGSAnimFaceCalculateUnitNormal */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/anim_face_normal.c with the SF3 operand order of OuterProduct0. EGSAnimFaceCalculateUnitNormal
 * is a GUESSED name: SF3-only copy of AnimFaceCalculateUnitNormal in the EGSAnim block (the SYPHON.MAP name belongs to
 * SF3 0x8009D798). */

void EGSAnimFaceCalculateUnitNormal(uint8_t *face)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    extern void LOSVectorNormal(int32_t *in, int32_t *out);
    int32_t a[4];
    int32_t b[4];
    int32_t n[4];
    int16_t *normal = *(int16_t **)(face + 8);
    a[0] = (*(int16_t **)(face + 0x20))[0] - (*(int16_t **)(face + 0x1C))[0];
    a[1] = (*(int16_t **)(face + 0x20))[1] - (*(int16_t **)(face + 0x1C))[1];
    a[2] = (*(int16_t **)(face + 0x20))[2] - (*(int16_t **)(face + 0x1C))[2];
    b[0] = (*(int16_t **)(face + 0x18))[0] - (*(int16_t **)(face + 0x1C))[0];
    b[1] = (*(int16_t **)(face + 0x18))[1] - (*(int16_t **)(face + 0x1C))[1];
    b[2] = (*(int16_t **)(face + 0x18))[2] - (*(int16_t **)(face + 0x1C))[2];
    OuterProduct0(b, a, n); /* SF3 swaps the operands (SF2: a, b) */
    LOSVectorNormal(n, n);
    normal[0] = n[0];
    normal[1] = n[1];
    normal[2] = n[2];
}

/* SF3 unit: egs_display_gmd_find | iEGSDisplayGMDFind */
#include <stdint.h>

/* iEGSDisplayGMDFind: name as used by its callers (SF2 prototype SYPHON.MAP; SF3 0x80018560 follows
 * EGSAnimFaceCalculateUnitNormal). Tests a GMD face against the camera: computes the face's unit
 * normal, checks which side of the face the camera position lies on (optionally flipping the
 * normal and reporting it through *flipped), then returns 1 when the angle between the normal and
 * the view direction is outside the 0x97B000 threshold. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } VEC4;

typedef struct {
    uint8_t pad0[4];
    int16_t dir0;
    uint8_t pad6[4];
    int16_t dir1;
    uint8_t pad12[4];
    int16_t dir2;
    uint8_t pad18[2];
    int32_t px, py, pz;
} GMDView;

typedef struct {
    uint8_t pad0[12];
    int16_t nx, ny, nz;
    uint8_t pad18[6];
    int16_t *v0;
} GMDFace;

extern void EGSAnimFaceCalculateUnitNormal(GMDFace *face);

int iEGSDisplayGMDFind(GMDFace *face, GMDView **view, uint8_t twoSided, uint8_t *flipped)
{
    VEC4 dir;
    VEC4 pos;
    VEC4 nrm;
    struct { VEC4 d; int32_t dot; } t;
    GMDView *v = *view;

    pos.vx = v->px;
    pos.vy = v->py;
    pos.vz = v->pz;
    pos.vy = -pos.vy;
    dir.vx = v->dir0;
    dir.vy = v->dir1;
    dir.vz = v->dir2;
    dir.vy = -dir.vy;
    pos.vy = -pos.vy;
    dir.vy = -dir.vy;
    EGSAnimFaceCalculateUnitNormal(face);
    nrm.vx = face->nx;
    nrm.vy = face->ny;
    nrm.vz = face->nz;
    *flipped = 0;
    t.d.vx = pos.vx - face->v0[0];
    t.d.vy = pos.vy - face->v0[1];
    t.d.vz = pos.vz - face->v0[2];
    t.dot = nrm.vx * t.d.vx + nrm.vy * t.d.vy + nrm.vz * t.d.vz;
    if (t.dot < 0) {
        if (!twoSided)
            return 0;
        nrm.vx = -nrm.vx;
        nrm.vy = -nrm.vy;
        nrm.vz = -nrm.vz;
        *flipped = 1;
    }
    t.dot = nrm.vx * dir.vx + nrm.vy * dir.vy + nrm.vz * dir.vz;
    return t.dot <= 0x97B000;
}

/* SF3 unit: sf_func_80018728 | sf_func_80018728 */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* SF3 MAIN 0x80018728 (580 bytes). sf_func_80018728 (no attested name; other SF3 rows call this address under the
 * guess iEGSDisplayGMDApply): twin of SF2 sf_func_800182E0 (opcode shape identical, 580 bytes), ported unchanged from
 * SF2 claude/sf2-match-main 6418a5a (src/recovered/sf2_claude_main_r22.c); SF3 symbol addresses only. GMD face facing
 * test (descriptive guess; SF3 uses the guessed name iEGSDisplayGMDApply for its copy): for a face record whose vertex
 * count (+0x14) is not 3 and when the test flag is set, transforms the four vertices (+0x18 pointers to int16 x/y/z, y
 * negated) to screen space, and for each of the two triangles (0,1,3) and (1,2,3) that is not wholly in front (some
 * screen z <= 0) takes the screen-space cross product z with OuterProduct0 and returns 0 when its sign disagrees with
 * the ccw flag; otherwise returns 1. Fresh C; the edge vectors are filled completely and their z cleared afterwards
 * (b.z then a.z), and the cross-product z is read into a local */
int32_t DisplayTestGmdFaceFacing(uint8_t *poly, int32_t unused, uint8_t test, uint8_t ccw)
{
    typedef struct { int32_t x, y, z, pad; } SfQuadVec;
    typedef struct { int16_t x, y, z; } SfQuadPoint;
    extern void EGSDisplayTransformWorldToScreen(SfQuadVec *world, SfQuadVec *screen);
    extern void OuterProduct0(SfQuadVec *a, SfQuadVec *b, SfQuadVec *out);
    SfQuadVec w;
    SfQuadVec s[4];
    SfQuadVec a;
    SfQuadVec b;
    SfQuadVec c;
    SfQuadVec a2;
    SfQuadVec b2;
    SfQuadVec c2;
    int32_t n;
    int32_t i;
    int32_t z;
    SfQuadPoint **v;

    n = *(int32_t *)(poly + 20);
    v = (SfQuadPoint **)(poly + 24);
    if (n == 3 || !test)
        return 1;
    for (i = 0; i < n; i++) {
        w.x = v[i]->x;
        w.y = v[i]->y;
        w.z = v[i]->z;
        w.y = -w.y;
        EGSDisplayTransformWorldToScreen(&w, &s[i]);
        s[i].y = -s[i].y;
    }
    if (s[0].z <= 0 || s[1].z <= 0 || s[3].z <= 0) {
        a.x = s[0].x - s[1].x;
        a.y = s[0].y - s[1].y;
        a.z = s[0].z - s[1].z;
        b.x = s[3].x - s[1].x;
        b.y = s[3].y - s[1].y;
        b.z = s[3].z - s[1].z;
        b.z = 0;
        a.z = 0;
        OuterProduct0(&a, &b, &c);
        z = c.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    if (s[1].z <= 0 || s[2].z <= 0 || s[3].z <= 0) {
        a2.x = s[1].x - s[2].x;
        a2.y = s[1].y - s[2].y;
        a2.z = s[1].z - s[2].z;
        b2.x = s[3].x - s[2].x;
        b2.y = s[3].y - s[2].y;
        b2.z = s[3].z - s[2].z;
        b2.z = 0;
        a2.z = 0;
        OuterProduct0(&a2, &b2, &c2);
        z = c2.z;
        if (z > 0 && !ccw)
            return 0;
        if (z < 0 && ccw)
            return 0;
    }
    return 1;
}

/* SF3 unit: egs_display_gmd_find_and_apply | EGSDisplayGMDFindAndApply */
/* EGSDisplayGMDFindAndApply - NAME IS A GUESS (SF3 routine between EGSAnimHMDLinkModel and EGSDisplayGetGMDTextureInfo with
 * no SF2 map counterpart). Looks an entry up with iEGSDisplayGMDFind (0x80018560, guessed name) and, when found, applies
 * it with iEGSDisplayGMDApply (0x80018728, guessed name); returns 1 when the apply step succeeded. */
#include <stdint.h>
extern uint8_t iEGSDisplayGMDFind(void *a, void *b, uint8_t c, uint8_t *out);
extern uint8_t iEGSDisplayGMDApply(void *a, void *b, uint8_t c, uint8_t v);

int EGSDisplayGMDFindAndApply(void *a, void *b, uint8_t c)
{
    uint8_t v;
    int result = 0;

    if (iEGSDisplayGMDFind(a, b, c, &v))
        result = iEGSDisplayGMDApply(a, b, c, v) != 0;
    return result;
}


/* SF3 unit: egs_display_calculate_hmd_terrain_lighting | EGSDisplayCalculateHMDTerrainLighting */
#include "sf3/recovered.h"

int32_t EGSDisplayCalculateHMDTerrainLighting(uint8_t *node, uint8_t *obj, int16_t *out)
{
    typedef struct {
        uint8_t prefix[16];
        int16_t coords[4];
        int32_t count;
        int32_t sums[3];
        int32_t pad[2];
    } SfLightAcc;
    extern void EGSDisplayPointColor(void *light, SfLightAcc *acc);
    SfLightAcc acc;
    int32_t pos[4];
    uint8_t *m;
    int32_t *b;
    int32_t n;
    /* Retail keeps a zero in $s2 across the light walk but returns a literal 0; the $18 hint and
     * the empty asm use on the divide path reproduce that and emit no instructions. */
    register int32_t ret __asm__("$18") = 0;

    m = *(uint8_t **)(obj + 0xC);
    acc.coords[0] = *(int32_t *)(m + 0x14);
    acc.coords[1] = *(int32_t *)(m + 0x18);
    acc.coords[2] = *(int32_t *)(m + 0x1C);
    acc.sums[2] = 0;
    acc.sums[1] = 0;
    acc.sums[0] = 0;
    acc.count = 0;
    EGSFrameGetPosition(*(SfFrame **)(obj + 0xC), 0, (uint32_t *)pos);
    for (; node != 0; node = *(uint8_t **)(node + 8)) {
        b = *(int32_t **)(*(uint8_t **)node + 0x10);
        if ((b[10] & 0x1000000) && pos[0] > b[0] && pos[0] < b[4] && pos[2] > b[2] && pos[2] < b[6])
            EGSDisplayPointColor((void *)b[8], &acc);
    }
    n = acc.count;
    if (n != 0) {
        out[0] = (acc.sums[0] / n) << 4;
        out[1] = (acc.sums[1] / n) << 4;
        out[2] = (acc.sums[2] / n) << 4;
        __asm__("" : : "r"(ret));
        return 0;
    }
    out[2] = 0;
    out[1] = 0;
    out[0] = 0;
    return 0;
}

/* SF3 unit: display_get_hmd_sector | EGSDisplayGetHMDSector */
#include "sf3/recovered.h"

SfAddress EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd)
{
    int32_t point[3];
    const int32_t *frame = (const int32_t *)(uintptr_t)
        *(const SfAddress *)(hmd + 12);

    point[0] = frame[5];
    point[1] = frame[6];
    point[2] = frame[7];
    point[1] = (int32_t)(0u - (uint32_t)point[1]);
    return EGSDisplayGetPointSector(display, point);
}

/* SF3 unit: display_get_anim_sector | EGSDisplayGetAnimSector */
/* EGSDisplayGetAnimSector: name by position from the SF2 prototype SYPHON.MAP (between
 * EGSDisplayGetHMDSector and HMDInitOT, as in SF3). The SF3 body differs from the SF2 one:
 * it only reports whether the HMD's sector exists and has a nonzero first word. */
#include <stdint.h>

extern uint32_t *EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd);

int32_t EGSDisplayGetAnimSector(const uint8_t *display, const uint8_t *hmd)
{
    uint32_t *sector = EGSDisplayGetHMDSector(display, hmd);

    if (sector != 0 && *sector != 0)
        return 1;
    return 0;
}

/* SF3 unit: hmd_init_ot | HMDInitOT */
/* HMDInitOT: name by position from the SF2 prototype SYPHON.MAP (between EGSDisplayGetAnimSector and
 * EGSDisplayInfraredOn); hmdOtbl from the SF2 map. Allocates and clears the 24 HMD ordering tables: 1024-byte tables,
 * except 8-byte ones for every table with index bit 1 set unless the display mode byte (gDisplayLevelType, guessed
 * name) is 11. Returns the number of bytes allocated. */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
extern GsOT hmdOtbl[];
extern uint8_t gDisplayLevelType;
extern uint32_t *EGSMemMalloc(int size);
extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);

int HMDInitOT(void)
{
    int total = 0;
    int i = 0;
    int length = 8;
    int off = 0;
    int size;
    int full = gDisplayLevelType == 11;

loop:
    if (full || !(i & 2))
        size = 1024;
    else
        size = 8;
    *(uint32_t *)((uint8_t *)hmdOtbl + off) = length;
    *(uint32_t **)((uint8_t *)hmdOtbl + off + 4) = EGSMemMalloc(size);
    GsClearOt(0, 0, (GsOT *)((uint8_t *)hmdOtbl + off));
    total += size;
    i++;
    off += 20;
    if (i < 24)
        goto loop;
    return total;
}

/* SF3 unit: egsdisplay_infrared_on | EGSDisplayInfraredOn */
#include "sf3/recovered.h"

/* EGSDisplayInfraredOn: SF2 prototype SYPHON.MAP name (positional). Switches the camera to infrared mode: picks the
 * mode's colour from gInfraredColors, sizes the image buffers (11000 bytes) and, when infrared was off, carves five
 * image buffers out of the packet area, flags the camera (+6 bit 0x10) and resets the image pointer. Ported from SF2
 * main-a (SF3 has no per-level buffer size). Globals other than gInfraredMode/gImagePtr carry SF2 names. */
void EGSDisplayInfraredOn(uint8_t *camera, uint32_t mode)
{
    typedef struct { int32_t f0; int32_t f4; int32_t f8; uint8_t *data; uint8_t pad16[48]; int32_t f64; } SfImage;
    extern uint32_t gInfraredMode;
    extern int32_t gInfraredColor;
    extern int32_t gInfraredColors[];
    extern uint32_t gImageSize;
    extern int32_t gImagePtr;
    extern SfImage gImages[5];
    extern uint8_t *EGSDisplayPacketAreaMalloc_l(int32_t size) __asm__("EGSDisplayPacketAreaMalloc");
    uint32_t prev = gInfraredMode;
    uint8_t *mem;
    int i;
    uint32_t step;

    gImageSize = 11000;
    gInfraredColor = gInfraredColors[mode];
    gInfraredMode = mode;
    if (!prev) {
        mem = EGSDisplayPacketAreaMalloc_l(gImageSize * 5);
        step = gImageSize / 4 * 4;
        *(uint16_t *)(camera + 6) |= 0x10;
        for (i = 0; i < 5; i++) {
            gImages[i].data = mem;
            mem += step;
            gImages[i].f4 = 0;
            gImages[i].f64 = 0;
        }
        gImagePtr = 0;
    }
}
/* SF3 unit: display_infrared_off | EGSDisplayInfraredOff */
#include "sf3/recovered.h"

void EGSDisplayInfraredOff(uint8_t *display)
{
    if (sf3_infrared_active) {
        uint16_t flags = *(const uint16_t *)(display + 6);

        sf3_infrared_active = 0;
        *(uint16_t *)(display + 6) = flags & 0xffefu;
        EGSDisplayPacketAreaFree();
    }
}

/* SF3 unit: egs_display_setup_damage | egsDisplaySetupDamage */
#include <stdint.h>

extern uint16_t gCameraID;

/* egsDisplaySetupDamage: SYPHON.MAP name. Builds the zero-terminated damage-polygon list for 'id' in the scratchpad
 * (0x1F800000): the damage table is the object's table (+16) unless a camera (gCameraArray, 480-byte records) watches
 * that id (+156), in which case the camera's table (+308) is used; the matching 60-byte entry's polygon words
 * (count +12, words from +16) are copied out. */
void egsDisplaySetupDamage(uint8_t *obj, int32_t id)
{
    typedef struct { uint8_t pad[156]; int32_t id; uint8_t pad2[148]; uint8_t damage[172]; } SfCam;
    extern SfCam sCams[] __asm__("gCameraArray");
    uint32_t *out = (uint32_t *)0x1F800000;
    int32_t i;
    int32_t j;
    int32_t n;
    uint8_t *list = *(uint8_t **)(obj + 16);
    uint8_t *e;
    SfCam *cam;

    for (i = 0; i < gCameraID; i++) {
        cam = &sCams[i];
        if (id == cam->id)
            list = cam->damage;
    }
    if (list != 0) {
        for (i = 0; i < *(int32_t *)list; i++) {
            e = *(uint8_t **)(list + 4) + i * 60;
            if (*(int32_t *)e == id) {
                n = *(int32_t *)(e + 12);
                for (j = 0; j < n; j++)
                    *out++ = ((uint32_t *)(e + 16))[j];
                break;
            }
        }
    }
    *out = 0;
}

/* SF3 unit: do_sort_hmd | DoSortHMD */
#include "sf3/recovered.h"

int DoSortHMD(uint32_t *flags, void *ot, void *pri, uint8_t *hmd)
{
    extern void EGSFrameUpdateHierarchy_l(void *frame) __asm__("EGSFrameUpdateHierarchy");
    extern uint8_t gDLA_npc_gun_flash[];
    extern uint8_t gDLA_none[];
    extern uint8_t *gHMDDLA;
    extern int16_t GsLIGHTWSMATRIX[];
    extern void egsDisplaySetupDamage_l(uint32_t *flags, uint8_t *hmd) __asm__("egsDisplaySetupDamage");
    extern int EGSDisplaySortSmallHMD_l(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) __asm__("EGSDisplaySortSmallHMD");
    extern int EGSDisplaySortHMD_l(uint32_t *flags, void *ot, void *pri, uint8_t *hmd) __asm__("EGSDisplaySortHMD");
    uint8_t small = *flags & 1;
    int32_t dir[4];
    int result;

    if (*(uint32_t *)(hmd + 8) & 0xa0) {
        EGSFrameUpdateHierarchy_l(*(void **)(hmd + 12));
        hmd[8] &= 0x7f;
    }
    if (hmd[8] & 0x14) {
        if (hmd[8] & 4) {
            hmd[8] &= ~4;
        }
        return 0;
    }
    if (hmd[10] & 0x10) {
        int16_t *m = **(int16_t ***)(hmd + 24);
        uint8_t *dla = **(uint8_t ***)(hmd + 28);
        int x = m[2];
        int y;
        int z;
        dir[0] = x;
        y = m[5];
        dir[1] = y;
        z = m[8];
        dir[1] = -y;
        dir[2] = z;
        if (dla == gDLA_npc_gun_flash) {
            dir[0] = -x;
            dir[1] = y;
            dir[2] = -z;
        }
        gHMDDLA = dla;
        GsLIGHTWSMATRIX[0] = dir[0];
        GsLIGHTWSMATRIX[1] = dir[1];
        GsLIGHTWSMATRIX[2] = dir[2];
    }
    egsDisplaySetupDamage_l(flags, hmd);
    if (small) {
        result = EGSDisplaySortSmallHMD_l(flags, ot, pri, hmd);
    } else {
        result = EGSDisplaySortHMD_l(flags, ot, pri, hmd);
    }
    hmd[8] |= 0x40;
    gHMDDLA = gDLA_none;
    return result;
}

/* SF3 unit: init_images | InitImages */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_init_images.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void InitImages(void)
{
    extern char gImages[];
    extern int gImagePtr;
    int i;
    for (i = 4 * 68; i >= 0; i -= 68)
        *(int *)(gImages + i + 4) = 0;
    gImagePtr = 0;
}

/* SF3 unit: hmd_sort_offset | EGSDisplayHMDSortOffset */
#include "sf3/recovered.h"

int32_t EGSDisplayHMDSortOffset(const uint8_t *camera, const uint8_t *display)
{
    uint8_t selected = (SfAddress)(uintptr_t)display ==
        *(const SfAddress *)(camera + 0x9c);
    uint32_t flags = *(const uint32_t *)(display + 0x14);
    int32_t offset;

    if (flags & 0x01000000u)
        return (int32_t)flags >> 25;
    if (selected)
        offset = *(const int16_t *)(camera + 0x1a2);
    else
        offset = *(const int8_t *)(display + 0x16);
    if ((*(const uint16_t *)(gCameraArray + 6) & 0x40u) == 0)
        return offset;
    return (int16_t)(offset - 20);
}

/* SF3 unit: hmd_animation_callback | EGSHMDSetAnimationFinishedCallback */
#include "sf3/recovered.h"

void EGSHMDSetAnimationFinishedCallback(SfAddress callback)
{
    mEGSHMDAnimationFinishedCallback = callback;
}

