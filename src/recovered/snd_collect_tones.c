#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd): collect the tones of a bank program whose key range covers a note. Name from the SF2 SYPHON.MAP; compiled with gcc-2.8.1-psx. Keys: program address as integer sound*8 + table, count in a local, tones indexed tone[i]. */

typedef struct SfTone24 {
    uint8_t opaque_00[6];
    uint8_t low_06;
    uint8_t high_07;
    uint8_t opaque_08[16];
} SfTone24;
typedef struct SfProgram8 {
    uint8_t count_00;
    uint8_t opaque_01[3];
    SfTone24 *tones_04;
} SfProgram8;
int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfTone24 **out)
{
    SfProgram8 *program;
    SfTone24 *tone;
    int32_t i, count, found = 0;
    if (sound >= *(int16_t *)(bank + 0x1a))
        return found;
    program = (SfProgram8 *)(sound * 8 + *(uint32_t *)(bank + 0x24));
    count = program->count_00;
    tone = program->tones_04;
    for (i = 0; i < count; i++) {
        if (note >= tone[i].low_06 && note <= tone[i].high_07) {
            *out++ = &tone[i];
            found++;
        }
    }
    return found;
}