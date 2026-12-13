/* SF3 retail BIN/INIT.OVL +0xC9D0..+0xCBAC: ScriptInit (476 bytes); the assembler pads its .text to 480 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* ScriptInit (SF2 twin): script system init - resets the script/XA/subtitle state, builds the opcode dictionaries once, loads the level script file and relocates each script's six section pointers, then resets the scripts or finds the level script. Renamed labels: D_8010C874->D_8010F594, D_8011F9D4->D_80122730, D_80158C50->D_8015ECB8, D_80158C5C->D_8015ECC4, D_80168940->D_8016EC1C, D_8011F330->D_80122078. */
/* ScriptInit: Script system init: resets the script/XA/subtitle state, builds the opcode dictionaries once, loads the level's script file and relocates every script's six section pointers (registering each in ssScriptArray), then resets the scripts or, for a level reload, finds the level script by name. */
void ScriptInit(int32_t level)
{
    struct Script { uint8_t pad00[8]; uint8_t *p8; uint8_t *pc; uint8_t *p10; uint8_t *p14; uint8_t *p18; uint8_t *p1c; };
    extern int16_t ssThisXA;
    extern int32_t ssScriptList;
    extern int32_t ssCurrentScript;
    extern int32_t gModelLoadedGobj;
    extern int32_t ssThisXATime;
    extern int32_t ssExecuteTime;
    extern int32_t ssSubtitleString;
    extern int32_t ssSubtitlePacket;
    extern int16_t D_80122078[];
    extern int16_t D_8012205A;
    extern int16_t D_8012205C;
    extern uint8_t D_8016EC1C;
    extern int16_t gSysInfo;
    extern char *D_8010F594[];
    extern char D_8015ECB8[];
    extern char D_8015ECC4[];
    extern int32_t *D_80122730;
    extern int16_t ssScriptCount;
    extern struct Script *ssScriptArray[];
    extern struct Script *ssLevelScript;
    extern void BuildOpcodeDictionaries(void);
    extern int32_t SysLoadData(char *name, int32_t **out, int32_t a);
    extern void ScriptReset(void);
    extern struct Script *FindScriptByName(char *name);
    char buf[40];
    int32_t i;
    int32_t *p;

    ssScriptList = 0;
    ssCurrentScript = 0;
    gModelLoadedGobj = 0;
    ssThisXA = -1;
    ssThisXATime = 0;
    ssExecuteTime = 0;
    ssSubtitleString = -1;
    ssSubtitlePacket = 0;
    D_8012205A = -1;
    D_8012205C = -1;
    { int32_t k; for (k = 0; k < 2; k++) D_80122078[k] = -1; }
    if (D_8016EC1C == 0) {
        BuildOpcodeDictionaries();
        D_8016EC1C = 1;
    }
    sprintf(buf, D_8015ECB8, D_8010F594[gSysInfo], D_8010F594[gSysInfo]);
    if (SysLoadData(buf, &D_80122730, 0) != 0) {
        ssScriptCount = D_80122730[0];
        p = D_80122730 + 1;
        for (i = 0; i < ssScriptCount; i++, p++) {
            struct Script *s = (struct Script *)((uint8_t *)D_80122730 + *p);
            s->p8 = (uint8_t *)s + (int32_t)s->p8;
            s->pc = (uint8_t *)s + (int32_t)s->pc;
            s->p10 = (uint8_t *)s + (int32_t)s->p10;
            s->p14 = (uint8_t *)s + (int32_t)s->p14;
            s->p18 = (uint8_t *)s + (int32_t)s->p18;
            s->p1c = (uint8_t *)s + (int32_t)s->p1c;
            ssScriptArray[i] = s;
        }
        if (level == 0)
            ScriptReset();
        else
            ssLevelScript = FindScriptByName(D_8015ECC4);
    }
}
