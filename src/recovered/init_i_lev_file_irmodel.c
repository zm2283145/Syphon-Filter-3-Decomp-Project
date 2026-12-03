/* SF3 retail BIN/INIT.OVL +0x2054: iLevFileIRModel. Ported from the SF2 recovered
 * src/recovered/overlay_init_round113.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iLevFileIRModel(uint8_t *file)
{
    extern SfAddress InitGlobal_8016EE04;
    extern int32_t InitCallee_800FB5B4(const char *text);
    if (*(int16_t *)file == 1) {
        uint8_t *cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        {
            SfAddress address = *(volatile SfAddress *)(file + 4);
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            InitGlobal_8016EE04 = address;
            length = InitCallee_800FB5B4(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
    }
}
