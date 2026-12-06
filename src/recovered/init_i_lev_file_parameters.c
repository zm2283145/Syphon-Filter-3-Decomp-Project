/* SF3 retail BIN/INIT.OVL +0x146C..+0x172C: iLevFileParameters (380 bytes) and iLevFileUseStrings (324), linked as one 704-byte .text that is exactly the retail allocation. Level-file section readers named by SF2 SYPHON.MAP order. */
#include "sf2/recovered.h"

/* iLevFileParameters (map-order name): per entry reads an objective index and flag, marks the objective in gObjectives, then reads two shorts, a byte and a string for that index. Register hint on n documented above (retail s4). */
void iLevFileParameters(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[8]; } LevelParamInfo;
    typedef struct { int32_t count; uint8_t pad[180]; LevelParamInfo info; } LevelParamSet;
    typedef struct { uint8_t pad[32]; uint32_t mask; } ObjectiveState;
    extern LevelParamSet gLevelParameters;
    extern ObjectiveState *gObjectives;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelParamSet *set = &gLevelParameters;
    LevelParamInfo *info;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20");
    int32_t idx;
    uint8_t *cursor;
    uint8_t e[2];

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str;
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
        {
            uint8_t c0, c1;
            c0 = **(uint8_t * volatile *)(file + 4);
            cursor = (*(uint8_t * volatile *)(file + 4))++;
            idx = c0;
            e[0] = c0;
            c1 = cursor[1];
            (*(uint8_t **)(file + 4))++;
            e[1] = c1;
            if (c1 != 0 && gObjectives != 0)
                gObjectives->mask |= 1 << idx;
        }
        {
            int32_t off = idx << 1;
            int16_t *p1 = info->ids;
            int16_t *p2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p1));
            p2 = info->ids2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
        }
        { uint8_t *pa = info->a; *(uint8_t *)(idx + (int32_t)pa) = **(uint8_t **)(file + 4); }
        sp[idx] = ++*(char **)(file + 4);
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseStrings (map-order name): per entry three shorts and two strings. */
void iLevFileUseStrings(uint8_t *file) {
    typedef struct { int16_t ids[25]; int16_t ids2[25]; int16_t ids3[25]; char *str1[25]; char *str2[25]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelUseStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelUseStrings;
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
        info = &set->info; sp = info->str2; idp = info->ids;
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
        {
            int32_t off = i << 1;
            int16_t *p2 = info->ids2;
            int16_t *p3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
            p3 = info->ids3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p3));
        }
        idp++;
        { int32_t off4 = i << 2; char **ps = info->str1; *(char **)(off4 + (int32_t)ps) = *(char **)(file + 4); }
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}
