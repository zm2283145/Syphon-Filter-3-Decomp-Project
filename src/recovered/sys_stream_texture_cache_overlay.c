#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);
extern char sf3_bin_overlay_path_format[]; /* "\\BIN\\%s;1" in retail .rdata (guessed name) */
extern uint8_t sf3_texture_cache_stream_size[]; /* absolute 0xA000, reached with lui/addiu like a linker symbol (guessed name) */

/* SysStreamTextureCacheOverlay: SF2 prototype SYPHON.MAP name (prototype prototype in recovered.h).
 * Streams \BIN\<name>;1 into the texture cache; the cached name is cleared until the stream's
 * completion callback runs (first character zeroed, the rest copied). */
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback)
{
    char path[56];

    DrawSync(0);
    sprintf(path, sf3_bin_overlay_path_format, name);
    if (!strcmp(name, sf3_texture_overlay_name)) {
        ((void (*)(int))callback)(0);
        return;
    }
    StreamOverlay(path,
                  sf3_hog_store_cd_footer ? sf3_stall_selected_texture_cache
                                          : sf3_stream_texture_cache_base,
                  (uint32_t)sf3_texture_cache_stream_size, (uint8_t)name[0] | 0xFF000000, callback);
    strcpy(sf3_texture_overlay_name + 1, name + 1);
    sf3_texture_overlay_name[0] = 0;
}
