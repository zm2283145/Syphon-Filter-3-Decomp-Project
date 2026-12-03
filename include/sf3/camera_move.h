#ifndef SF3_CAMERA_MOVE_H
#define SF3_CAMERA_MOVE_H

#include "sf3/recovered.h"

/* Camera movement-channel views shared with the SF1 reconstruction.
 * Field names describe observed offsets; original declarations are
 * unavailable. Function names come from the SF2 prototype SYPHON.MAP. */
typedef struct SfCameraMoveChannel {
    uint8_t active;
    uint8_t unknown_01[3];
    uint32_t word_04;
    uint8_t unknown_08[4];
    SfOffset4 value_0c;
    SfOffset4 state_1c;
    SfOffset4 state_2c;
    uint8_t unknown_3c[0x50];
    SfOffset4 value_8c, value_9c, value_ac, auxiliary_bc, auxiliary_cc;
    SfOffset4 value_dc, value_ec, value_fc;
    SfOffset4 auxiliary_10c, auxiliary_11c, auxiliary_12c;
    uint8_t unknown_13c[8];
} SfCameraMoveChannel;

typedef struct SfCameraMoveScratch {
    uint32_t unknown_00, unknown_04;
    SfOffset4 packet_08;
    SfAddress source_18;
    SfOffset4 components_1c;
    uint8_t enabled_2c;
    uint8_t unknown_2d[3];
} SfCameraMoveScratch;

typedef struct SfPositionState {
    SfOffset4 value_00;
    SfOffset4 velocity_10;
    SfOffset4 acceleration_20;
} SfPositionState;

int32_t CameraGetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
int32_t CameraSetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch);
int32_t CameraSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t CameraShiftTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraSetTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraSetTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraSetTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraShiftTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraShiftTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
int32_t iCameraShiftTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch);
void limitAngleToPlusOrMinus180(int32_t value, uint32_t *output);
int32_t cameraCopyTargetToDefaultValue(SfCameraMoveChannel *channel, SfOffset4 *components);
void updateBasicMoveInfo(SfPositionState *state, const SfOffset4 *input, uint8_t vector);

#endif