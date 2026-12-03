#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsframe_create.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSFrameCreate(int **frame)
{
    struct matrix32 { int w[8]; };
    extern struct matrix32 gEGSIdentityMatrix;
    int *created = (int *)EGSMemMalloc(36);
    *frame = created;
    if (created == 0)
        return 3;
    *(struct matrix32 *)created = gEGSIdentityMatrix;
    (*frame)[8] = 0;
    return 0;
}
