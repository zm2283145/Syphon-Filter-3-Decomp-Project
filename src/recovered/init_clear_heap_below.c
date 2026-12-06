#include "sf2/recovered.h"

/* ClearHeapBelow (SF2 SYPHON.MAP order name; INIT +0x4654, 104 bytes): zero-fills the words below `top`, leaving
 * EGSMemAvail()/4 - 2 words minus the INIT overlay's size in words minus 120000 words untouched.
 * sf3_init_overlay_size (guessed name) is a linker-defined constant, 0x00011DB0 = the size of BIN/INIT.OVL; it is
 * declared in the row's absolute_symbols with its evidence. Written by match-ovl (round 4, r4/h2.c). */
extern uint8_t sf3_init_overlay_size[];

void ClearHeapBelow(int32_t *top)
{
    int32_t *p = top - 1;
    int32_t i, n;

    n = ((int32_t)EGSMemAvail() >> 2) - 2;
    n -= (uint32_t)sf3_init_overlay_size >> 2;
    n -= 120000;
    for (i = 0; i < n; i++)
        *p-- = 0;
}