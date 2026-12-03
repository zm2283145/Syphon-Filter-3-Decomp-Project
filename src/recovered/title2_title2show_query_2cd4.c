/* SF3 retail BIN/TITLE2.OVL +0x2CD4. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern void *title2QueryText_8015E91C;
extern void iQuery(void *text, int32_t a, int32_t b, int32_t c);

void Title2ShowQuery_2CD4(void)
{
    iQuery(title2QueryText_8015E91C, 1, 0, 0);
}
