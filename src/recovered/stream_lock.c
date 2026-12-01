#include "sf3/recovered.h"

int32_t StreamLock(void)
{
    if (!sf3_terrain_stream_pause) {
        if (!(sf3_stream_state[0] == 0 ?
              sf3_stream_run_head : sf3_stream_pause_head)) {
            PauseTerrainStream();
            return 1;
        }
    }
    return 0;
}
