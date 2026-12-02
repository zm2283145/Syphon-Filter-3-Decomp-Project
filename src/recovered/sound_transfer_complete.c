#include "sf3/recovered.h"

uint32_t snd_IsCurrentTransferComplete(void)
{
    return sf3_sound_transferring == 0;
}
