#include "sf3/camera_move.h"

int32_t cameraCopyTargetToDefaultValue(SfCameraMoveChannel *channel, SfOffset4 *components)
{
    uint8_t result = 1;
    SfOffset4 *orientation = (SfOffset4 *)channel->unknown_3c;
    SfOffset4 *state = (SfOffset4 *)(channel->unknown_3c + 0x10);
    if (channel->word_04 == 0)
        state->word[0] = orientation->word[0];
    else if (components != NULL) {
        if (components->word[0] == 1)
            state->word[0] = orientation->word[0];
        if (components->word[1] == 1)
            state->word[1] = orientation->word[1];
        if (components->word[2] == 1)
            state->word[2] = orientation->word[2];
    } else
        result = 0;
    return result;
}
