/* SF3 retail BIN/INIT.OVL +0x1CA4..+0x1E74: iLevFileFootSounds (204 bytes) and iLevFileInitSounds (260), linked as one 464-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevFileFootSounds (SF2 SYPHON.MAP order name; formerly InitFunction_01CA4): Reads a count of level-data entries, skipping 254 padding bytes, and stores each short value into a byte-indexed table. */
void iLevFileFootSounds(uint8_t *s)
{
    typedef struct { uint16_t a; uint8_t b; } Ent;
    extern void iLevelDatGetShortEnt(uint8_t *, Ent *) __asm__("iLevelDatGetShort");
    extern uint8_t D_8012E32C[];
    int32_t i;
    int32_t n = *(int16_t *)s;
    Ent e;

    for (i = 0; i < n; i++) {
        while (**(uint8_t **)(s + 4) == 254)
            (*(uint8_t **)(s + 4))++;
        iLevelDatGetShortEnt(s, &e);
        { uint8_t c = **(uint8_t * volatile *)(s + 4); (*(uint8_t **)(s + 4))++; e.b = c; }
        D_8012E32C[e.b] = e.a;
    }
}

/* iLevFileInitSounds: January SYPHON.MAP name. Reads the level file initial-sound list (count, ids and two byte fields per entry), skipping 0xFE padding. */
void iLevFileInitSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet mLevelInitSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &mLevelInitSounds;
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
