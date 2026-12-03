#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_particle_glass_vram_setup.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void particleGlassVRamSetup(int x, int y, int w, int h, int clutX, int clutY, int mode)
{
    extern short gtVRamW, gtVRamX, gtVRamY, gtVRamH, gtVRamTP, gtCLUT;
    gtVRamW = w;
    gtVRamX = x;
    gtVRamY = y;
    gtVRamH = h;
    gtVRamTP = GetTPage(1, mode, x, y);
    gtCLUT = (clutY << 6) | ((clutX >> 4) & 0x3f);
}
