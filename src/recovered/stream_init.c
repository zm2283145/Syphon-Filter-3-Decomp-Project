#include "sf3/recovered.h"

void InitStreamRequests(void)
{
    int32_t index;
    sf3_stream_texture_cache[0] =
        (SfAddress)(uintptr_t)sf3_stream_texture_cache_base;
    sf3_current_stream_request = 0;
    sf3_stream_run_head = 0;
    sf3_stream_pause_head = 0;
    for (index = 0; index < 30; ++index) {
        sf3_stream_requests[index].request.marker_1c = -1;
        sf3_stream_requests[index].index_20 = index;
    }
}
