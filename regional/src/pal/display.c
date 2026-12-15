/* SF3 unit: display_add_movie | EGSDisplayAddMovie */
#include "sf3/recovered.h"

/*
 * PAL builds only. The US routine (src/recovered/display_add_movie.c) leaves the
 * display alone; PAL also switches the libgs display environment to a
 * 240-line screen while a movie plays. The stored halfword is DISPENV.screen.h
 * of the SDK global GsDISPENV (name from the SF2 prototype SYPHON.MAP; field at
 * GsDISPENV + 14). Only that halfword is accessed, so it is bound as its own
 * minimum view symbol rather than a full DISPENV declaration.
 */
extern int16_t sf3_GsDISPENV_screen_h;

int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    if (*(uint16_t *)(movie + 6) & 2)
        return 29;
    sf3_GsDISPENV_screen_h = 240;
    *(uint16_t *)(movie + 6) |= 2;
    return 0;
}

/* SF3 unit: delete_movie | EGSDisplayDeleteMovie */
#include "sf3/recovered.h"

/*
 * PAL builds only: restore the 254-line PAL screen height when a movie ends.
 * sf3_GsDISPENV_screen_h is GsDISPENV.screen.h (see display_add_movie.c).
 */
extern int16_t sf3_GsDISPENV_screen_h;

int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    sf3_GsDISPENV_screen_h = 254;
    return 0;
}

/* SF3 unit: egs_display_sort_screen_overlay | EGSDisplaySortScreenOverlay */
/* PAL adaptation of src/recovered/egs_display_sort_screen_overlay.c. Address notes below refer to US. */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdisplay_sort_screen_overlay.c; names from the SF2 SYPHON.MAP. */

void EGSDisplaySortScreenOverlay(unsigned char *rgb, int abr, uint8_t *ot)
{
    struct tile { unsigned int tag_addr : 24; unsigned int len : 8; unsigned char r, g, b, code; short x, y, w, h; };
    struct drawmode { int tag; int code[2]; };
    extern uint8_t *GsOUT_PACKET_P;
    extern void SetDrawMode(struct drawmode *, int, int, int, int);
    struct tile t;
    struct drawmode dm;
    uint8_t *packet = GsOUT_PACKET_P;
    t.len = 3;
    t.code = 0x60;
    t.x = -208;
    t.y = -136;
    t.w = 416;
    t.h = 287;
    t.code |= 2;
    t.r = rgb[0];
    t.g = rgb[1];
    t.b = rgb[2];
    EGSMiscMemcpy(packet, &t, 4);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 16;
    SetDrawMode(&dm, 0, 1, GetTPage(2, abr, 0, 0) & 0xffff, 0);
    EGSMiscMemcpy(packet, &dm, 3);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 12;
    GsOUT_PACKET_P = packet;
}

/* SF3 unit: egs_display_sort | EGSDisplaySort */
#include "sf3/main_names.h"
/* PAL adaptation of src/recovered/egs_display_sort.c. Address notes below refer to US. */
#include <stdint.h>
#include "sf3/scratchpad.h"

/* EGSDisplaySort 0x800142F4 (3,316 B). Name: SF2 prototype SYPHON.MAP name of the twin (SF2 retail 0x8001413C, 3,332 B, credited in
 * SF2 claude-match-main as sf2_egs_display_sort.c; REMAINING-US twin SF2 proto 0x80013F5C, probable 0.70); the existing SF3 name map in
 * config/shared_functions.json already gives "EGSDisplaySort": "0x800142F4". Same call sequence as SF2 (interrupt queue, work base,
 * flashlight list, texture animations, per-camera monitor lists / OT clear / projection / view / fog / ambient / iEGSDisplaySort /
 * wash-out / IR light, fog scrim with the random fog flashlight, scratchpad-stack EGSDisplaySubdividePolys call, packet count, buffer swap,
 * IR image re-link, movie path, frame-rate VSync wait). SF3 differences: no gSysInfo test, two extra frame resets.
 * Written from the SF2 logic for SF3; the SF2 empty asm barrier is not used.
 * ORIGINAL INLINE ASM: the scratchpad stack switch around the EGSDisplaySubdividePolys call (ENTER/LEAVE asm strings from sf3/scratchpad.h; the call
 * itself is C), words 0x80014CB4-0x80014CC4 and 0x80014CCC-0x80014CD4.
 * FORCED: 4 constructs (row forced_match; 3 added by the publisher in round 8 after removal tests, marked FORCED (publisher r8)): duplicate-alias local 'lv' for the IR image record (retail keeps a second copy of the
 * record pointer in s7 for the in-loop mark reload; without it 'movie' is not spilled and the routine is 3,264 B (local/r20/esn0.c); re-reading the record through
 * gImages[j] instead gives 3,324 B). */
