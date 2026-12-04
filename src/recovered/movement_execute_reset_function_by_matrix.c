#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_movement_execute_reset_function_by_matrix.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void movementExecuteResetFunction_ByMatrix(void (*reset)(char *, void *), char *gobj, int *matrix)
{
    struct matrix32 { int w[8]; };
    struct reset_info { int unknown; int zero; struct matrix32 matrix; unsigned int flags; int pad[4]; } info;
    info.zero = 0;
    if (matrix)
        info.matrix = *(struct matrix32 *)matrix;
    info.flags = (info.flags & ~1) | (matrix != 0);
    reset(gobj, &info);
}
