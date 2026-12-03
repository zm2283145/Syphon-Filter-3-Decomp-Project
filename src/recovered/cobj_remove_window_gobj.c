#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_remove_wrappers.c, SF2 retail 0x80097644); names from the SF2 SYPHON.MAP. */

int32_t CobjRemoveWindowGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x30);
    return 1;
}
