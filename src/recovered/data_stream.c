#include "sf3/recovered.h"

SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion)
{
    SfStreamRequestView *request;
    request = StreamRequest(destination, sector, sectors, 0,
                            DataStreamCallback, context);
    request->completion = completion;
    return request;
}
