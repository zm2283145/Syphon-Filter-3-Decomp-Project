/* SF3 retail BIN/INIT.OVL +0x2198..+0x26B0: iLevFileMovieData (212 bytes), iCmnFileStringTable (688) and iCmnFileItemStringTable (404); the assembler pads the 1,304-byte .text to 1,312 (8 unowned alignment bytes, flagged on the last row). */
#include "sf2/recovered.h"

/* iLevFileMovieData (SF2 SYPHON.MAP order name): level-file movie data section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; uint8_t common; } LevFile;

void iLevFileMovieData(LevFile *f)
{
    extern struct { uint8_t a[39]; uint8_t b[39]; } D_8012E358;
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    int32_t i, n;
    uint8_t idx;
    uint8_t val;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &idx);
        iLevelDatGetByte(f, &val);
        D_8012E358.a[idx] = val;
        iLevelDatGetByte(f, &val);
        D_8012E358.b[idx] = val;
    }
}

/* iCmnFileStringTable (SF2 SYPHON.MAP order name): common/level string table reader. */
void iCmnFileStringTable(LevFile *f)
{
    extern char *D_8013C3B8[];
    extern char *D_8013C328[];
    extern int32_t D_801223C4;
    extern char *D_801223D8;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    int16_t id;
    char *tmp;
    char **p;
    int32_t i, n;

    if (f->common == 0) {
        n = 39;
        if (f->count < 40)
            n = f->count;
        i = 0;
        if (i < n) {
        next1:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            D_8013C3B8[id] = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < n)
                goto next1;
        }
        n = 75;
        if (f->count < 76)
            n = f->count;
        if (i < n) {
        next2:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            D_8013C328[id] = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < n)
                goto next2;
        }
        n = f->count;
        for (; i < n; i++) {
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            tmp = f->cursor;
            f->cursor += strlen(f->cursor) + 1;
        }
    } else {
        D_801223C4 = f->count;
        i = 0;
        if (i < D_801223C4) {
        next3:
            while (*f->cursor == 0xFE)
                f->cursor++;
            iLevelDatGetShort(f, &id);
            p = &D_801223D8;
            if (i != 0)
                p = &tmp;
            *p = f->cursor;
            i++;
            f->cursor += strlen(f->cursor) + 1;
            if (i < D_801223C4)
                goto next3;
        }
    }
}

/* iCmnFileItemStringTable (SF2 SYPHON.MAP order name): item string table reader. */
void iCmnFileItemStringTable(LevFile *f)
{
    extern char *D_8013C078[][4];
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int16_t id;
    char *tmp;
    int32_t i, j, n;

    n = 42;
    if (f->count < 43)
        n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        for (j = 0; j < 4; j++) {
            iLevelDatGetString(f, &D_8013C078[id][j]);
        }
    }
    n = f->count;
    for (; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        for (j = 0; j < 4; j++) {
            iLevelDatGetString(f, &tmp);
        }
    }
}
