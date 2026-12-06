/* SF3 retail BIN/INIT.OVL +0x3000..+0x31F8: iLevelLoadDatFile (252 bytes) and iLoadCommonDatFile (252 bytes); the assembler pads the 504-byte .text to 512 (8 unowned alignment bytes, flagged on the last row). */
#include "sf2/recovered.h"

/* iLevelLoadDatFile (SF2 twin): level .DAT loader; SF3 picks the TITLE or TITLE2 overlay origin by the alternate-title flag. Renamed labels: D_8010C874->D_8010F594, D_8012B114->D_8012E3A8, D_80158AD0->D_8015EB2C, D_80158AE0->D_8015EB3C, D_80168770->D_8016EA68, func_801591A0->iLevelLoadDatFileInit, func_8015B794->func_801617F4. */
/* iLevelLoadDatFile: Level data file loader: builds the level .DAT name, initialises the level data state, optionally loads the file, reads the level string file, then loads the level's title overlay and sets the radar world radius. */
void iLevelLoadDatFile(uint8_t load)
{
    extern void iLevelLoadDatFileInit();
    extern int32_t SysLoadData();
    extern void func_801617F4();
    extern void InitFunction_030A8();
    extern int16_t gSysInfo[];
    extern char *D_8010F594[];
    extern char *D_8016EA68[];
    extern char D_8015EB2C[];
    extern char D_8015EB3C[];
    extern uint8_t D_8012E3A8[];
    extern uint8_t *gLevData;
    extern uint8_t _SN_OVL_title_org[];
    extern uint8_t _SN_OVL_title2_org[];
    extern uint8_t titleFlagA_80121B78;
    char name[32];
    char ovl[16];

    sprintf(name, D_8015EB2C, D_8010F594[gSysInfo[0]], D_8010F594[gSysInfo[0]]);
    iLevelLoadDatFileInit();
    gLevData = D_8012E3A8;
    if (load)
        SysLoadData(name, &gLevData, 0x1000);
    func_801617F4();
    sprintf(ovl, D_8015EB3C, D_8016EA68[gSysInfo[0]]);
    SysLoadOverlay(ovl, titleFlagA_80121B78 ? _SN_OVL_title2_org : _SN_OVL_title_org, 1);
    InitFunction_030A8();
    InterfaceSetRadarWorldRadius(0x3C);
}

/* iLoadCommonDatFile (SF2 twin): common .DAT loader and section dispatch. Renamed labels: D_80158AE8->D_8015EB44, D_8016881C->D_8016EB04. */
/* iLoadCommonDatFile: Common data file loader: loads the common .DAT file and dispatches each section (skipping 0xFE padding) through the section-reader table at 0x8016EB04. */
void iLoadCommonDatFile(void)
{
    extern void iLoadCommonDatFileInit();
    extern int32_t SysLoadData();
    extern void iLevelDatGetShort();
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern char D_8015EB44[];
    extern void (*D_8016EB04[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;

    file.f8 = 0;
    iLoadCommonDatFileInit();
    SysLoadData(D_8015EB44, &file.cursor, 0);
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
