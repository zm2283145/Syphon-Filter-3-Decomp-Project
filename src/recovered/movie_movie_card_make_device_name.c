/* SF3 retail BIN/MOVIE.OVL +0x2F7C. Authored counterpart name from the SF2 recovered source.
 * Ported from the SF2 reconstruction in src/recovered/movie_overlay_ovlb4.c (MIT). */
#include "sf2/recovered.h"

void movieCardMakeDeviceName(int32_t port, char *name)
{
    extern const struct MovieCardDeviceName {
        char text[6];
    } movieCardDeviceNameTemplate;
    *(struct MovieCardDeviceName *)name = movieCardDeviceNameTemplate;
    name[2] = port / 16 + '0';
    name[3] = port % 16 + '0';
}
