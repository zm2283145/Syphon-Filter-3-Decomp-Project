#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd): resolve cross-bank sound references (types 7-13) of every loaded bank and look up MIDI blocks for the rest. Name and gBankListHead from the SF2 SYPHON.MAP; compiled with gcc-2.8.1-psx. */

typedef struct SfSound36 {
    int32_t type_00;
    uint32_t data_04;
    uint32_t orig_data_08;
    uint8_t orig_type_0c;
    uint8_t b_0d;
    uint8_t b_0e;
    uint8_t b_0f;
    uint8_t b_10;
    uint8_t b_11;
    uint8_t b_12;
    uint8_t b_13;
    uint16_t h_14;
    uint16_t h_16;
    uint8_t b_18;
    uint8_t index_19;
    uint8_t pad_1a[2];
    SfAddress midi_1c;
    uint32_t flags_20;
} SfSound36;
typedef struct SfBank {
    uint8_t opaque_00[8];
    uint32_t flags_08;
    uint8_t opaque_0c[8];
    struct SfBank *next_14;
    int16_t num_sounds_18;
    uint8_t opaque_1a[6];
    SfSound36 *sounds_20;
} SfBank;
extern SfBank *gBankListHead;
SfBank *snd_FindBankByID(uint32_t id);
SfBank *snd_FindBankByNum(uint8_t num);

void snd_ResolveBankXREFS(void)
{
    SfBank *bank, *target;
    SfSound36 *sound, *src, *entry;
    int32_t i, tried;
    for (bank = gBankListHead; bank; bank = bank->next_14) {
        for (i = 0; i < bank->num_sounds_18; i++) {
            if (bank->sounds_20[i].flags_20 & 1) {
                bank->sounds_20[i].type_00 = bank->sounds_20[i].orig_type_0c;
                bank->sounds_20[i].data_04 = bank->sounds_20[i].orig_data_08;
            }
            target = 0;
            tried = 0;
            if ((uint32_t)(bank->sounds_20[i].type_00 - 7) < 2) {
                target = snd_FindBankByID(bank->sounds_20[i].data_04);
                tried = 1;
            }
            if ((uint32_t)(bank->sounds_20[i].type_00 - 9) < 5) {
                target = snd_FindBankByNum(*(uint8_t *)&bank->sounds_20[i].data_04);
                tried = 1;
            }
            if (target) {
                sound = (SfSound36 *)(i * 36 + (uint32_t)bank->sounds_20);
                if ((uint32_t)(sound->type_00 - 7) < 4) {
                    if (target->num_sounds_18 > sound->index_19) {
                        src = &target->sounds_20[sound->index_19];
                        sound->type_00 = src->type_00;
                        sound->data_04 = (uint32_t)target;
                        sound->b_0d = src->b_0d;
                        if (bank->sounds_20[i].orig_type_0c == 7 || bank->sounds_20[i].orig_type_0c == 9) {
                            sound->b_0e = src->b_0e;
                            sound->b_0f = src->b_0f;
                            sound->b_10 = src->b_10;
                            sound->b_11 = src->b_11;
                            sound->b_12 = src->b_12;
                            sound->b_13 = src->b_13;
                            sound->h_14 = src->h_14;
                            sound->h_16 = src->h_16;
                            sound->b_18 = src->b_18;
                        }
                    } else {
                        sound->data_04 = 0;
                    }
                } else {
                    sound->type_00 = sound->type_00 - 10;
                    bank->sounds_20[i].data_04 = (uint32_t)target;
                }
                bank->sounds_20[i].flags_20 |= 1;
            } else {
                if (tried)
                    bank->sounds_20[i].data_04 = 0;
                else
                    bank->sounds_20[i].data_04 = (uint32_t)bank;
                entry = &bank->sounds_20[i];
                entry->midi_1c = snd_FindMIDIBlock(*(uint32_t *)&entry->orig_type_0c);
            }
        }
        bank->flags_08 |= 2;
    }
}