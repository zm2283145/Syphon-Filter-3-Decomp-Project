#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_bank.c, SF2 retail 0x800FC728); names from the SF2 SYPHON.MAP. */

int32_t snd_RegisterMIDI(uint8_t *block)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    void snd_InsertMIDIBlockInList(uint8_t *block);
    SfMultiMIDIBlock *multi;
    uint8_t *child;
    int32_t i;
    switch (*(uint32_t *)block) {
    case 0x2044494D: /* "MID " */
        *(SfAddress *)(block + 0x14) = (SfAddress)(uintptr_t)snd_FindBankByID(*(uint32_t *)(block + 0x10));
        *(uint32_t *)(block + 0x0c) = 0;
        *(SfAddress *)(block + 0x20) = 0;
        *(SfAddress *)(block + 0x18) += (SfAddress)(uintptr_t)block;
        *(SfAddress *)(block + 0x1c) = *(SfAddress *)(block + 0x18);
        snd_InsertMIDIBlockInList(block);
        break;
    case 0x44494D4D: /* "MMID" */
        multi = (SfMultiMIDIBlock *)block;
        multi->next_0c = 0;
        snd_InsertMIDIBlockInList((uint8_t *)multi);
        for (i = 0; i < multi->count_07; i++) {
            child = (uint8_t *)(uintptr_t)(multi->blocks_10[i] + (SfAddress)(uintptr_t)multi);
            multi->blocks_10[i] = (SfAddress)(uintptr_t)child;
            snd_RegisterMIDI(child);
            *(SfAddress *)(child + 0x20) = (SfAddress)(uintptr_t)multi;
        }
        break;
    }
    return 0;
}
