#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/friendly_edge_process.c, SF2 retail 0x800BDCCC).
   Name is a GUESS (renamed 2026-12-03 from FriendlyGobjEdgeProcess): the prototype MAP's 816-byte
   FriendlyGobjEdgeProcess is the SF3 routine at 0x800C0C88 (GetSp + iFriendlyGobjEdgeProcess), which calls
   this helper; it reports whether the edge's attached type-7 object moves faster than 0x8000. */

int32_t iFriendlyGobjEdgeObjectIsMoving(uint8_t *gobj)
{
    typedef struct { int32_t v[4]; } SfVec4;
    extern void EGSMath_VectorModulus(SfVec4 *, int32_t *);
    uint8_t *edge = *(uint8_t **)(gobj + 0x68);
    uint8_t *p;
    SfVec4 v;
    int32_t len;
    if (edge != 0 && edge[0x26] == 7) {
        p = *(uint8_t **)(edge + 0xC);
        if (p == 0)
            return 0;
        v = *(SfVec4 *)(p + 0x20);
        EGSMath_VectorModulus(&v, &len);
        if (len > 0x8000)
            return 1;
    }
    return 0;
}
