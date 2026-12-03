#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

SfTempSprite44 *SpriteGetTemporary(int32_t count)
{
    int32_t i, j;
    SfTempSprite44 *sprite;
    for (i = 0; i + count < 42; i += sf3_sprite_temporary_lengths[i]) {
        if (sf3_sprite_temporary_lengths[i] <= 0) {
            for (j = i; sf3_sprite_temporary_lengths[j] < 0 && j < i + count; ++j)
                ;
            if (j == i + count)
                break;
            i = j;
        }
    }
    if (i + count > 42)
        return NULL;
    sf3_sprite_temporary_lengths[i] = count;
    for (j = i + 1; j < i + count; ++j)
        sf3_sprite_temporary_lengths[j] = 0;
    sprite = &sf3_sprite_temporary[i];
    SpriteInit((uint8_t *)sprite, count);
    return sprite;
}

