#include "sf3/recovered.h"

/* SF3 MAIN 0x80038BD4. Own SF3 C reconstruction (draft from claude/sf3-main-a round work, finished with one register hint).
 * iGameCameraScriptedCamGetPathFromGobj: SF2 prototype SYPHON.MAP name (SF2 0x800378BC, 372 bytes in both games). Copies the path
 * of the script object 'gobj' into 'out' (8-byte points, *count set): a plain path is a count plus a point table
 * (point flag -1); a linked path (linked != 0) is walked as 12-byte nodes (x, y, z, flags & 15, next index at +8,
 * -1 ends). */
typedef struct { int16_t x, y, z, flags; } SfPathPoint;
typedef struct { int16_t x, y, z; uint16_t flags; int8_t next; uint8_t pad[3]; } SfPathNode;
typedef struct { int32_t count; SfPathPoint *points; } SfPathInfo;
extern void LevelGetPathInfo(int16_t id, int32_t which, void *out);

void iGameCameraScriptedCamGetPathFromGobj(int16_t *gobj, uint8_t linked, SfPathPoint *out, int32_t *count, int32_t which)
{
    void *path;
    int32_t i;

    LevelGetPathInfo(gobj[1], which, &path);
    if (!linked) {
        *count = ((SfPathInfo *)path)->count;
        for (i = 0; i < *count; i++) {
            out[i].x = ((SfPathInfo *)path)->points[i].x;
            out[i].y = ((SfPathInfo *)path)->points[i].y;
            out[i].z = ((SfPathInfo *)path)->points[i].z;
            out[i].flags = -1;
        }
    } else {
        SfPathNode *node;
        /* Register hint (SF1-derived technique): retail keeps the next node index in v1. */
        register int32_t next __asm__("$3") = 0;
        uint8_t *base = (uint8_t *)path;

        *count = 0;
        do {
            node = (SfPathNode *)(next * 12 + (uintptr_t)base);
            out[*count].x = node->x;
            out[*count].y = node->y;
            out[*count].z = node->z;
            out[*count].flags = node->flags & 0xf;
            (*count)++;
            next = node->next;
        } while (next != -1);
    }
}