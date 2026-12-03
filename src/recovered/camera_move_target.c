#include "sf3/camera_move.h"

int32_t CameraGetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    (void)auxiliary;
    if (word == 0)
        scratch->packet_08.word[0] = value->word[0];
    else if (word < 3) {
        scratch->packet_08 = *value;
    } else
        result = 0;
    if (result == 1)
        scratch->source_18 = (SfAddress)(uintptr_t)value;
    return result;
}

int32_t CameraSetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (word == 0) {
        value->word[0] = scratch->packet_08.word[0];
        if (scratch->enabled_2c == 1 && auxiliary != NULL)
            auxiliary->word[0] = scratch->packet_08.word[0];
    } else if (word < 3) {
        if (scratch->components_1c.word[0] == 1)
            value->word[0] = scratch->packet_08.word[0];
        if (scratch->components_1c.word[1] == 1)
            value->word[1] = scratch->packet_08.word[1];
        if (scratch->components_1c.word[2] == 1)
            value->word[2] = scratch->packet_08.word[2];
        if (scratch->enabled_2c == 1 && auxiliary != NULL) {
            if (scratch->components_1c.word[0] == 1)
                auxiliary->word[0] = scratch->packet_08.word[0];
            if (scratch->components_1c.word[1] == 1)
                auxiliary->word[1] = scratch->packet_08.word[1];
            if (scratch->components_1c.word[2] == 1)
                auxiliary->word[2] = scratch->packet_08.word[2];
        }
    } else
        result = 0;
    return result;
}

int32_t CameraSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraSetTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraSetTargetVector(channel, scratch);
        break;
    case 2:
        iCameraSetTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t CameraShiftTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraShiftTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraShiftTargetVector(channel, scratch);
        break;
    case 2:
        iCameraShiftTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

