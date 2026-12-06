/* SF3 retail BIN/INIT.OVL +0x1830: iLevFileObjectStrings (260 bytes). Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* iLevFileObjectStrings (map-order name): per entry two shorts and one string. */
void iLevFileObjectStrings(uint8_t *file) {
    typedef struct { int16_t ids[20]; int16_t ids2[20]; char *str[20]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelObjectStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelObjectStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        i++;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}
