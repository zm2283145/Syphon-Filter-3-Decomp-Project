/* SF3 retail BIN/INIT.OVL +0x4654..+0x46BC: ClearHeapBelow (104 bytes); the assembler pads its .text to 112 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* ClearHeapBelow (SF2 twin): clears the words below a top pointer - the free heap in words less two, minus the INIT overlay size in words, minus 120000. */
/* ClearHeapBelow: Clears the memory below a top pointer, downwards, one word at a time: the free heap (in words, less two) minus the INIT overlay's size in words minus 120000 words. */
void ClearHeapBelow(uint8_t *top)
{
    /* D_00011DB0: absolute link-time constant 0x11DB0, the size of INIT.OVL (73,136 bytes), reached with lui/addiu. */
    extern char D_00011DB0[];
    uint32_t *p;
    int32_t n;
    int32_t i;

    p = (uint32_t *)top - 1;
    n = ((int32_t)EGSMemAvail() >> 2) - 2;
    n -= (uint32_t)D_00011DB0 >> 2;
    n -= 120000;
    for (i = 0; i < n; i++)
        *p-- = 0;
}
