#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B2398); names from the SF2 SYPHON.MAP. */

extern uint32_t ssData;

void ssNpcGetHitpointsFcn(int16_t index)
{
    /* gGobjArray_far: authored alias of gGobjArray; the incomplete array type keeps absolute LUI addressing. */
    extern SfAddress *gGobjArray_far[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray_far[0][index];
    ssData = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
}
