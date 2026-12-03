#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_losget_gobj_lostest_point.c, adapted to SF3 (SF3 reorders the checks and tests the frame list pointer); names from the SF2 SYPHON.MAP. */

void LOSGetGobjLOSTestPoint(uint8_t *gobj, int *point)
{
    int *frame;
    if ((unsigned char)(gobj[38] - 1) < 2 && (*(int *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 16) + 40) & 0x400000)
        && *(int *)(gobj + 12) && !((*(uint8_t **)(gobj + 8))[8] & 0x10)
        && (frame = *(int **)(*(uint8_t **)(gobj + 8) + 24)) != 0) {
        frame = *(int **)frame;
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1] - 8;
    } else {
        frame = *(int **)(*(uint8_t **)(gobj + 8) + 12);
        point[0] = frame[5];
        point[1] = frame[6];
        point[2] = frame[7];
        point[1] = -point[1];
    }
}