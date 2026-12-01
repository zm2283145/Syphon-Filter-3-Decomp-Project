#include "sf3/recovered.h"

SfStreamRequestView *StreamRequest(SfAddress destination, uint32_t sector,
                                   uint32_t sectors, uint32_t kind,
                                   void (*done)(SfStreamRequestView *),
                                   uint32_t context)
{
    SfListNode *node =
        (SfListNode *)(uintptr_t)(sf3_stream_state[0] == 0 ?
            sf3_stream_run_head : sf3_stream_pause_head);
    SfListNode *last = 0;
    SfStreamRequestView *request;
    int32_t index;
    while (node) {
        SfStreamRequestView *existing =
            (SfStreamRequestView *)(uintptr_t)node->value;
        last = node;
        if (existing->destination == destination && existing->context == context)
            return 0;
        node = (SfListNode *)(uintptr_t)last->next;
    }
    request = 0;
    for (index = 0; index < 30; ++index) {
        if (sf3_stream_requests[index].request.marker_1c != 0) {
            request = &sf3_stream_requests[index].request;
            request->destination = destination;
            request->sector = sector;
            request->sectors = sectors;
            request->context = context;
            request->dispatch = (SfAddress)(uintptr_t)done;
            request->completion = 0;
            request->marker_1c = 0;
            request->kind = kind;
            break;
        }
    }
    if (sf3_stream_state[0] == 0)
        EGSListAddToEnd(&sf3_stream_run_head, last, (SfAddress)(uintptr_t)request);
    else
        EGSListAddToEnd(&sf3_stream_pause_head, last, (SfAddress)(uintptr_t)request);
    if (request->kind != 0)
        CheckStreamRequests(0);
    return request;
}
