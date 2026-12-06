/* SF3 retail BIN/INIT.OVL +0x1E74..+0x2054: iLevFileSOLMSounds (260 bytes) and iLevFileEOLMSounds (220), linked as one 480-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 INIT +0x1E74: ported from SF2 src/recovered/overlay_sweep_round9.c (iLevFileSOLMSounds) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */

/* iLevFileSOLMSounds: January SYPHON.MAP name. Same reader as iLevFileInitSounds for the start-of-level music sound list. */
void iLevFileSOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelSOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelSOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i, n;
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

/* iLevFileEOLMSounds (SF2 SYPHON.MAP order name): reads the end-of-level music sound list - a count, then per entry (skipping 0xFE padding bytes) a short sound id and one byte. */
void iLevFileEOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelEOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelEOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *ap;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; ap = info->a; idp = info->ids;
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
        idp++;
        i++;
        *ap = **(uint8_t **)(file + 4);
        (*(uint8_t **)(file + 4))++;
        ap++;
    if (i < n) goto next;
    }
}
