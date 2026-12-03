/* SF3 retail BIN/INIT.OVL +0x8494: NIGHTVISIONSTRINGSObjInit. Ported from the SF2 recovered
 * src/recovered/overlay_init.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void NIGHTVISIONSTRINGSObjInit(uint8_t *gobj, int16_t id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    gNPCNightVisionStringsGobjID = id;
    gobj[0x27] = 0;
}