typedef struct EsMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } EsMat;
typedef struct EsVec { int32_t x, y, z, pad; } EsVec;
typedef struct EsNode { void *data; void *prev; struct EsNode *next; } EsNode;
typedef struct EsFrame { EsMat matrix; } EsFrame;
typedef struct EsFl { uint8_t pad00[4]; uint32_t headFlag; EsFrame *frame; uint8_t pad0c[16]; int32_t color; EsMat ws; } EsFl;
typedef struct EsFLEntry { int32_t x, y, z; uint32_t angle; } EsFLEntry;
typedef struct EsCoord { int32_t flg; EsMat coord; } EsCoord;
typedef struct EsView { EsMat view; EsCoord *super; } EsView;
typedef struct EsMon { uint8_t pad00[6]; uint16_t projection; } EsMon;
typedef struct EsCam {
    EsFrame *frame;
    uint16_t projection;
    uint16_t flags;
    uint8_t pad08;
    uint8_t index;
    uint8_t pad0a[10];
    int32_t id;
    EsCoord coord;
    uint8_t pad3c[44];
    uint8_t view[36];
    void *anims;
    uint8_t pad90[12];
    uint8_t *refAnim;
    EsMon *monitor;
    uint8_t pada4[60];
    uint8_t ambient[3];
    uint8_t pade3[245];
    uint8_t *packetStart;
    uint8_t *packetEnd;
} EsCam;
typedef struct EsOT { int32_t length; uint32_t *org; uint8_t pad08[12]; } EsOT;
typedef struct EsImage { uint8_t pad00[4]; uint8_t *start; uint8_t *end; uint8_t pad0c[4]; uint8_t *mark; uint8_t pad14[44]; int32_t enabled; } EsImage;
typedef struct EsScrim { uint8_t pad00[20]; int32_t w14; uint8_t pad18[4]; int32_t w1c, w20, w24, w28, w2c, w30, w34, w38; } EsScrim;

extern EsCam gCameraArray[];
extern EsOT gOtbl[];
extern EsImage gImages[];
extern int32_t gImagePtr;
extern uint32_t *D_8010F0AC[];
extern uint8_t *gOutPacket[];
extern int16_t screenIndex, bufferIndex, tableIndex;
extern int32_t gDisplayFrameCounter;
extern int32_t D_801219C4;
extern int32_t D_80122224;
extern uint8_t lastMessage;
extern int32_t packetOverflow;
extern uint8_t D_801221FC;
extern int32_t D_80121ADC, D_80121AE0;
extern int32_t gSystemState;
extern EsNode *gFlashlightList;
extern int32_t D_80122230;
extern int16_t D_80122238;
extern EsFLEntry D_80124050[];
extern void *gTextureAnimationList;
extern int32_t D_80121A00;
extern EsMat cameraDefaultParameters, GsWSMATRIX;
extern EsView sf_view_801228E4;
extern EsCoord sf_view_flag_801235B0;
extern EsMat D_80123620;
extern uint16_t gCameraID;
extern int16_t gCurrentCamera;
extern void *contactList;
extern int32_t gFlashEffect, gTerrainFog, gTerrainFogEnable;
extern uint8_t D_80123744[];
extern uint8_t *GsOUT_PACKET_P;
extern int32_t gPacketAreaSize;
extern uint8_t reserveMore;
extern EsScrim *sf_fog_scrim_info_word;
extern uint8_t D_8012195C;
extern uint32_t gFogFlashlight[];
extern int16_t D_80121998;
extern int16_t gMaxPackets;
extern int16_t D_80121984;
extern int32_t D_80121A04;
extern int32_t dTicks;

