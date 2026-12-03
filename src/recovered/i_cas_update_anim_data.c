#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_casupdate_anim_data.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iCASUpdateAnimData(uint8_t *cas, int old, int new)
{
    extern uint8_t *gCASAnimDataList[];
    extern void BFClear(uint32_t *, const uint32_t *, int32_t);
    if (old != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) &= ~*(uint32_t *)(gCASAnimDataList[old] + 28);
        BFClear(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[old] + 16), 43);
    }
    if (new != -1) {
        *(uint32_t *)(*(uint8_t **)(cas + 16) + 8) |= *(uint32_t *)(gCASAnimDataList[new] + 24);
        BFSet(*(uint32_t **)(cas + 16), (uint32_t *)(gCASAnimDataList[new] + 8), 43);
    }
}
