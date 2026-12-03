#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FDB48); names from the SF2 SYPHON.MAP. */

uint8_t *snd_GetRealMIDIStream(uint8_t *handle)
{
    typedef struct SfMIDIBlockHeader {
        uint32_t id_00;
        uint8_t pad_04[3];
        uint8_t count_07;
        uint32_t word_08[2];
        SfAddress stream_10[1];
    } SfMIDIBlockHeader;
    SfMIDIBlockHeader *block = (SfMIDIBlockHeader *)(uintptr_t)*(SfAddress *)(handle + 0x1c);
    if (block == 0)
        return 0;
    if (block->id_00 == 0x2044494D) /* "MID " */
        return (uint8_t *)block;
    if (block->count_07 - 1 < handle[0x19])
        return 0;
    return (uint8_t *)(uintptr_t)block->stream_10[handle[0x19]];
}
