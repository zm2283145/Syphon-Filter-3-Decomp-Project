#include "sf3/recovered.h"

/* The function name is an SF3 guess based on its callers and the depth it stores. */
typedef struct SfFaceDepthFace SfFaceDepthFace;

extern int32_t iCollisionGobjFaceScreenDepth(uint8_t *gobj, SfFaceDepthFace *face);

void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, SfFaceDepthFace *face)
{
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);

#ifdef SF_PS1_MATCHING
    {
        /* Retail keeps the incoming face in a1 until the two info loads finish. */
        register SfFaceDepthFace *incoming __asm__("$5") = face;
        __asm__ __volatile__("" : "=r"(incoming) : "0"(incoming), "r"(info));
        face = incoming;
    }
#endif
    if (face != 0) {
        EGSMiscMemcpy(info + 312, face, 10);
        *(int16_t *)(info + 2) = iCollisionGobjFaceScreenDepth(gobj, face);
    } else {
        *(int32_t *)(info + 332) = 0;
        *(int16_t *)(info + 2) = 0;
    }
}
