#include "sf3/recovered.h"

/* Script event check evgenCheck: name from the SF2 SYPHON.MAP counterpart (follows evgobjCheck; SF2 copy still unmatched). NPCGetGeneratorIndex is passed the gobj INDEX, not the object pointer. Compiled with gcc-2.7.2-psx. */

int32_t evgenCheck(int32_t index, uint32_t generator)
{
    extern int32_t NPCGetGeneratorIndex(int32_t index);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    generator &= 0xFF;
    if (object[0x26] == 2) {
        if ((**(uint32_t **)(object + 0x1C) & 4) && NPCGetGeneratorIndex(index) == generator)
            return 1;
        return 0;
    }
    return 0;
}