#include "sf3/recovered.h"

/* SHReq: SYPHON.MAP name by position (SF2 prototype 0x8009E014, between TerrainUpdateActivation and GSActivateGameObject); gSHArray/gSHCount are the SYPHON.MAP global names. Records a sector-hold request for a game object: unless the request is a release (hold 0) for a gobj whose flag byte +0x27 bit 0 is set, updates the hold byte of an existing gSHArray entry for the id or appends a new {id, hold} entry. */

typedef struct SfSHEntry {
    int16_t id_00;
    uint8_t hold_02;
    uint8_t pad_03;
} SfSHEntry;

extern int32_t gSHCount;
extern SfSHEntry gSHArray[];
void SHReq(int32_t id, uint8_t hold)
{
    extern uint8_t **gGobjArray_far[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_far[0][id];
    int32_t unused[1];
    int32_t i;
    SfSHEntry *list;
    SfSHEntry *e;

    if (hold == 0 && (gobj[39] & 1))
        return;
    list = gSHArray;
    for (i = 0; i < gSHCount; i++) {
        if (list[i].id_00 == id) {
            list[i].hold_02 = hold;
            return;
        }
    }
    e = &gSHArray[gSHCount++];
    e->id_00 = id;
    e->hold_02 = hold;
}
