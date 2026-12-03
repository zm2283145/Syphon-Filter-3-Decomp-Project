#include "sf3/recovered.h"

/* ScriptReset: SYPHON.MAP name (ported from SF2 main-b). */

/* ScriptReset: SYPHON.MAP name; clears every script variable and local and re-enables the LEVEL script. ssLevelScriptName (gp 0x8011F34C, the string LEVEL) is an authored name. gcc-2.7.2-psx. */
void ScriptReset(void)
{
    extern int16_t ssScriptCount;
    extern uint8_t *ssScriptArray[];
    extern uint8_t *ssLevelScript;
    extern char ssLevelScriptName[8];
    extern void ScriptFlush(void);
    extern uint8_t *FindScriptByName(char *name);
    extern void ScriptEnable(uint8_t *script);

    uint8_t *script;
    int32_t i, j;

    ScriptFlush();
    for (i = 0; i < ssScriptCount; i++) {
        script = ssScriptArray[i];
        for (j = script[2]; j < script[1]; j++)
            (*(int16_t **)(script + 0x0c))[j] = 0;
        for (j = 0; j < script[3]; j++)
            (*(int16_t **)(script + 0x10))[j] = 0;
    }
    script = FindScriptByName(ssLevelScriptName);
    ssLevelScript = script;
    if (script)
        ScriptEnable(script);
}
