#include "sf3/recovered.h"

extern SfFileSlot sf3_file_slots[5];
extern uint8_t sf3_files_initialized;

SfAddress FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!sf3_files_initialized) {
        sf3_files_initialized = 1;
        marker = 0xcacacacau;
        __asm__("" : "=r"(marker) : "0"(marker));
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)sf3_file_slots + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (sf3_file_slots[i].word[1] == 0xcacacacau) {
            sf3_file_slots[i].word[1] = 0;
            return (SfAddress)(uintptr_t)&sf3_file_slots[i];
        }
    }
    return 0;
}
