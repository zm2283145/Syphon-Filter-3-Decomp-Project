/* SF3 retail BIN/INIT.OVL +0xB34: iLoadCommonDatFileInit. Ported from the SF2 recovered
 * src/recovered/overlay_init_round112.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * SF3 table sizes differ (39 entries, 36/43 clears). */
#include "sf2/recovered.h"

void iLoadCommonDatFileInit(void)
{
    extern uint32_t InitArray_8013C450;
    extern uint32_t InitArray_8013C3B4;
    extern uint32_t InitArray_8013C078;
    extern int8_t InitBytes_8012E358[];
    uint32_t *words;
    int32_t j;
    int32_t i;
    uint32_t *row;
    int32_t zero = 0;
    i = 38;
    words = &InitArray_8013C450;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 35;
    words = &InitArray_8013C3B4;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 0;
    do {
        row = &InitArray_8013C078 + i * 4;
        j = 3;
        words = row + 3;
        do { *words = zero; j--; words--; } while (j >= 0);
        i++;
    } while (i < 42);
    for (i = 0; i < 39; i++) {
        InitBytes_8012E358[i] = -1;
        InitBytes_8012E358[i + 39] = -1;
    }
}
