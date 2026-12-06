/* SF3 retail BIN/INIT.OVL +0x1224..+0x1CA4: iLevFileSubobjectives (584 bytes), iLevFileParameters (380), iLevFileUseStrings (324), iLevFileLockStrings (260), iLevFileObjectStrings (260), iLevFileNpcStrings (288), iLevFileUseObjectSounds (308) and iLevFileAmbientObjectSounds (284), linked as one 2,688-byte .text that is exactly the retail allocation. Level-file section readers named by SF2 SYPHON.MAP order. */
#include "sf2/recovered.h"

/* iLevFileSubobjectives (SF2 SYPHON.MAP order name): level-file subobjective section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
typedef struct {
    int32_t count;
    int32_t f04, f08, f0c, f10, f14, f18, f1c, f20;
    int32_t subCount;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    char *str[11];
    int16_t subA[6];
    int16_t subB[6];
    uint8_t subC[6];
    uint8_t pad_ee[26];
    int32_t subObjective[2];
    int32_t h110[2];
    int32_t i118[2];
    int16_t j120[2][11];
    uint8_t k14c[2];
    uint8_t l14e[2];
    char *text0[2];
    char *text1[2];
    char *text2[2];
    char *text3[2];
    char *text4[2];
    char buffer[2][256];
} LevelObjectives;

void iLevFileSubobjectives(LevFile *f)
{
    extern LevelObjectives mLevelObjectives;
    extern char D_8012AFE0[][256];
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, n, idx;
    uint8_t c;

    mLevelObjectives.subCount = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &mLevelObjectives.k14c[i]);
        iLevelDatGetByte(f, &mLevelObjectives.l14e[i]);
        mLevelObjectives.subObjective[i] = idx;
        iLevelDatGetString(f, &mLevelObjectives.text0[i]);
        iLevelDatGetString(f, &mLevelObjectives.text1[i]);
        iLevelDatGetString(f, &mLevelObjectives.text2[i]);
        if (mLevelObjectives.text0[i][0] != '.' || mLevelObjectives.text0[i][1] != 0)
            mLevelObjectives.str[idx] = mLevelObjectives.buffer[i];
        iLevelDatGetString(f, &mLevelObjectives.text3[i]);
        iLevelDatGetString(f, &mLevelObjectives.text4[i]);
    }
}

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

/* iLevFileLockStrings (map-order name): per entry two shorts and one string. */
void iLevFileLockStrings(uint8_t *file) {
    typedef struct { int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLevelLockStrings;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLevelLockStrings;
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
