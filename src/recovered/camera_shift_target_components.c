#include "sf3/camera_move.h"

int abs(int value);

int32_t iCameraShiftTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    return (uint8_t)iCameraSetTargetScalar(channel, scratch);
}

int32_t iCameraShiftTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
    return (uint8_t)iCameraSetTargetVector(channel, scratch);
}

int32_t iCameraShiftTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
    return (uint8_t)iCameraSetTargetAngle(channel, scratch);
}

void limitAngleToPlusOrMinus180(int32_t value, uint32_t *output)
{
    if (abs(value) > 4096)
        EGSMath_ValueModulus(value, 4096, &value);
    if (value > 2048)
        value = (int32_t)((uint32_t)value - 4096u);
    else if (value < -2048)
        value = (int32_t)((uint32_t)value + 4096u);
    *output = (uint32_t)value;
}
