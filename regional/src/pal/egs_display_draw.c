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
extern void sf_func_800150A0(void);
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
        sf_func_800150A0();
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
