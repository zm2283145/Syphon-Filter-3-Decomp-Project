#include "sf3/recovered.h"

/* SF3-only routine between CollisionGobjGetFaceBelow and CollisionAnimFaceGetTextureClass (no SF2 prototype counterpart). Name is a GUESS: returns the int16 at +2 of the record at gobj->info(+0x0C)->+0x160. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetInfoField2(uint8_t *gobj)
{
    return *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x160) + 2);
}