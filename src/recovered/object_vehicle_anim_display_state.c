#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_vehicle_anim_display_state.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectVehicleAnimDisplayState(char *object, int show)
{
    extern int ObjectVehiclePartsCheck();
    extern void ObjectForceAnimDisplayState();
    extern void ObjectHierarchialPartsProcessing(char *, int, void *, void *);
    ObjectHierarchialPartsProcessing(object, show, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
    if (show)
        *(*(unsigned char **)(object + 8) + 8) &= ~8;
    else
        *(*(unsigned char **)(object + 8) + 8) |= 8;
}
