#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/cobj_remove_wrappers.c, SF2 retail 0x800983E8); names from the SF2 SYPHON.MAP. */

void CobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj)
{
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, int32_t all);
    iCobjForceExitFromHotboxesInActiveSectors(gobj, 0);
}
