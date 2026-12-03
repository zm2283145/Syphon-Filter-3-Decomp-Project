/* Names from the SF2 prototype SYPHON.MAP; EGSFace layout and parameter names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int32_t flags; VECTOR v[3]; } EGSFace; /* layout guess: three 16-byte vertices at +4 */

extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(VECTOR *point, EGSFace *face, VECTOR *out)
{
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(point, &origin, &e1, &e2, out);
}

