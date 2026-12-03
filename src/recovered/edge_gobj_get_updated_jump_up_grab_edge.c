#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/edge_grab.c, SF2 retail 0x800BE1DC); names from the SF2 SYPHON.MAP. */

void EdgeGobjGetUpdatedJumpUpGrabEdge(uint8_t *gobj)
{
    typedef struct { int32_t w[21]; } SfGrabEdge;
    extern uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    *(SfGrabEdge *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x98) =
        *(SfGrabEdge *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4) + 0x268);
    EdgeGobjGetUpdatedGrabEdge(gobj);
}
