/* SF3 retail BIN/INIT.OVL +0x8478: NIGHTVISIONObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void NIGHTVISIONObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNightVisionGobjID;
    gNightVisionGobjID = id;
    gobj[0x27] = 0;
    gobj[0x24] &= 0xFD;
}
