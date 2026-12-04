#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsframe_create_with_node.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSFrameCreateWithNode(int *frame, int node)
{
    extern int EGSFrameCreate(int *, int);
    extern int EGSFrameCreateNode(int, int);
    int result;
    if ((result = EGSFrameCreate(frame, node)) != 0)
        return result;
    if ((result = EGSFrameCreateNode(frame[0], node)) != 0)
        return result;
    return 0;
}