extern void EGSDisplayCheckInterruptQueue(uint8_t run);
extern void GsSetWorkBase(uint8_t *p);
extern int32_t ratan2(int32_t, int32_t);
extern void EGSDisplayRunTextureAnimations(void);
extern void GsInitCoordinate2(void *parent, EsCoord *coord);
extern void EGSListFlush(void **list);
extern void *CreateMonitorAnimList(EsMon *monitor);
extern void GsSetView2(void *view);
extern void GsClearOt(int32_t, int32_t, EsOT *ot);
extern void GsSetProjection(int32_t h);
extern void GsSetLightMode(int32_t mode);
extern void GsSetFogParam(void *fog);
extern void EGSDisplaySetGTEAmbient(int32_t r, int32_t g, int32_t b);
extern void iEGSDisplaySort(EsCam *camera, uint8_t run, int32_t tick);
extern void iEGSDisplaySortScreenWashOut(EsCam *camera, EsOT *ot);
extern void iEGSDisplaySortScreenIRLight(EsCam *camera, EsOT *ot);
extern void EGSDisplaySortFogScrim(int32_t a, int32_t b, int32_t c, int32_t d, EsOT *ot, int32_t flag);
extern void EGSDisplayFlashlightInit(uint32_t *light);
extern void EGSDisplayFlashlightFrame(uint32_t *light, EsFrame *frame, int32_t z);
extern void EGSDisplayFlashlightParams(uint32_t *light, int32_t a, int32_t b, int32_t c);
extern void EGSDisplayFlashlightOn(uint32_t *light);
extern void FogFlashlightOff(void);
extern void EGSDisplayQueueInterrupt(void (*fn)(void), int32_t a, int32_t b);
extern void EGSDisplaySubdividePolys(void);
extern void palWaitForScanlines(uint8_t run);
extern int32_t VSync(int32_t mode);
extern int32_t DrawSync(int32_t mode);
extern int32_t rand(void);
extern void EGSDeviceRender(void);
extern void AddPrim(uint32_t *ot, uint8_t *p);
static inline int32_t EsPos(int32_t v)
{
    int32_t r;

    if (v > 0)
        r = v;
    else
        r = 0;
    return r;
}

