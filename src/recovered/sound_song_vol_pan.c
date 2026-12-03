#include "sf3/recovered.h"

void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);

void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t e, uint32_t f)
{
    iSndCalcVolPan(a, b, c, 0, e, f);
}
