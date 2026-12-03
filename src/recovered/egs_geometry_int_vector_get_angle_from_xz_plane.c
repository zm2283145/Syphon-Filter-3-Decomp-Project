#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern int SquareRoot0(int value);
extern int ratan2(int y, int x);

int EGSGeometryINT_VectorGetAngleFromXZPlane(int *vector, int *angle)
{
    int length[2];
    int *p = length;

    p[0] = SquareRoot0(vector[0] * vector[0] + vector[2] * vector[2]);
    *angle = -ratan2(vector[1], length[0]);
    return 0;
}
