#include "sf3/recovered.h"

void DataStreamCallback(SfStreamRequestView *request)
{
    uint32_t context;
    if (request->completion != 0)
        ((void (*)(uint32_t))(uintptr_t)request->completion)(request->context);
    context = request->context;
    if ((context >> 24) == 255)
        sf3_stream_overlay = (uint8_t)context;
}
