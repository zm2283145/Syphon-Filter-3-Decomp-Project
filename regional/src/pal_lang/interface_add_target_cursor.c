/* Localized PAL version of src/recovered/interface_add_target_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>

/* iAddTargetCursor: SF2 prototype SYPHON.MAP name (SF3 0x8005BB70 follows iInterfaceUpdatePointers
 * where SF2 has iAddTargetCursor, same 716-byte size). Builds the target cursor primitives of the
 * interface for cursor type 1..4 (line sets via iCreateLines, Gouraud lines or flat triangles added
 * to the current OT) unless a cursor already exists; records the type and returns 1, 0 when one is
 * already present. Field names are guesses. */
typedef struct {
    int32_t tag;
    uint8_t pad4[2];
    int16_t active;
    uint8_t pad8[7];
    uint8_t code;
    uint8_t pad16[12];
} Prim28;

extern void iCreateLines(uint8_t *lines, int count, int color, int flag, void *ot);
extern void EGSDisplayBuildLineG(Prim28 *p, int a, int b, int c, int d);
extern void EGSDisplayBuildPoly3F(Prim28 *p, int a, int b, int c, int d);
extern void EGSDisplayAddPoly(void *ot, Prim28 *p);

int iAddTargetCursor(uint8_t *iface, int type)
{
    void *ot = **(void ***)(*(uint8_t **)(iface + 32) + 248);
    uint8_t *tc;
    Prim28 *q;
    int i;

    *(int32_t *)(iface + 88) = -1;
    tc = iface + (3276 + PAL_HUD_SHIFT);
    if (*(int32_t *)tc == 0) {
    switch (type) {
    case 0:
        break;
    case 1:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 8, 0x1EC01E, 0, ot);
        iCreateLines(tc + 480, 8, 0x19A019, 0, ot);
        iCreateLines(tc + 672, 8, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 2:
        iCreateLines(tc, 12, 0, 0, ot);
        iCreateLines(tc + 288, 6, 0x1EC01E, 0, ot);
        iCreateLines(tc + 432, 6, 0x19A019, 0, ot);
        iCreateLines(tc + 576, 6, 0x148014, 0, ot);
        *(int16_t *)(tc + 6) = 1;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            EGSDisplayBuildLineG((Prim28 *)(iface + (5196 + PAL_HUD_SHIFT)) + i, 0, 0x04000400, 0x04000400, 0);
            EGSDisplayAddPoly(ot, (Prim28 *)(iface + (5196 + PAL_HUD_SHIFT)) + i);
            q = (Prim28 *)(iface + (5196 + PAL_HUD_SHIFT)) + i;
            if (i == 0)
                q->active = 1;
        }
        iCreateLines(tc, 12, 0, 1, ot);
        for (i = 0; i < 3; i++)
            *(int16_t *)(tc + i * 96 + 6) = 1;
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            q = (Prim28 *)(iface + (4972 + PAL_HUD_SHIFT)) + i;
            EGSDisplayBuildPoly3F(q, 17920, 0x04000400, 0x04000400, 0x04000400);
            q->code |= 2;
            q->active = 1;
            if (q->tag == 0)
                EGSDisplayAddPoly(ot, q);
        }
        iCreateLines(tc, 36, 0x40FF40, 1, ot);
        for (i = 0; i < 36; i++)
            *(int16_t *)(tc + i * 24 + 6) = 0;
        break;
    }
    *(int32_t *)(iface + (5320 + PAL_HUD_SHIFT)) = type;
    return 1;
    }
    return 0;
}
