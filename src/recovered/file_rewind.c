#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;

int32_t EGSFileRewind(SfFileSlot *file)
{
    if (!file)
        return 1;
    if ((int32_t)file->word[2] < 0)
        return 4;
    if (sf3_is_streaming == 1)
        EGSFileStreamPause(0);
    *(SfCdLocation *)((uint8_t *)file + 12) = *(const SfCdLocation *)file;
    file->word[4] = file->word[1];
    return fileSetCdLocation(file);
}
