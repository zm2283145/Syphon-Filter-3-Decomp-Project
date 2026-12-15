/* Localized PAL version of src/recovered/i_delete_doodads.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDeleteDoodads: name from the SF2 prototype SYPHON.MAP (positional after iCreateLines). Removes
 * the interface doodad primitives from the display; the primitive group layout is a guess. */
typedef struct { uint8_t pad[6]; int16_t mode; uint8_t rest[16]; } Doodad24;
typedef struct { uint8_t pad[6]; int16_t mode; uint8_t rest[24]; } Doodad32;
typedef struct { uint8_t pad[6]; int16_t mode; uint8_t rest[20]; } Doodad28;
typedef struct {
    uint8_t pad[108];
    Doodad24 lines[36];
    Doodad32 quads[26];
    Doodad28 tris[8];
    Doodad28 marks[4];
} DoodadSet;

void iDeleteDoodads(uint8_t *iface)
{
    DoodadSet *set = (DoodadSet *)(iface + (3168 + PAL_HUD_SHIFT));
    SfAddress camera = *(SfAddress *)(iface + 28);
    int i;

    for (i = 0; i < 36; i++) {
        Doodad24 *p = &set->lines[i];
        p->mode = 4;
        EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 26; i++) {
        Doodad32 *p = &set->quads[i];
        p->mode = 4;
        EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 8; i++) {
        Doodad28 *p = &set->tris[i];
        p->mode = 4;
        EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 4; i++) {
        Doodad28 *p = &set->marks[i];
        p->mode = 4;
        EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
}
