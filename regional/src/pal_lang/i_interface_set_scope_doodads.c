/* Localized PAL version of src/recovered/i_interface_set_scope_doodads.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iInterfaceSetScopeDoodads: SF2 SYPHON.MAP name (same SF3 position). Ported from SF2 main-a with the SF3 offsets (+248 camera, doodad words +4). Places the three sniper-scope zoom ticks on an arc inside the client
 * region: the arc angle follows the camera's current zoom between its two move values. */
void iInterfaceSetScopeDoodads(uint8_t *iface, int zoom)
{
    extern void CameraGetMoveValue(uint8_t *a, uint8_t *b, int c, uint8_t *out);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 32) + 32) + 248);
    uint8_t *mv;
    int w;
    int h;
    int angle = -398;
    int rx;
    int ry;
    int lo;
    int hi;
    int s;
    int c;
    int t;
    int rx2;
    int ry2;

    w = *(int *)(iface + 20) - *(int *)(iface + 12);
    if (w < 240) {
        rx = w / 2;
    } else {
        rx = 120;
    }
    h = *(int *)(iface + 24) - *(int *)(iface + 16);
    if (h < 180) {
        ry = h / 2;
    } else {
        ry = 90;
    }
    CameraGetMoveValue(*(uint8_t **)(cam + 164) + 156, *(uint8_t **)(cam + 164) + 188, *(int *)(*(uint8_t **)(cam + 164) + 4), cam + 168);
    mv = *(uint8_t **)(cam + 164);
    lo = *(int *)(cam + 176);
    CameraGetMoveValue(mv + 172, mv + 204, *(int *)(mv + 4), cam + 168);
    hi = *(int *)(cam + 176);
    angle = angle * (hi - zoom) / (hi - lo);

    t = angle - 170;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + (4988 + PAL_HUD_SHIFT)) = (uint16_t)((rx - 5) * c / 4096) | ((ry - 4) * s / 4096) << 16;
    t = angle - 181;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + (4992 + PAL_HUD_SHIFT)) = (uint16_t)((rx2 = rx - 10) * c / 4096) | ((ry2 = ry - 9) * s / 4096) << 16;
    t = angle - 159;
    s = rsin(t);
    c = rcos(t);
    *(int *)(iface + (4996 + PAL_HUD_SHIFT)) = (uint16_t)(rx2 * c / 4096) | (ry2 * s / 4096) << 16;
}
