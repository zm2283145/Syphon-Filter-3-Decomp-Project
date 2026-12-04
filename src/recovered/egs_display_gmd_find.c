#include <stdint.h>

/* iEGSDisplayGMDFind: name as used by its callers (SF2 prototype SYPHON.MAP; SF3 0x80018560 follows
 * EGSAnimFaceCalculateUnitNormal). Tests a GMD face against the camera: computes the face's unit
 * normal, checks which side of the face the camera position lies on (optionally flipping the
 * normal and reporting it through *flipped), then returns 1 when the angle between the normal and
 * the view direction is outside the 0x97B000 threshold. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } VEC4;

typedef struct {
    uint8_t pad0[4];
    int16_t dir0;
    uint8_t pad6[4];
    int16_t dir1;
    uint8_t pad12[4];
    int16_t dir2;
    uint8_t pad18[2];
    int32_t px, py, pz;
} GMDView;

typedef struct {
    uint8_t pad0[12];
    int16_t nx, ny, nz;
    uint8_t pad18[6];
    int16_t *v0;
} GMDFace;

extern void EGSAnimFaceCalculateUnitNormal(GMDFace *face);

int iEGSDisplayGMDFind(GMDFace *face, GMDView **view, uint8_t twoSided, uint8_t *flipped)
{
    VEC4 dir;
    VEC4 pos;
    VEC4 nrm;
    struct { VEC4 d; int32_t dot; } t;
    GMDView *v = *view;

    pos.vx = v->px;
    pos.vy = v->py;
    pos.vz = v->pz;
    pos.vy = -pos.vy;
    dir.vx = v->dir0;
    dir.vy = v->dir1;
    dir.vz = v->dir2;
    dir.vy = -dir.vy;
    pos.vy = -pos.vy;
    dir.vy = -dir.vy;
    EGSAnimFaceCalculateUnitNormal(face);
    nrm.vx = face->nx;
    nrm.vy = face->ny;
    nrm.vz = face->nz;
    *flipped = 0;
    t.d.vx = pos.vx - face->v0[0];
    t.d.vy = pos.vy - face->v0[1];
    t.d.vz = pos.vz - face->v0[2];
    t.dot = nrm.vx * t.d.vx + nrm.vy * t.d.vy + nrm.vz * t.d.vz;
    if (t.dot < 0) {
        if (!twoSided)
            return 0;
        nrm.vx = -nrm.vx;
        nrm.vy = -nrm.vy;
        nrm.vz = -nrm.vz;
        *flipped = 1;
    }
    t.dot = nrm.vx * dir.vx + nrm.vy * dir.vy + nrm.vz * dir.vz;
    return t.dot <= 0x97B000;
}
