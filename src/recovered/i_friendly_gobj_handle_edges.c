#include "sf3/recovered.h"

/* iFriendlyGobjHandleEdges: name from the SF2 prototype SYPHON.MAP (SF2 0x800B6CAC, same 564 bytes, same callees). Tagged bit-array test written as a static inline (word and mask computed before the load). */

/* iFriendlyGobjHandleEdges: name from the SF2 prototype SYPHON.MAP (SF2 0x800B6CAC, same 564 bytes and
   callees iEdgeListUpdateMovingEdgePositions, iEdgeFind, iEdgeValidate, CollisionGobj2ConstrainingEdge,
   iEdgeCheckYRange). Finds the best edge of one edge class for the game object, constrains the object
   to it and records which edge modes became available. mEdgeConstrainInfo is a GUESSED name for the
   data the prototype addresses as mEdgeDetectionInfo+0x1524. Layouts partial. */

typedef struct SfHeEdges {
    int32_t mode_any;
    int32_t mode_a;
    int32_t mode_b;
    uint8_t pad_0c[24];
    int32_t radius;
} SfHeEdges;

typedef struct SfHeEdge {
    uint8_t pad_00[68];
    uint32_t flags;
} SfHeEdge;

typedef struct SfHeState {
    uint8_t pad_000[340];
    uint32_t edge_modes;
} SfHeState;

typedef struct SfHeGobj {
    uint8_t pad_00[12];
    SfHeState *state;
    uint8_t *bits;
} SfHeGobj;

extern int32_t mEdgeConstrainInfo[4];
extern void iEdgeListUpdateMovingEdgePositions(SfHeEdges *edges);
extern SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges);
extern uint8_t iEdgeValidate(SfHeEdge *edge, uint8_t *friendly, SfHeEdges *edges);
extern void CollisionGobj2ConstrainingEdge(uint8_t *gobj, int32_t radius, int32_t hand_radius, int32_t *info,
                                           int32_t *edge, int32_t *edge_line, uint8_t *free_a,
                                           uint8_t *free_b, int32_t *box);
extern uint8_t iEdgeCheckYRange(SfHeEdge *edge, int32_t *box, uint8_t *friendly, SfHeEdges *edges);

static inline uint8_t iBitArrayTest(uint8_t *bits, int32_t index)
{
    uint32_t tag = (uintptr_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (((uint32_t *)bits)[word] & mask) != 0;
}
void iFriendlyGobjHandleEdges(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    SfHeEdge *edge;
    uint8_t ok;
    int32_t box[4];
    uint8_t free_a;
    uint8_t free_b;

    iEdgeListUpdateMovingEdgePositions(edges);
    edge = iEdgeFind(gobj, friendly, edges);
    if (!edge || !iEdgeValidate(edge, friendly, edges)) {
        return;
    }
    ok = 1;
    CollisionGobj2ConstrainingEdge((uint8_t *)gobj, edges->radius, iBitArrayTest(gobj->bits, 1) ? 24 : 12,
                                   mEdgeConstrainInfo, (int32_t *)edge, (int32_t *)((uint8_t *)edge + 32), &free_a, &free_b, box);
    if (gobj->bits[12] != 8) {
        ok = iEdgeCheckYRange(edge, box, friendly, edges);
    }
    if (!ok) {
        return;
    }
    if (free_a) {
        edge->flags &= ~1;
    } else {
        edge->flags |= 1;
        if (edges->mode_a != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_a;
        }
    }
    if (free_b) {
        edge->flags &= ~2;
    } else {
        edge->flags |= 2;
        if (edges->mode_b != -1) {
            gobj->state->edge_modes |= 1 << edges->mode_b;
        }
    }
    if (edges->mode_any != -1) {
        gobj->state->edge_modes |= 1 << edges->mode_any;
    }
}