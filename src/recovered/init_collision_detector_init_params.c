#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xAD28: CollisionDetectorInitParams, 416 bytes. Ported from SF2
 * src/recovered/overlay_sweep_round9.c (SF2 INIT +0xAB64) with a local MovementGobjGetPosition prototype. Copies the
 * detector parameters, transforms the offset into the frame, makes it gobj-relative and resets the movement and
 * rotation infos. The 16-byte zero initializer is the retail INIT .rodata at 0x8015EC60 (file +0x2E8). */
int32_t CollisionDetectorInitParams(void *detector_view, const void *params_view, void *gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct { int32_t word[3]; } SfCdiV3;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t pad_16; int16_t h_18[4]; int32_t w_20[4];
        uint8_t move_30[128]; uint8_t rot_b0[128];
        int32_t z_130[3]; int32_t pad_13c; int32_t z_140[3]; int32_t pad_14c; int32_t z_150[3]; int32_t pad_15c;
        int32_t w_160; int32_t w_164; int32_t pad_168; int32_t w_16c;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t h_16[4]; int16_t pad_1e; int32_t w_20[4]; } SfCdiParams;
    extern void MovementGobjGetPosition(void *gobj, int32_t *position);
    SfCdiV3 offset;
    SfCdiQuad position;
    SfCdiQuad zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;

    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->h_14 = params->h_14;
    det->h_18[0] = params->h_16[0];
    det->h_18[1] = params->h_16[1];
    det->h_18[2] = params->h_16[2];
    det->h_18[3] = params->h_16[3];
    det->w_20[0] = params->w_20[0];
    det->w_20[1] = params->w_20[1];
    det->w_20[2] = params->w_20[2];
    det->w_20[3] = params->w_20[3];
    EGSFrameTransformPoint((void *)&det->offset_04, (void *)det->frame_00, 0, (void *)&offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->move_30, (uint32_t)(uintptr_t)&offset);
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->rot_b0, (uint32_t)(uintptr_t)&zero);
    det->z_130[0] = 0; det->z_130[1] = 0; det->z_130[2] = 0;
    det->z_140[0] = 0; det->z_140[1] = 0; det->z_140[2] = 0;
    det->z_150[0] = 0; det->z_150[1] = 0; det->z_150[2] = 0;
    det->w_160 = 0;
    det->w_164 = 0;
    det->w_16c = 0;
    return 1;
}
