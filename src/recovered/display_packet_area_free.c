#include "sf3/recovered.h"

void EGSDisplayPacketAreaFree(void)
{
    uint32_t size = sf3_packet_area_reserved;

    if (size) {
        sf3_packet_area_reserved = 0;
        sf3_packet_area_word0 += size;
        sf3_packet_area_word1 += size;
        sf3_packet_area_current =
            sf3_packet_area_base + sf3_packet_area_word0;
        DrawSync(0);
        if (sf3_stream_state[0] == 4)
            SysStatePush(6);
    }
}