int32_t EGSDisplaySort(uint8_t run, int32_t tick)
{
    EsVec fd;
    EsMat m;
    EsVec f1, c1, c2;
    uint8_t movie;
    EsNode *node;
    EsFl *fl;
    EsCam *camera;
    EsImage *img;
    int32_t i, j, n, angle, left;
    uint8_t *p;
    uint8_t *mark;
    uint32_t depth;
    int16_t t;

    gDisplayFrameCounter = tick;
    D_801219C4 = 0;
    D_80122224 = 0;
    lastMessage = 0;
    packetOverflow = 0;
    D_801221FC = run;
    movie = gCameraArray[0].flags & 2;
    D_80121ADC = D_80121AE0;
    if (!movie) {
        EGSDisplayCheckInterruptQueue(run);
        movie = gCameraArray[0].flags & 2;
    }
    GsSetWorkBase(gOutPacket[bufferIndex]);
    if (!movie) {
        node = gFlashlightList;
        D_80122230 = 0;
        D_80122238 = -1;
        for (; node != 0; node = node->next) {
            EsFLEntry *e;
            EsMat *mt;

            fl = node->data;
            {
                EsMat *mt = &fl->frame->matrix; /* FORCED (publisher r8): duplicate-alias local - shadows the outer mt with the same value; using the outer mt does not match */

                fd.x = mt->m[0][2];
                fd.y = mt->m[1][2];
                fd.z = mt->m[2][2];
            }
            fd.y = -fd.y;
            if (fl->headFlag & 1) {
                fd.x = -fd.x;
                fd.y = -fd.y;
                fd.z = -fd.z;
                D_80122238 = D_80122230;
            }
            angle = ratan2(fd.z, fd.x);
            e = D_80124050;
            n = D_80122230;
            e += n;
            mt = &fl->frame->matrix;
            e->x = mt->t[0];
            e->y = mt->t[1];
            D_80122230 = n + 1;
            e->z = mt->t[2];
            e->y = -e->y;
            {
                int32_t a = angle & 0xFFFF; /* FORCED (publisher r8): temporary + recomputed 'angle & 0xFFFF' in the else arm; using a there changes the size */

                /* FORCED (publisher r8): duplicate access form - stores through D_80124050[n] although e points at the same entry; e->angle changes the size */
                D_80124050[n].angle = (fl->color == 0xFF) ? a | 0x80000000 : angle & 0xFFFF;
            }
        }
        if (gTextureAnimationList != 0 && run)
            EGSDisplayRunTextureAnimations();
        if (D_80121A00) {
            sf_view_801228E4.view = cameraDefaultParameters;
            D_80121A00 = 0;
            GsInitCoordinate2(0, &sf_view_flag_801235B0);
            sf_view_801228E4.super = &sf_view_flag_801235B0;
        }
    }
    for (i = gCameraID - 1; i >= 0; i--) {
        camera = &gCameraArray[i];
        if (camera->id > 0) {
            if (camera->monitor && (camera->flags & 1)) {
                EGSListFlush(&camera->anims);
                if (gSystemState == 0 || gSystemState == 9)
                    camera->anims = CreateMonitorAnimList(camera->monitor);
            } else if (camera->flags & 0x200) {
                camera->anims = contactList;
            }
        }
        camera->packetStart = 0;
        tableIndex = bufferIndex + camera->index * 2;
        if (gOtbl[tableIndex].length == 0)
            continue;
        gCurrentCamera = i;
        if (!movie && gFlashlightList != 0) {
            for (node = gFlashlightList; node != 0; node = node->next) {
                EsFl *fl = node->data;

                m = fl->frame->matrix;
                if (fl->headFlag & 1) {
                    f1.x = m.m[0][0];
                    f1.y = m.m[1][0];
                    f1.z = m.m[2][0];
                    c1.x = m.m[0][1];
                    c1.y = m.m[1][1];
                    c1.z = m.m[2][1];
                    c2.x = m.m[0][2];
                    c2.y = m.m[1][2];
                    c2.z = m.m[2][2];
                    f1.x = -f1.x;
                    f1.y = -f1.y;
                    f1.z = -f1.z;
                    c2.x = -c2.x;
                    c2.y = -c2.y;
                    c2.z = -c2.z;
                    m.m[0][0] = f1.x;
                    m.m[1][0] = f1.y;
                    m.m[2][0] = f1.z;
                    m.m[0][1] = c1.x;
                    m.m[1][1] = c1.y;
                    m.m[2][1] = c1.z;
                    m.m[0][2] = c2.x;
                    m.m[1][2] = c2.y;
                    m.m[2][2] = c2.z;
                }
                sf_view_flag_801235B0.flg = 0;
                sf_view_flag_801235B0.coord = m;
                GsSetView2(&sf_view_801228E4);
                fl->ws = GsWSMATRIX;
            }
        }        if (!movie || (camera->flags & 4)) {
            if (camera->flags & 1)
                GsClearOt(0, 0, &gOtbl[tableIndex]);
            if (camera->id >= 0) {
                GsSetProjection(camera->monitor ? camera->monitor->projection : camera->projection);
                camera->coord.flg = 0;
                camera->coord.coord = camera->frame->matrix;
                GsSetView2(camera->view);
                if (gFlashlightList != 0 || gFlashEffect > 0 || (camera->flags & 0x10))
                    D_80123620 = GsWSMATRIX;
                gTerrainFogEnable = gTerrainFog;
                GsSetLightMode(1);
                GsSetFogParam(D_80123744);
            }
            EGSDisplaySetGTEAmbient(camera->ambient[0] * 16, camera->ambient[1] * 16, camera->ambient[2] * 16);
            if (camera->flags & 1) {
                camera->packetStart = GsOUT_PACKET_P;
                iEGSDisplaySort(camera, run, tick);
                iEGSDisplaySortScreenWashOut(camera, &gOtbl[tableIndex]);
                if (camera->flags & 0x10)
                    iEGSDisplaySortScreenIRLight(camera, &gOtbl[tableIndex]);
                camera->packetEnd = GsOUT_PACKET_P - 4;
            }
        }
    }
    left = gOutPacket[bufferIndex] + gPacketAreaSize - GsOUT_PACKET_P;
    if (!movie && gSystemState == 0 && left > 5200 && reserveMore) {
        uint8_t ir = gCameraArray[0].flags & 0x10;
        int32_t a;

        if (!ir || (a = sf_fog_scrim_info_word->w28) == 0)
            a = sf_fog_scrim_info_word->w24;
        EGSDisplaySortFogScrim(sf_fog_scrim_info_word->w1c, a, sf_fog_scrim_info_word->w14,
                               EsPos(sf_fog_scrim_info_word->w34), &gOtbl[tableIndex], 0);
        if (sf_fog_scrim_info_word->w2c && D_8012195C) {
            D_8012195C = 0;
            a = (ir && sf_fog_scrim_info_word->w30) ? sf_fog_scrim_info_word->w30 : sf_fog_scrim_info_word->w2c;
            EGSDisplaySortFogScrim(sf_fog_scrim_info_word->w20, a, 4,
                                   EsPos(sf_fog_scrim_info_word->w38), &gOtbl[tableIndex], 1);
            EGSDisplayFlashlightInit(gFogFlashlight);
            EGSDisplayFlashlightFrame(gFogFlashlight, gCameraArray[0].frame, 0);
            EGSDisplayFlashlightParams(gFogFlashlight, rand() % 30 + 60, 31, 31);
            EGSDisplayFlashlightOn(gFogFlashlight);
            EGSDisplayQueueInterrupt(FogFlashlightOff, rand() % 2 + 2, 0);
        }
    }
    if (gDisplayFrameCounter != 0x7FFFFFFF) {
#ifdef SF_PS1_MATCHING
        __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM); /* original inline asm: scratchpad stack switch */
#endif
        EGSDisplaySubdividePolys();
#ifdef SF_PS1_MATCHING
        __asm__ volatile (SF_SCRATCHPAD_STACK_LEAVE_ASM); /* original inline asm: restore the saved SP */
#endif
    }
    D_80121998 = (GsOUT_PACKET_P - gOutPacket[bufferIndex]) / 40;
    t = screenIndex;
    screenIndex = bufferIndex;
    bufferIndex = t;
    if (!movie) {
        if (gOtbl[0].length != 0) {
            VSync(1);
            DrawSync(0);
            if (gCameraArray[0].flags & 0x10) {
                for (i = 1; i < 4; i++) {
                    j = (gImagePtr + i) % 5;
                    img = &gImages[j];
                    p = img->start;
                    if (img->enabled && p != 0 && p != img->end) {
                        EsImage *lv; /* FORCED: duplicate-alias local - second name for img (retail s7 copy used by the in-loop mark reload) */

                        mark = img->mark;
                        if ((int32_t)p < (int32_t)img->end) {
                            lv = img;
                            do {
                                int32_t d;

                                if (p == mark)
                                    mark = lv->mark;
                                d = ((int32_t *)p)[5] - i * 8;
                                depth = 4;
                                if ((int32_t)depth < d)
                                    depth = d;
                                ((uint32_t **)p)[1] = D_8010F0AC[i - 1];
                                if (depth < 0x1FFD)
                                    AddPrim(gOtbl[screenIndex].org + (depth >> 2), p);
                                p += 24;
                            } while ((int32_t)p < (int32_t)img->end);
                        }
                    }
                }
            }
        }
    }
    if (movie) {
        if (gCameraArray[0].refAnim) {
            *(int32_t *)(gCameraArray[0].refAnim + 40) = 0;
            gCameraArray[0].refAnim[10] &= ~2;
        }
        DrawSync(0);
        VSync(0);
        EGSDeviceRender();
        return 1;
    }
    if (!D_801221FC || (uint32_t)(gDisplayFrameCounter - 1) < 11) {
        VSync(0);
    } else if (gDisplayFrameCounter == 0x7fffffff) {
        while (VSync(-1) < D_80121A04 + (run ? D_80121984 : 2)) {
        }
    } else {
        palWaitForScanlines(run);
    }
    D_80121A04 = VSync(-1);
    if (D_80121998 <= gMaxPackets)
        EGSDeviceRender();
    else
        DrawSync(0);
    dTicks++;
    return 0;
}

