/* PAL adaptation of src/recovered/egs_display_sort.c. Address notes below refer to US. */
#include <stdint.h>
#include "sf3/scratchpad.h"

/* EGSDisplaySort 0x800142F4 (3,316 B). Name: SF2 prototype SYPHON.MAP name of the twin (SF2 retail 0x8001413C, 3,332 B, credited in
 * SF2 claude-match-main as sf2_egs_display_sort.c; REMAINING-US twin SF2 proto 0x80013F5C, probable 0.70); the existing SF3 name map in
 * config/shared_functions.json already gives "EGSDisplaySort": "0x800142F4". Same call sequence as SF2 (interrupt queue, work base,
 * flashlight list, texture animations, per-camera monitor lists / OT clear / projection / view / fog / ambient / iEGSDisplaySort /
 * wash-out / IR light, fog scrim with the random fog flashlight, scratchpad-stack EGSDisplayFogSort call, packet count, buffer swap,
 * IR image re-link, movie path, frame-rate VSync wait). SF3 differences: no gSysInfo test, two extra frame resets.
 * Written from the SF2 logic for SF3; the SF2 empty asm barrier is not used.
 * ORIGINAL INLINE ASM: the scratchpad stack switch around the EGSDisplayFogSort call (ENTER/LEAVE asm strings from sf3/scratchpad.h; the call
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
extern void EGSDisplayFogSort(void);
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
        EGSDisplayFogSort();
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
