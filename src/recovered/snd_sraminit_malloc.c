#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_sram.c, SF2 retail 0x80105338); names from the SF2 SYPHON.MAP. */

void snd_SRAMInitMalloc(void)
{
    typedef struct SfSRAMNode24 {
        uint32_t word_00;
        uint32_t word_04;
        uint32_t used_08;
        uint32_t word_0c[3];
    } SfSRAMNode24;
    extern SfSRAMNode24 gSRAMFreeNodeStorage[];
    extern SfAddress gSRAMFreeListHead;
    void snd_SRAMFree(uint32_t address, uint32_t size);
    int32_t i;
    gSRAMFreeListHead = 0;
    for (i = 16; i >= 0; i--)
        gSRAMFreeNodeStorage[i].used_08 = 0;
    snd_SRAMFree(0x1040, 0x7EFBF);
}