/* SF3 unit: sf_func_800150a0 | sf_func_800150A0 */
#include "sf3/main_names.h"
/* PAL adaptation of src/recovered/sf_func_800150a0.c. Address notes below refer to US. */
/* sf_func_800150A0 (SF3 US 0x800150A0, 524 bytes; no SF1/SF2 name found - address name).
 * Flash-box helper: takes the current display area D_80121A14, clamps the two signed sizes at D_80121E68[1]/[2]
 * to >= 0 and to at most 80 x 40, centres a (2*w) x (2*h) rectangle on the 384 x 255 screen (moved to the other
 * buffer half when D_80121A10 == 0), clears it, installs it as the draw area on both display buffers' OTs
 * (DrawOTag + DrawSync each), and on frames 8..15 of every 16 draws a small 4x4 red TILE (code 0x60) at (-2,-2).
 * Fresh SF3 C (claude match-main round 24). Names of locals and structs are guesses.
 * FORCED MATCH (5 constructs, marked FORCED below and listed in the manifest row's forced_match):
 * empty asm barrier on x after 'x = w' (cse must not treat x as w, or w * 2 is reused from x << 1),
 * empty asm barrier on h after 'y = h' (same for h * 2; it also moves global-alloc priority so h gets a1),
 * x reused as the copy for the y minimum ('x = y', retail 'move v1,a2'), x copied from w only to be overwritten
 * by x << 1, and a register hint on x ($3). Natural best: 508 bytes (r22 ea1), not matching. */
