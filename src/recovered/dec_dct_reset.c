#include "sf3/recovered.h"

extern void ResetCallback(void);
extern void MovieCallee_014F0(int32_t mode);

/* SF3 MOVIE +0x13F0, after MovieClose's NOP alignment word. The SF2 MAP places
 * the 52-byte DecDCTReset directly before DecDCTBufSize, as here. Mode 0 also
 * resets the callback system before the decoder reset at MOVIE +0x14F0. */
void DecDCTReset(int32_t mode)
{
    if (mode == 0) {
        ResetCallback();
    }
    MovieCallee_014F0(mode);
}
