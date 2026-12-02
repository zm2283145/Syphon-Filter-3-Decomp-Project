#include "sf3/recovered.h"

extern int32_t gNumDecodingBuffers;

int32_t MovieSetDoubleDecodeBuffers(uint8_t requested)
{
    if (requested == 1)
        gNumDecodingBuffers = 2;
    else
        gNumDecodingBuffers = 1;
    return 1;
}