#include "sf3/recovered.h"

typedef struct { uint32_t tag; uint32_t code[2]; } SfDrArea;
typedef struct { uint32_t tag; uint8_t r0, g0, b0, code; int16_t x0, y0, w, h; } SfTile;
typedef struct { uint32_t pad0; uint32_t *ot; } SfDispBuf;

void DisplayDrawFlashBox(void)
{
    extern SfDispBuf *D_80121A08, *D_80121A0C;
    extern int32_t D_80121A10;
    extern SfRectangleView D_80121A14;
    extern int16_t D_80121E68[];
    extern int32_t gDisplayFrameCounter;
    extern void EGSDisplayPatchOTPrimitives(uint32_t *ot);
    extern void SetDrawArea(SfDrArea *p, SfRectangleView *r);
    extern void DrawOTag(void *ot);
    extern void DrawPrim(void *p);
    SfDrArea area0;
    SfDrArea area1;
    SfRectangleView rect;
    SfTile tile;
    SfDispBuf *buf;
    uint32_t *ot;
    register int32_t x asm("$3"); /* FORCED: register hint (x keeps v1 against y) */
    int32_t y, w, h;

    rect = D_80121A14;
    buf = D_80121A08;
    ot = buf->ot + 400;
    x = D_80121E68[1];
    if (x < 0)
        x = 0;
    y = D_80121E68[2];
    if (y < 0)
        y = 0;
    *((uint8_t *)&tile.tag + 3) = 3;
    tile.code = 0x60;
    tile.r0 = 100;
    tile.g0 = 0;
    tile.b0 = 0;
    tile.x0 = -2;
    tile.y0 = -2;
    tile.w = 4;
    tile.h = 4;
    w = 80;
    if (x < 80)
        w = x;
    x = y; /* FORCED: x reused as the copy the y minimum is taken on (retail 'move v1,a2') */
    h = 40;
    if (x < 40)
        h = x;
    x = w; /* FORCED: copy made only to be overwritten by x << 1 below */
    __asm__("" : "=r"(x) : "0"(x)); /* FORCED: empty asm barrier - w * 2 is recomputed, not taken from x */
    if (x != 0) {
        y = h;
        __asm__("" : "=r"(h) : "0"(h)); /* FORCED: empty asm barrier - h * 2 recomputed; h outranks y (a1) */
        if (y != 0) {
            x <<= 1;
            rect.x = (384 - x) >> 1;
            rect.y = (255 - y * 2) >> 1;
            rect.width = w * 2;
            rect.height = h * 2;
            EGSDisplayPatchOTPrimitives(ot);
            if (D_80121A10 == 0)
                rect.y += 255;
            ClearImage(&rect, 0, 0, 0);
            SetDrawArea(&area0, &rect);
            SetDrawArea(&area1, &rect);
            DrawSync(0);
            /* FORCED (publisher r10): buf->ot + 400 re-derived while ot holds it; AddPrim(ot, ..) / DrawOTag(ot) is not exact. */
            AddPrim(buf->ot + 400, (uint32_t *)&area0);
            DrawOTag(buf->ot + 400);
            DrawSync(0);
            AddPrim(D_80121A0C->ot + 1, (uint32_t *)&area1);
            DrawOTag(D_80121A0C->ot + 1);
            DrawSync(0);
            if ((gDisplayFrameCounter & 15) >= 8)
                DrawPrim(&tile);
            DrawSync(0);
        }
    }
}

