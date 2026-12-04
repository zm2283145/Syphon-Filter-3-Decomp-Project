#include "sf3/recovered.h"

/* EGSFrameRotateYXZ: SYPHON.MAP name. Applies a YXZ angle rotation (RotMatrixYXZ of the angles, built as an
 * SVECTOR inside an inline helper) to the frame's rotation matrix relative to 'reference' (MulMatrix0), sets it
 * back if it could be read, then re-orthonormalizes the frame. Returns the get/set result. */
typedef struct { int16_t vx, vy, vz, pad; } SfRotYXZAngles;
typedef struct { int16_t rotation[9]; int16_t pad; int32_t translation[3]; } SfRotYXZMatrix;
extern void *RotMatrixYXZ(SfRotYXZAngles *r, SfRotYXZMatrix *m);
extern void *MulMatrix0(void *a, void *b, void *c);
extern int32_t EGSFrameSetRotationMatrix(void *frame, void *reference, SfRotYXZMatrix *m);
extern int32_t EGSFrameRotationMatrixOrthonormalize(void *frame);

static inline void sfRotYXZFromAngles(int32_t *a, SfRotYXZMatrix *m)
{
    SfRotYXZAngles rot;

    rot = (SfRotYXZAngles){ a[0], a[1], a[2] };
    RotMatrixYXZ(&rot, m);
}

int32_t EGSFrameRotateYXZ(SfFrame *frame, SfFrame *reference, const void *rotation)
{
    SfRotYXZMatrix current;
    SfRotYXZMatrix rot;
    int32_t result;

    result = EGSFrameGetRotationMatrix(frame, reference, (SfMatrixView32 *)&current);
    sfRotYXZFromAngles((int32_t *)rotation, &rot);
    MulMatrix0(&rot, &current, &current);
    if (result == 0)
        result = EGSFrameSetRotationMatrix(frame, reference, &current);
    EGSFrameRotationMatrixOrthonormalize(frame);
    return result;
}
