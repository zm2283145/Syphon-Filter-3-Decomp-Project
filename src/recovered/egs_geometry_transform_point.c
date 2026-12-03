#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsgeometry_transform_point.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSGeometry_TransformPoint(const uint32_t *point, const uint8_t *matrix, uint32_t *output)
{
    ApplyMatrixLV(matrix, point, output);
    output[0] += *(uint32_t *)(matrix + 20);
    output[1] += *(uint32_t *)(matrix + 24);
    output[2] += *(uint32_t *)(matrix + 28);
    return 0;
}
