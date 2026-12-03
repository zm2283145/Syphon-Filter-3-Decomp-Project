#include "sf3/recovered.h"

// SYM mCursorTarget=0x8014F738
// SYM mCursorCurrent=0x8014F740
// SYM mCursorStep=0x8014F748
typedef struct MenuCursorRect { int16_t v[4]; } MenuCursorRect;
extern MenuCursorRect mCursorTarget[];
extern MenuCursorRect mCursorCurrent;
extern MenuCursorRect mCursorStep;

void iSetSelection(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    int32_t d0, d1, d2, d3;

    *(uint32_t *)&mCursorTarget[0].v[0] = ((left << 6) & 0xFFFF) | (top << 22);
    d0 = mCursorTarget[0].v[0] - mCursorCurrent.v[0];
    d1 = mCursorTarget[0].v[1] - mCursorCurrent.v[1];
    *(uint32_t *)&mCursorTarget[0].v[2] = ((right << 6) & 0xFFFF) | (bottom << 22);
    d2 = mCursorTarget[0].v[2] - mCursorCurrent.v[2];
    d3 = mCursorTarget[0].v[3] - mCursorCurrent.v[3];
    mCursorStep.v[0] = d0 / 4;
    mCursorStep.v[1] = d1 / 4;
    mCursorStep.v[2] = d2 / 4;
    mCursorStep.v[3] = d3 / 4;
}