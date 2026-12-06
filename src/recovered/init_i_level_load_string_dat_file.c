/* SF3 retail BIN/INIT.OVL +0x2E7C..+0x2FAC: iLevelLoadStringDatFile (304 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* iLevelLoadStringDatFile (SF2 twin): level string-file reader. Renamed labels: D_8012B114->D_8012E3A8, D_8016881C->D_8016EB04. */
/* iLevelLoadStringDatFile: Level string-file reader: points the string data and the read cursor at the word-aligned block after the level data header, then dispatches each section through the section-reader table at 0x8016EB04. */
void iLevelLoadStringDatFile(void)
{
    extern void iLevelDatGetShort();
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern int32_t D_8012E3A8[];
    extern uint8_t *gLevData;
    extern int32_t *gLevData2;
    extern void (*D_8016EB04[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;
    register uint32_t idx __asm__("$3"); /* register hint: word index in v1 as in retail; emits no code */
    uint8_t *q;

    q = gLevData + (*(int32_t *)(gLevData + 0x88) * 16 + 0x90);
    idx = ((uint32_t)q - (uint32_t)D_8012E3A8) / 4;
    gLevData2 = &D_8012E3A8[idx];
    file.f8 = 1;
    idx += 0x10;
    file.cursor = (uint8_t *)&D_8012E3A8[idx];
    iLevelDatGetShort(&file, &count);
    n = count;
    i = 0;
    if (i < n) {
        f = &file;
        tbl = D_8016EB04;
    next:
        if (*file.cursor == 0xFE) {
            do {
                p = f->cursor++;
            } while (p[1] == 0xFE);
        }
        iLevelDatGetShort(&file, &type);
        iLevelDatGetShort(&file, &file.f0);
        tbl[type](&file);
        i++;
    if (i < n) goto next;
    }
}
