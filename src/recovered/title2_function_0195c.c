/* SF3 retail BIN/TITLE2.OVL +0x195C and +0x1BAC, linked as one 688-byte .text.
 * Neither routine has an SF1/SF2 source; both are written from the retail
 * disassembly. Title2Function_0195C is named by file offset; iKillCursor
 * keeps the name the existing TITLE2 rows already link at 0x801524FC.
 * Title2Function_0195C steps selection rectangle `index` toward its target
 * (snapping once within one step) and writes the four packed corner words.
 * iKillCursor clears that rectangle, retargets it to zero with iSetSelection
 * and steps it once. */
#include "sf2/recovered.h"

typedef struct SfTitleSelRect {
    int16_t c[4];
} SfTitleSelRect;

typedef struct SfTitleSelCorners {
    uint8_t unknown_00[16];
    int32_t xy[4];
} SfTitleSelCorners;

typedef struct SfTitleSelection {
    SfTitleSelRect current[2];
    SfTitleSelRect target[2];
    SfTitleSelRect step[2];
} SfTitleSelection;

extern SfTitleSelection mTitleSelection;
extern SfTitleSelCorners mTitleSelectionCorners[];
extern void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h);

#define SF_ABS(v) ((v) < 0 ? -(v) : (v))

void Title2Function_0195C(int32_t index)
{
    SfTitleSelRect *current = &mTitleSelection.current[index];
    SfTitleSelRect *target = &mTitleSelection.target[index];
    SfTitleSelRect *step = &mTitleSelection.step[index];
    SfTitleSelCorners *corners;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;

    if (SF_ABS(step->c[0]) > SF_ABS(current->c[0] - target->c[0])) {
        current->c[0] = target->c[0];
        step->c[0] = 0;
    } else {
        current->c[0] += step->c[0];
    }
    if (SF_ABS(step->c[1]) > SF_ABS(current->c[1] - target->c[1])) {
        current->c[1] = target->c[1];
        step->c[1] = 0;
    } else {
        current->c[1] += step->c[1];
    }
    if (SF_ABS(step->c[2]) > SF_ABS(current->c[2] - target->c[2])) {
        current->c[2] = target->c[2];
        step->c[2] = 0;
    } else {
        current->c[2] += step->c[2];
    }
    if (SF_ABS(step->c[3]) > SF_ABS(current->c[3] - target->c[3])) {
        current->c[3] = target->c[3];
        step->c[3] = 0;
    } else {
        current->c[3] += step->c[3];
    }
    x = current->c[0] >> 6;
    y = current->c[1] >> 6;
    w = current->c[2] >> 6;
    h = current->c[3] >> 6;
    corners = &mTitleSelectionCorners[index];
    corners->xy[0] = (x & 0xffff) | (y << 16);
    corners->xy[1] = ((x + w) & 0xffff) | (y << 16);
    corners->xy[2] = (x & 0xffff) | ((y + h) << 16);
    corners->xy[3] = ((x + w) & 0xffff) | ((y + h) << 16);
}

void iKillCursor(int32_t index)
{
    int32_t *xy = (int32_t *)&mTitleSelection;
    int32_t *b = &xy[index * 2];
    int32_t *wh = xy + 1;
    int32_t *a = &wh[index * 2];

    *a = 0;
    *b = 0;
    iSetSelection(index, 0, 0, 0, 0);
    Title2Function_0195C(index);
}
