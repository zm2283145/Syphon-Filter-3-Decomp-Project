/* SortDamage: name by position from the SF2 prototype SYPHON.MAP (follows gSortInfo). Sorts every active damage decal
 * of gDamagePolys (60 records of 56 bytes: four SVECTOR corners, active word at +32, four uv words at +40) into the
 * ordering table of display buffer 'buffer', using the current camera's 0x10 flag to pick the decal colour. */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
typedef struct { int16_t v[4][4]; int32_t active; int32_t pad; uint32_t uv[4]; } DamagePoly; /* 56 bytes */
typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera; /* 480 bytes */
extern DamagePoly gDamagePolys[60];
extern GsOT gOtbl[];
extern EGSCamera gCameraArray[];
extern uint16_t gCurrentCamera;
extern void EGSDisplaySortDamage(void *poly, int flag, uint32_t *ot, uint32_t *uv);

void SortDamage(int buffer)
{
    DamagePoly *d;
    int i;

    for (i = 0; i < 60; i++) {
        d = &gDamagePolys[i];
        if (d->active)
            EGSDisplaySortDamage(d, gCameraArray[gCurrentCamera].flags & 0x10, gOtbl[buffer].org, d->uv);
    }
}
