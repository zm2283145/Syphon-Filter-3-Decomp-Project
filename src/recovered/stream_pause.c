#include "sf3/recovered.h"

void PauseTerrainStream(void)
{
    SfAddress current = sf3_current_stream_request;
    if (!sf3_terrain_stream_pause && current != 0xcacacacau) {
        if (current) {
            do {
                CheckStreamRequests(1);
            } while (sf3_current_stream_request == current);
        }
        sf3_terrain_stream_pause = 1;
    }
}
