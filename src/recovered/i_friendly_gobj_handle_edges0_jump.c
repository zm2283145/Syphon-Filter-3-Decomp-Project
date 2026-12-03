#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/friendly_edge_wrappers.c, SF2 retail 0x800BCF14); names from the SF2 SYPHON.MAP. */

void iFriendlyGobjHandleEdges0Jump(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x128);
}
