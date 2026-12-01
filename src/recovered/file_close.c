#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;
extern SfAddress sf3_stream_file_pointer;

int32_t EGSFileClose(SfAddress *file)
{
    if (!file || !*file)
        return 1;
    if (sf3_is_streaming == 1 && *file == sf3_stream_file_pointer)
        EGSFileStreamPause(1);
    ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
    *file = 0;
    return 0;
}
