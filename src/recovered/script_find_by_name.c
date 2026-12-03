#include "sf3/recovered.h"

/* ssScriptCount and ssScriptArray are SF2 prototype SYPHON.MAP counterpart names. */
extern int16_t ssScriptCount;
extern SfAddress ssScriptArray[];

int strcmp(const char *left, const char *right);

SfAddress FindScriptByName(const char *name)
{
    int32_t i;

    for (i = 0; i < ssScriptCount; i++) {
        SfAddress script = ssScriptArray[i];

        if (strcmp(*(const char **)(uintptr_t)(script + 0x14u), name) == 0) {
            return script;
        }
    }
    return 0;
}
