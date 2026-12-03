/* EGSGeometry_VectorRotateYXZ / EGSGeometry_VectorReverseRotateYXZ: names from the SF2 prototype SYPHON.MAP (SF3
 * 0x80027ECC / 0x80027FD4). Rotate 'v' by the YXZ Euler angles in 'angles' (RotMatrixYXZ, then ApplyMatrixLV, or
 * ApplyTransposeMatrixLV for the reverse rotation); a zero vector is copied unchanged. Return 0. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
typedef struct { int16_t vx, vy, vz, pad; } SfSVector;
typedef struct { int16_t m[3][3]; int32_t t[3]; } SfMatrix;
extern void *memset(void *dst, int c, unsigned int n);
extern SfMatrix *RotMatrixYXZ(SfSVector *r, SfMatrix *m);
extern SfVector *ApplyMatrixLV(SfMatrix *m, SfVector *v, SfVector *out);
extern SfVector *ApplyTransposeMatrixLV(SfMatrix *m, SfVector *v, SfVector *out);

int32_t EGSGeometry_VectorRotateYXZ(SfVector *v, SfVector *angles, SfVector *out)
{
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ(&rot2, mp);
        ApplyMatrixLV(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}
int32_t EGSGeometry_VectorReverseRotateYXZ(SfVector *v, SfVector *angles, SfVector *out)
{
    SfMatrix m;
    SfSVector rot2;
    SfSVector rot;
    SfMatrix *mp;

    if (v->vx != 0 || v->vy != 0 || v->vz != 0) {
        memset(&rot, 0, sizeof(rot));
        rot.vx = angles->vx;
        rot.vy = angles->vy;
        rot.vz = angles->vz;
        rot2 = rot;
        mp = &m;
        RotMatrixYXZ(&rot2, mp);
        ApplyTransposeMatrixLV(mp, v, out);
    } else {
        *out = *v;
    }
    return 0;
}