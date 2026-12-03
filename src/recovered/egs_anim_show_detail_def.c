/* EGSAnimShowDetailDef: name from SF3 linker symbols / SF2 prototype map naming; layout is a guess. */
#include <stdint.h>
extern void EGSAnimInitBox(void *anim, void *def);

void EGSAnimShowDetailDef(uint8_t *detail)
{
    uint8_t *anim = *(uint8_t **)(detail + 16);
    detail[10] |= 4;
    EGSAnimInitBox(anim, *(void **)(anim + 36));
}

