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

    if (*(int32_t *)(iface + 5320) == 0)
        return;
    lines = (CursorPoly24 *)(iface + 3276);
    corners = (CursorPoly28 *)(iface + 5196);
    marks = (CursorPoly28 *)(iface + 4972);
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
    *(int32_t *)(iface + 5320) = 0;
    *(int32_t *)(iface + 88) = -1;
}
