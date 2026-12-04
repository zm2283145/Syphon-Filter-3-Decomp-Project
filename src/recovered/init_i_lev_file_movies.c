/* SF3 retail BIN/INIT.OVL +0x20E4. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_d.c (MIT). */
#include "sf2/recovered.h"

void iLevFileMovies(uint8_t *file)
{
    typedef struct { char buffer[120]; int16_t id; char *name; } SfLevelMovie;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *text);
    SfLevelMovie movie;
    int32_t count = *(int16_t *)file;
    int32_t i = 0;
    uint8_t *cursor;

    movie.name = movie.buffer;
    if (i < count) {
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, &movie.id);
        {
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            movie.name = *(char * volatile *)(file + 4);
            i++;
            length = strlen(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
        if (i < count)
            goto next;
    }
}
