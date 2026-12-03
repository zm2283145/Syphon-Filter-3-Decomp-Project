/* SF3 retail BIN/TITLE2.OVL +0x2D04. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E920;
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

void Title2ShowQuery_2D04(void)
{
    iQuery(title2QueryText_8015E920, 1, 0, 0);
}
