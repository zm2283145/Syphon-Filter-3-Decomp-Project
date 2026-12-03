#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

int32_t SpriteDisposeTemporary(SfTempSprite44 *sprite)
{
    int32_t index;
    int32_t count;
    int32_t result = 0;
    index = (int32_t)(sprite - sf3_sprite_temporary);
    if ((uint32_t)index >= 42u)
        return 2;
    if (sf3_sprite_temporary_lengths[index] <= 0)
        return 3;
    count = 1;
    if (count < sf3_sprite_temporary_lengths[index]) {
        do {
            if (sf3_sprite_temporary_lengths[count + index] != 0) {
                goto invalid;
            }
            sf3_sprite_temporary_lengths[count + index] = -1;
            ++count;
        } while (count < sf3_sprite_temporary_lengths[index]);
    }
    if (sf3_sprite_temporary_lengths[count + index] == 0)
        goto released;
invalid:
    result = 3;
released:
    sf3_sprite_temporary_lengths[index] = -1;
    return result;
}