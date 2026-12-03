#include "sf3/recovered.h"

/* iCollisionGobjGetCurrentMoveDir: name from the SF2 prototype SYPHON.MAP (same 232-byte size and call pattern as SF2 0x800B2924, after iCollisionGetIntersectSphere2Face); yaw difference between two collision vectors, rotated by the object orientation. */

/* Name from the SF2 prototype SYPHON.MAP (same 232-byte size and call pattern as SF2 0x800B2924).
   iCollisionZeroVector is a GUESSED name for the all-zero 16-byte constant at 0x8010E1BC. */
typedef struct SfMoveVector {
    int32_t vx, vy, vz, pad;
} SfMoveVector;

extern const SfMoveVector iCollisionZeroVector;
extern int EGSGeometryINT_VectorToAngleYX(int *vector, int *angles);
extern void EGSGeometry_VectorRotateYXZ(SfMoveVector *angles, SfMoveVector *vector, SfMoveVector *out);

void iCollisionGobjGetCurrentMoveDir(uint8_t *gobj, SfMoveVector *out)
{
    SfMoveVector from;
    SfMoveVector to;
    SfMoveVector dir;
    SfMoveVector angles;
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x158);
    int16_t *rot;

    dir = iCollisionZeroVector;
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x18), &from.vx);
    EGSGeometryINT_VectorToAngleYX((int *)(info + 0x08), &to.vx);
    dir.vy = (-from.vy + to.vy) & 0xFFF;
    if (dir.vy > 2048)
        dir.vy -= 4096;
    rot = *(int16_t **)(*(uint8_t **)(gobj + 0x08) + 0x0c);
    angles.vx = rot[2];
    angles.vy = rot[5];
    angles.vz = rot[8];
    angles.vy = -angles.vy;
    EGSGeometry_VectorRotateYXZ(&angles, &dir, out);
}