/* SF3 unit: egs_display_draw | EGSDisplayDraw */
#include "sf3/main_names.h"
/* PAL adaptation of src/recovered/egs_display_draw.c. Address notes below refer to US. */
#include <stdint.h>

/* EGSDisplayDraw 0x800152AC (1,488 B; SF2 name of the twin SF2 0x80014EF8, shape 0.945). Per-frame display draw: optional
 * scope-window pass (0x800150A0), ResetGraph/DrawSync, buffer swap (protected call unless direct swap), display mask,
 * movie fast path, then for each of 5 layers and each camera: ordering-table/centre selection, rect re-basing to the
 * display half, draw area/offset packets, first-camera clear (infrared colour when flag 0x10 and mode 2), box fill
 * (flag 8) or rect clear, and GsDrawOt unless flag 0x800 (SF3 addition, as are the D_80121A08/0C/10 stores).
 * Written as fresh C (SF2's source is heavily forced: volatile fields, 77 asm lines; none of that is used here).
 * FORCED: 1 construct (owner rules 2026-12-13, last resort; row "forced_match"): one volatile empty asm memory barrier
 * between the ordering-table length load and the camera rect load (retail loads the rect after the length; gcc's
 * first scheduling pass hoists it to the top of the block and the rect then takes a1 instead of a0, 33 words).
 * Natural attempts: ~25 compiles (declaration/assignment orders, split tests, typing, volatile field, length local).
 * Best natural: 33 words (local/r15/dk1p.c), body otherwise exact. */
typedef struct SfDrawRect { int16_t x, y, w, h; } SfDrawRect;
typedef struct SfDrawPair { int16_t x, y; } SfDrawPair;
typedef struct SfDrawOt { uint32_t length; uint32_t *org; uint32_t offset, point, tag; } SfDrawOt;
typedef struct SfDrawPacket { uint32_t words[3]; } SfDrawPacket;
typedef struct SfDrawFill { uint32_t tag; SfDrawRect rect; uint8_t r, g, b, pad; } SfDrawFill;
typedef struct SfDrawCamera {
    uint8_t pad00[6];
    uint16_t flags;
    uint8_t layer;
    uint8_t buffer;
    uint16_t pad0a;
    SfDrawRect *rect;
    uint8_t color[3];
    uint8_t pad13[141];
    int32_t clear;
    uint8_t pad_a4[316];
} SfDrawCamera;

extern int32_t gDisplayFrameCounter;
extern uint16_t gDrawCameraCount;
extern uint16_t screenIndex;
extern uint8_t gDrawDirectSwap;
extern int32_t gInfraredMode;
extern uint8_t gInfraredColor[3];
extern SfDrawPair POSITION;
extern SfDrawCamera gCameraArray[];
extern SfDrawOt gOtbl[];
extern SfDrawPair gDrawCenters[];
extern SfDrawPacket gDrawAreaPackets[], gDrawOffsetPackets[];
extern SfDrawOt *D_80121A08, *D_80121A0C;
extern int32_t D_80121A10;
extern void DrawSync(int32_t);
extern void DisplayDrawFlashBox(void);
extern void ResetGraph(int32_t);
extern void GsSwapDispBuff(void);
extern void PlayerExitSniperMode(void);
extern void EGSDeviceProtectedCall(void (*)(void), int32_t, void (*)(void), int32_t);
extern void EGSDeviceGraphicsGetResolution(uint16_t *, uint16_t *);
extern void SetDispMask(int32_t);
extern int32_t MoviePlayNextFrame(void);
extern void GsDrawOt(SfDrawOt *);
extern void GetDispEnv(void *);
extern void SetDrawArea(SfDrawPacket *, SfDrawRect *);
extern void SetDrawOffset(SfDrawPacket *, SfDrawPair *);
extern void AddPrim(void *, void *);
extern void ClearImage(SfDrawRect *, int32_t, int32_t, int32_t);
extern void GsSortBoxFill(SfDrawFill *, SfDrawOt *, uint16_t);

