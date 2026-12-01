#include "sf3/recovered.h"

void SysSaveScreen(uint32_t value)
{
    PauseTerrainStream();
    SysStatePush(4);
    /* Screen dispatch shares the existing HOG footer gate byte. */
    if (sf3_hog_store_cd_footer)
        sf3_save_screen_selected(value);
    else
        sf3_save_screen_default(value);
}
