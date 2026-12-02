#include "sf3/recovered.h"

extern void sf3_unprepare_xa_call_view(void);

void SysFlushXA(void)
{
    sf3_unprepare_xa_call_view();
    UnpauseTerrainStream();
}