int32_t EGSDisplayDraw(void)
{
    struct {
        uint16_t w, h;
        uint32_t pad04;
        SfDrawRect disp;
        uint8_t pad10[16];
        SfDrawRect clearRect;
        SfDrawFill fill;
        uint8_t pad38[16];
    } frame;
    SfDrawRect *clearPtr;
    int32_t i;
    int32_t layer;
    uint8_t cleared;

    if (gDisplayFrameCounter > 0 && gDisplayFrameCounter != 0x7FFFFFFF && (gCameraArray[0].flags & 0x20)) {
        DrawSync(0);
        DisplayDrawFlashBox();
    }
    ResetGraph(1);
    DrawSync(0);
    if (!gDrawDirectSwap)
        EGSDeviceProtectedCall(GsSwapDispBuff, 3, PlayerExitSniperMode, 0);
    else
        GsSwapDispBuff();
    EGSDeviceGraphicsGetResolution(&frame.w, &frame.h);
    SetDispMask(gDisplayFrameCounter >= 8);
    cleared = 0;
    if (gCameraArray[0].flags & 2) {
        int32_t status = MoviePlayNextFrame();
        if (status)
            return status;
        for (i = 0; i < gDrawCameraCount; i++) {
            if (gCameraArray[i].flags & 4)
                GsDrawOt(&gOtbl[(int16_t)(screenIndex + i * 2)]);
        }
        return 0;
    }
    GetDispEnv(&frame.disp);
    layer = 0;
    clearPtr = &frame.clearRect;
    D_80121A08 = &gOtbl[(int16_t)screenIndex];
    D_80121A0C = &gOtbl[(int16_t)screenIndex + 2];
    do {
        for (i = 0; i < gDrawCameraCount; i++) {
            SfDrawCamera *camera = &gCameraArray[i];
            uint16_t buf = screenIndex + camera->buffer * 2;
            SfDrawOt *order = &gOtbl[(int16_t)buf];
            SfDrawPair *center = &gDrawCenters[(int16_t)buf];
            SfDrawRect *rect;
            uint32_t len;
            SfDrawPacket *area;
            SfDrawPacket *offs;
            len = order->length;
            __asm__ volatile("" : : : "memory"); /* FORCED: scheduling barrier (rect load after the length load) */
            rect = camera->rect;
            if (!len || camera->layer != layer || !rect->w || !rect->h)
                continue;
            D_80121A10 = frame.disp.y;
            if (!frame.disp.y) {
                if (rect->y < 255)
                    rect->y += 255;
            } else {
                if (rect->y >= 255)
                    rect->y -= 255;
            }
            if (!(camera->flags & 1))
                continue;
            center->x = rect->x + (rect->w >> 1);
            center->y = rect->y + (rect->h >> 1);
            area = &gDrawAreaPackets[(int16_t)buf];
            SetDrawArea(area, camera->rect);
            AddPrim((uint8_t *)order->org + ((4 << order->length) - 4), area);
            offs = &gDrawOffsetPackets[(int16_t)buf];
            SetDrawOffset(offs, center);
            AddPrim((uint8_t *)order->org + ((4 << order->length) - 4), offs);
            if (!cleared) {
                frame.clearRect = *camera->rect;
                if (frame.clearRect.h != 255) {
                    frame.clearRect.h = 255;
                    frame.clearRect.y = frame.clearRect.y >= 255 ? 255 : 0;
                }
                if (frame.clearRect.w != 384) {
                    frame.clearRect.w = 384;
                    frame.clearRect.x = 0;
                }
                if ((camera->flags & 0x10) && gInfraredMode == 2)
                    ClearImage(clearPtr, gInfraredColor[0], gInfraredColor[1], gInfraredColor[2]);
                else
                    ClearImage(&frame.clearRect, camera->color[0], camera->color[1], camera->color[2]);
                cleared = 1;
            } else if (camera->flags & 8) {
                frame.fill.tag = 0;
                frame.fill.rect.x = camera->rect->x - POSITION.x;
                rect = camera->rect;
                if (rect->y >= 255)
                    rect->y -= 255;
                frame.fill.rect.y = camera->rect->y - POSITION.y;
                frame.fill.rect.w = camera->rect->w;
                frame.fill.rect.h = camera->rect->h;
                frame.fill.r = camera->color[0];
                frame.fill.g = camera->color[1];
                frame.fill.b = camera->color[2];
                GsSortBoxFill(&frame.fill, order, (1 << order->length) - 2);
            } else if (camera->clear) {
                ClearImage(camera->rect, 0, 0, 0);
            }
            if (!(camera->flags & 0x800))
                GsDrawOt(order);
        }
    } while (++layer < 5);
    return 0;
}

