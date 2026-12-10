#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xF108 (808 bytes): InitFunction_0F108. Placeholder offset name; no SF1/SF2
 * name is attested. Full camera setup: validates the camera and view, initialises the camera through
 * CameraInit, resets its frame info and data buffers (defaulting to the shared camera buffers), sets the mode
 * and parameters, then activates and shows it as requested. Fresh C from the SF3 disassembly. */
typedef struct { int32_t v[4]; } SfCamQuad;
typedef struct { int32_t vx, vy, vz, pad; } SfCamVec;
typedef struct { SfCamVec value; SfCamVec vel; SfCamVec accel; } SfCamMotion;
typedef struct { int32_t mode; int32_t pad; } SfCamParams;
typedef struct { uint8_t data[140]; } SfCamFrameInfo;
typedef struct { uint8_t data[324]; } SfCamFrameData;
typedef struct {
    void **display;
    uint8_t pad04[8];
    void *frame;
    SfCamMotion pos;
    SfCamMotion angle;
    uint8_t pad70[0x28];
    int32_t infoCount;
    SfCamFrameInfo *info;
    int32_t dataCount;
    SfCamFrameData *data;
    uint8_t padA8[0x34];
} SfCamFull;

uint8_t InitFunction_0F108(SfCamFull *cam, void **display, SfCamVec *pos, SfCamVec *angle, int32_t fov, uint8_t *view, uint8_t priority, uint32_t seventh, int32_t infoCount, int32_t dataCount, uint8_t *mode, SfCamParams *params, uint8_t activate, uint8_t show)
{
    extern SfCamVec D_8015EC60;
    extern SfCamFrameInfo Sf3CameraBuffer0[];
    extern SfCamFrameData Sf3CameraBuffer1[];
    extern int32_t Sf3CameraGlobal1;
    extern int32_t Sf3CameraGlobal2;
    extern void *memset();
    extern void **CameraInit(SfCamVec *pos, SfCamVec *angle, int32_t fov, uint8_t *view, uint8_t priority, uint32_t seventh);
    extern void CameraResetFrameInfo(SfCamFull *camera, int32_t index, int32_t value, SfCamVec *pos);
    extern void CameraSetMode(SfCamFull *camera, uint8_t *mode, SfCamParams *params);
    extern int CameraActivate(SfCamFull *camera, uint8_t enabled);
    extern int32_t CameraDisplay(SfCamFull *camera, uint32_t enabled);
    SfCamVec defPos = D_8015EC60;
    SfCamVec defAngle = D_8015EC60;
    SfCamParams defParams;
    uint8_t ret;
    int32_t i;

    memset(&defParams, 0, sizeof(defParams));
    ret = 1;
    defParams.mode = -1;
    if (cam == 0 || view == 0) {
        ret = 0;
    } else {
        memset(cam, 0, sizeof(*cam));
        cam->infoCount = infoCount;
        cam->info = &Sf3CameraBuffer0[Sf3CameraGlobal1];
        Sf3CameraGlobal1 += infoCount;
        cam->dataCount = dataCount;
        cam->data = &Sf3CameraBuffer1[Sf3CameraGlobal2];
        Sf3CameraGlobal2 += dataCount;
        if (pos == 0)
            pos = &defPos;
        if (fov < 0)
            fov = 0x2AA;
        if (priority >= 5)
            priority = 2;
        if (angle == 0)
            angle = &defAngle;
        if (params == 0)
            params = &defParams;
        if (display == 0)
            cam->display = CameraInit(pos, angle, fov, view, priority, seventh);
        else
            cam->display = display;
        cam->frame = *cam->display;
        cam->pos.value = *pos;
        cam->pos.vel.vx = 0;
        cam->pos.vel.vy = 0;
        cam->pos.vel.vz = 0;
        cam->pos.accel.vx = 0;
        cam->pos.accel.vy = 0;
        cam->pos.accel.vz = 0;
        cam->angle.value = *angle;
        cam->angle.vel.vx = 0;
        cam->angle.vel.vy = 0;
        cam->angle.vel.vz = 0;
        cam->angle.accel.vx = 0;
        cam->angle.accel.vy = 0;
        cam->angle.accel.vz = 0;
        for (i = 0; i < cam->infoCount; i++)
            CameraResetFrameInfo(cam, i, 0, 0);
        CameraSetMode(cam, mode, params);
        if (activate == 1)
            CameraActivate(cam, 1);
        CameraDisplay(cam, show);
    }
    return ret;
}

