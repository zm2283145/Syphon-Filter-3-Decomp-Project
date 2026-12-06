/* SF3 retail BIN/INIT.OVL +0x1934..+0x1CA4: iLevFileNpcStrings (288 bytes), iLevFileUseObjectSounds (308) and iLevFileAmbientObjectSounds (284), linked as one 880-byte .text that is exactly the retail allocation. Level-file section readers named by SF2 SYPHON.MAP order. */
#include "sf2/recovered.h"

/* iLevFileNpcStrings (map-order name): per entry two shorts, a byte and a string. Register hint on n documented above (retail s4). */
void iLevFileNpcStrings(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[6]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelNpcStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelNpcStrings;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20");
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
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        *sp = ++*(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseObjectSounds (map-order name): per entry three shorts (sound ids), a byte and a word-sized byte value. */
void iLevFileUseObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; int16_t ids3[8]; uint8_t a[8]; int32_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelUseObjectSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelUseObjectSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    int32_t *bp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;
    uint8_t keep[2];

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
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
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        { uint8_t c;
        cursor = (*(uint8_t * volatile *)(file + 4))++;
        c = cursor[1];
        (*(uint8_t **)(file + 4))++;
        *bp = c; keep[0] = c; }
        bp++;
    if (i < n) goto next;
    }
}

/* iLevFileAmbientObjectSounds (map-order name): per entry two shorts and two bytes. Register hint on n documented above (retail s4). */
void iLevFileAmbientObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelAmbientObjectSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelAmbientObjectSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i;
    register int32_t n __asm__("$20");
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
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
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}
