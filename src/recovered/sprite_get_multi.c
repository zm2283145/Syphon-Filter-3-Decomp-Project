#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Sprites are 44-byte records;
 * lays out count consecutive sprites left to right from the first one's
 * position. */
extern void SpriteGet(int id, uint8_t *sprite);

void SpriteGetMulti(int first, int count, uint8_t *sprites)
{
    int x = *(short *)(sprites + 4);
    int y = *(short *)(sprites + 6);
    int i;
    for (i = 0; i < count;) {
        SpriteGet(first + i, sprites);
        i++;
        *(short *)(sprites + 4) = x;
        *(short *)(sprites + 6) = y;
        x += *(unsigned short *)(sprites + 8);
        sprites += 44;
    }
}