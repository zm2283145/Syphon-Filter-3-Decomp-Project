#include "sf3/recovered.h"

/* iEdgeListUpdateMovingEdgePositions: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800B9AA8); symbols relocated to SF3 addresses. */

void iEdgeListUpdateMovingEdgePositions(uint8_t *edges)
{
    typedef struct SfMeEdge {
        int32_t p0[4];
        int32_t p1[4];
        int32_t dir[4];
        int32_t normal[4];
        uint8_t pad_40[8];
        int32_t local0[4];
        int32_t local1[4];
        uint8_t *owner_68;
    } SfMeEdge;
    SfMeEdge *edge;
    const SfFrame *frame;
    int32_t i;

    for (i = 0; i < *(int32_t *)(edges + 0x48); i++) {
        edge = ((SfMeEdge **)(edges + 0x4c))[i];
        if (edge->owner_68) {
            frame = *(const SfFrame **)(*(uint8_t **)(edge->owner_68 + 8) + 12);
            EGSFrameTransformPoint((uint32_t *)edge->local0, frame, 0, (uint32_t *)edge->p0);
            EGSFrameTransformPoint((uint32_t *)edge->local1, frame, 0, (uint32_t *)edge->p1);
            edge->normal[1] = 0;
            edge->dir[0] = edge->p1[0] - edge->p0[0];
            edge->dir[1] = edge->p1[1] - edge->p0[1];
            edge->normal[0] = -(edge->dir[2] = edge->p1[2] - edge->p0[2]);
            edge->normal[2] = edge->dir[0];
            GTEMath_VectorNormal((uint32_t *)edge->normal, (uint32_t *)edge->normal);
        }
    }
}
