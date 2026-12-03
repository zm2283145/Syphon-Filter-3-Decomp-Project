#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

void SpriteInitTemporary(void)
{
    int32_t i = 0;
    int32_t available = -1;
    int32_t *length = sf3_sprite_temporary_lengths;
    do {
        sf3_sprite_temporary[i].word[10] = 0;
        *length++ = available;
    } while (++i < 42);
}
