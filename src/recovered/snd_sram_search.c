#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd). Ported from SF2 main-b's matched 989snd source; names from the SF2 SYPHON.MAP.
 * Compiled with gcc-2.8.1-psx (the 989snd library was built with a gcc 2.8-era compiler). */

extern SfAddress gBankListHead;
extern uint32_t gTransfering;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern SfAddress gTransferDoneCallback;
uint32_t snd_GetTick(void);

uint8_t *snd_SRAMSearch(uint8_t *node, uint32_t size)
{
    if (node == 0)
        return 0;
    if (*(uint32_t *)(node + 4) < size)
        return snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x14), size);
    return node;
}
