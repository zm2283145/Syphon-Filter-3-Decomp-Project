#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: for its single 48-byte record, if active, deletes the owner's display poly with EGSDisplayDeletePoly and clears the pointer. Compiled with gcc-2.7.2-psx. */

typedef struct SfPolyRec48 {
    int32_t active_00;
    uint8_t opaque_04[44];
} SfPolyRec48;
typedef struct SfPolyOwner {
    uint8_t opaque_00[4];
    SfPolyRec48 recs_04[1];
    void *poly_34;
} SfPolyOwner;

void PolyOwnerDeletePolys(SfPolyOwner *owner)
{
    int32_t i;
    for (i = 0; i < 1; i++) {
        if (owner->recs_04[i].active_00) {
            if (owner->poly_34)
                EGSDisplayDeletePoly(owner->poly_34, &owner->recs_04[i]);
            owner->poly_34 = 0;
        }
    }
}