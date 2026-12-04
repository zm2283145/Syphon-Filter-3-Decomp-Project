#include "sf3/recovered.h"

/* Script command 0x41 (ssCmdArray slot ssCmd41; no SF2 prototype counterpart, placeholder name kept). Compiled with gcc-2.7.2-psx. */

/* Script command 0x41 (ssCmdArray slot; no SF2 prototype counterpart, name kept as the placeholder ssCmd41).
   Re-parents gobj a's frame hierarchy node under gobj b's frame and refreshes the hierarchy. */
void ssCmd41(int32_t a, int32_t b)
{
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    uint8_t *fa = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[(int16_t)a] + 8) + 0x0c);
    uint8_t *fb = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[(int16_t)b] + 8) + 0x0c);
    uint8_t *node = *(uint8_t **)(fa + 0x20);
    uint8_t *old = *(uint8_t **)(node + 0x20);
    *(uint8_t **)(node + 0x20) = fb;
    *(*(uint8_t **)(fa + 0x20) + 0x2c) = 1;
    *(int32_t *)(*(uint8_t **)(fb + 0x20) + 0x28) = *(int32_t *)(*(uint8_t **)(old + 0x20) + 0x28);
    *(int32_t *)(*(uint8_t **)(fb + 0x20) + 0x24) = *(int32_t *)(*(uint8_t **)(old + 0x20) + 0x24);
    EGSFrameUpdateHierarchy(fa);
}