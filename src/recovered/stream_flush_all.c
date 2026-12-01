#include "sf3/recovered.h"

void FlushStreamReqList(SfAddress *list)
{
    SfListNode *node = (SfListNode *)(uintptr_t)*list;
    while (node) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        EGSListRemove(list, node);
        request->marker_1c = -1;
        node = next;
    }
}

void FlushAllStreamRequests(void)
{
    CdControlF(9, 0);
    FlushStreamReqList(sf3_stream_state[0] == 0 ?
                      &sf3_stream_run_head : &sf3_stream_pause_head);
    sf3_current_stream_request = 0;
    sf3_terrain_stream_pause = 0;
}

void iStopCD(void)
{
    uint8_t parameter = 0;
    CdControlB(14, &parameter, sf3_stream_cd_result);
    CdControlB(8, &parameter, sf3_stream_cd_result);
    CdSync(0, sf3_stream_cd_result);
}
