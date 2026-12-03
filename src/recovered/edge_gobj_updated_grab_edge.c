#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/edge_grab.c, SF2 retail 0x800BE118); names from the SF2 SYPHON.MAP. */

uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj)
{
    uint8_t *edge;
    uint8_t *owner;
    uint8_t *result;
    SfFrame *frame;
    if (gobj != 0) {
        gobj = *(uint8_t **)(gobj + 0xC);
        if (gobj != 0) {
            edge = *(uint8_t **)(gobj + 0x158);
            if (edge != 0) {
                owner = *(uint8_t **)(edge + 0xE8);
                result = edge + 0x98;
                if (owner != 0) {
                    frame = *(SfFrame **)(*(uint8_t **)(owner + 8) + 0xC);
                    EGSFrameTransformPoint((uint32_t *)(edge + 0xC8), frame, 0, (uint32_t *)result);
                    EGSFrameTransformVector((uint32_t *)(edge + 0xD8), frame, 0, (uint32_t *)(edge + 0xA8));
                    *(int32_t *)(edge + 0xBC) = 0;
                    *(int32_t *)(edge + 0xB8) = -*(int32_t *)(edge + 0xB0);
                    *(int32_t *)(edge + 0xC0) = *(int32_t *)(edge + 0xA8);
                    GTEMath_VectorNormal((uint32_t *)(edge + 0xB8), (uint32_t *)(edge + 0xB8));
                }
                return result;
            }
        }
    }
    return 0;
}
