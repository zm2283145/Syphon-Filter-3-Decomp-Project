/* Localized PAL version of src/recovered/i_delete_target_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDeleteTargetCursor: SF2 prototype SYPHON.MAP name. Removes the target cursor primitives (and the
 * doodads) from the display when the cursor is up. Group layout/names are guesses. */
typedef struct { int32_t active; uint8_t rest[20]; } CursorPoly24;
typedef struct { int32_t active; uint8_t rest[24]; } CursorPoly28;

extern void iDeleteDoodads(uint8_t *iface);

void iDeleteTargetCursor(uint8_t *iface)
{
    CursorPoly24 *lines;
    CursorPoly28 *corners;
    CursorPoly28 *marks;
    SfAddress camera;
    int i;

    if (*(int32_t *)(iface + (5320 + PAL_HUD_SHIFT)) == 0)
        return;
    lines = (CursorPoly24 *)(iface + (3276 + PAL_HUD_SHIFT));
    corners = (CursorPoly28 *)(iface + (5196 + PAL_HUD_SHIFT));
    marks = (CursorPoly28 *)(iface + (4972 + PAL_HUD_SHIFT));
    camera = **(SfAddress **)(*(uint8_t **)(iface + 32) + 248);
    for (i = 0; i < 36; i++, lines++) {
        if (lines->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)lines);
    }
    for (i = 0; i < 4; i++, corners++) {
        if (corners->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)corners);
    }
    for (i = 0; i < 8; i++, marks++) {
        if (marks->active)
            EGSDisplayDeletePoly(camera, (uint8_t *)marks);
    }
    iDeleteDoodads(iface);
    *(int32_t *)(iface + (5320 + PAL_HUD_SHIFT)) = 0;
    *(int32_t *)(iface + 88) = -1;
}
