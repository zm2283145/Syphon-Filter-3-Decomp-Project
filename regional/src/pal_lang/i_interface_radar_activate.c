/* Localized PAL version of src/recovered/i_interface_radar_activate.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_radar_activate.c with SF3 field offsets/constants (740->744, 2280->2284, 2316->2320, 2348->2352, 2564->2568, 2536->2540, 2380->2384); names from the SF2 SYPHON.MAP. */

void iInterfaceRadarActivate(uint8_t *radar)
{
    struct radar_polys { char pad[1676]; char poly[5][24]; };
    uint8_t *display = *(uint8_t **)(radar + 28);
    struct radar_polys *polys = (struct radar_polys *)(radar + (744 + PAL_HUD_SHIFT));
    int i;
    EGSDisplayAddPoly(display, radar + (2284 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2320 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2352 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2568 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2540 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2384 + PAL_HUD_SHIFT));
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly(display, (uint8_t *)polys->poly[i]);
}
