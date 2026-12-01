#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);

void SysLoadTextureCacheOverlay(char *name, uint32_t flags)
{
    if (!name) {
        sf3_texture_overlay_name[0] = 0;
    } else if (strcmp(name, sf3_texture_overlay_name)) {
        SysLoadOverlay(name,
                       sf3_hog_store_cd_footer ? sf3_stall_selected_texture_cache
                                               : sf3_stream_texture_cache_base,
                       (uint8_t)flags);
        strcpy(sf3_texture_overlay_name, name);
    }
}
