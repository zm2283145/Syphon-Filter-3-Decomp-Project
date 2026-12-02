#include "sf3/recovered.h"

/* Only the 44-byte stride is established for this table. */
extern uint8_t sf3_foot_fx_texture_table[];

uint8_t *SpriteFootFxTextureGet(int index)
{
    return sf3_foot_fx_texture_table + index * 44;
}
