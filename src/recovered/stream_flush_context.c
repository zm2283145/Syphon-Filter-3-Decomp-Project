#include "sf3/recovered.h"

void FlushStreamRequests(uint32_t context)
{
    SfListNode *node =
        (SfListNode *)(uintptr_t)(sf3_stream_state[0] == 0 ?
            sf3_stream_run_head : sf3_stream_pause_head);
    SfListNode *current =
        (SfListNode *)(uintptr_t)sf3_current_stream_request;
    if (current) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)current->value;
        if (request->context == context && request->dispatch !=
            (SfAddress)(uintptr_t)sf3_stream_ack_identity) {
            request->dispatch = (SfAddress)(uintptr_t)FlushedStreamCallback;
            request->marker_1c = -1;
            sf3_current_stream_request = 0;
        }
    }
    while (node) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        if (request->context == context) {
            EGSListRemove(sf3_stream_state[0] == 0 ?
                          &sf3_stream_run_head : &sf3_stream_pause_head, node);
            request->marker_1c = -1;
        }
        node = next;
    }
}
