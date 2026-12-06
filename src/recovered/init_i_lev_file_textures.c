/* SF3 retail BIN/INIT.OVL +0xC54..+0x1224: iLevFileTextures (664 bytes), iLevFileBriefing (372) and iLevFileObjectives (452), linked as one 1,488-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevFileTextures (SF2 SYPHON.MAP order name): level-file texture-animation section reader. */
typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
typedef struct {
    int16_t id;
    int16_t id2;
    int32_t count;
    struct { int16_t a, b; } pair[16];
    uint8_t flag[16];
    uint8_t b88;
    uint8_t b89;
    uint8_t pad[2];
} LevelTexture;

void iLevFileTextures(LevFile *f)
{
    extern LevelTexture D_8012B1E0[];
    extern void iLevelDatGetShort();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    int32_t i, j, n, cnt;
    int16_t v;
    uint8_t b;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &D_8012B1E0[i].id);
        iLevelDatGetShort(f, &D_8012B1E0[i].id2);
        iLevelDatGetByte(f, &D_8012B1E0[i].b88);
        iLevelDatGetByte(f, &D_8012B1E0[i].b89);
        iLevelDatGetShort(f, &v);
        cnt = v;
        D_8012B1E0[i].count = cnt;
        for (j = 0; j < cnt; j++) {
            iLevelDatGetShort(f, &D_8012B1E0[i].pair[j].a);
            iLevelDatGetShort(f, &D_8012B1E0[i].pair[j].b);
        }
        for (; j < 16; j++) {
            iLevelDatGetShort(f, &v);
            iLevelDatGetShort(f, &v);
            D_8012B1E0[i].pair[j].a = 0;
            D_8012B1E0[i].pair[j].b = 0;
        }
        for (j = 0; j < cnt; j++)
            iLevelDatGetByte(f, &D_8012B1E0[i].flag[j]);
        for (; j < 16; j++) {
            iLevelDatGetByte(f, &b);
            D_8012B1E0[i].flag[j] = 0;
        }
    }
}

/* iLevFileBriefing (SF2 SYPHON.MAP order name): level-file briefing section reader. */
typedef struct { char *text[3]; int32_t count; char *extra[2]; } LevelBriefing;

void iLevFileBriefing(LevFile *f)
{
    extern LevelBriefing mLevelBriefings[];
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, j, n, m;
    uint8_t c;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        for (j = 0; j < 3; j++)
            iLevelDatGetString(f, &mLevelBriefings[i].text[j]);
        iLevelDatGetByte(f, &c);
        m = c;
        mLevelBriefings[i].count = m;
        for (j = 0; j < m; j++)
            iLevelDatGetString(f, &mLevelBriefings[i].extra[j]);
    }
}

/* iLevFileObjectives (SF2 SYPHON.MAP order name): level-file objective section reader. */
typedef struct {
    int32_t count;
    int32_t f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
    int32_t a28[11];
    int16_t b54[11];
    int16_t c6a[11];
    uint8_t d80[11];
    uint8_t e8b[11];
    uint8_t f96[11];
    char *str[11];
} LevelObjectives;

void iLevFileObjectives(LevFile *f)
{
    extern LevelObjectives mLevelObjectives;
    extern void LevelObjectiveAdd();
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    int32_t i, n, idx;
    uint8_t c;
    uint8_t flag;

    mLevelObjectives.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &flag);
        if (flag)
            LevelObjectiveAdd(idx, -1);
        iLevelDatGetByte(f, &mLevelObjectives.f96[idx]);
        iLevelDatGetByte(f, &c);
        mLevelObjectives.a28[idx] = c;
        iLevelDatGetByte(f, &mLevelObjectives.e8b[idx]);
        iLevelDatGetByte(f, &mLevelObjectives.d80[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.b54[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.c6a[idx]);
        iLevelDatGetString(f, &mLevelObjectives.str[idx]);
    }
}
