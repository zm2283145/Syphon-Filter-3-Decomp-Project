#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_movement_gobj_basic_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

unsigned char MovementGobjBasicInit(int gobj)
{
    extern unsigned char MovementGobjInit(int, int, int, int, int);
    return MovementGobjInit(gobj, 0, 0, 0, 0);
}
