#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_egsdisplay_sort_screen_irlight.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iEGSDisplaySortScreenIRLight(int unused, int arg)
{
    struct color4 { unsigned char c[4]; };
    extern struct color4 sf_ir_light_color_8011ed20;
    extern void EGSDisplaySortScreenOverlay(struct color4 *, int, int);
    struct color4 color = sf_ir_light_color_8011ed20;
    EGSDisplaySortScreenOverlay(&color, 1, arg);
}
