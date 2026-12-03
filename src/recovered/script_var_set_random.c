#include "sf3/script.h"

int32_t rand(void);

/* Helper name is a guess; retail code is consistent with an inline. */
static inline void iSsVarSetRandom(uint16_t var, uint32_t range)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] = (uint32_t)rand() % range;
}

void ssVarSetRandom(uint32_t var, uint32_t range)
{
    iSsVarSetRandom(var, range);
}

