#include "sf3/recovered.h"

void iCollisionGobjGetLowCeilingBox(void *gobj, void **out)
{
    uint8_t *model = *(uint8_t **)((uint8_t *)gobj + 12);
    uint8_t *box = *(uint8_t **)(model + 0x160);
    *out = box + 0x160;
}
