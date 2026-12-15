/* Localized PAL version of src/recovered/interface_update_pointers.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"

/* SF3 retail 0x8005B638, 1336 bytes. Adapted from the SF2 round-40
 * pointer updater, using SF3 interface offsets and its level-direction switch.
 * The facing vector positions three packed XY pointers. A transformed level
 * direction then places the three arrow primitives. Names follow the SF2 MAP.
 * Record fields describe accessed offsets. The SF2 register hint is removed.
 * The existing divide expansion retains native divide exception checks. */

typedef struct SfUpVec {
    int32_t x, y, z, pad;
} SfUpVec;

typedef struct SfUpIfc {
    uint8_t pad0[(0x8fc + PAL_HUD_SHIFT)];
    int32_t p0;
    int32_t pad1;
    int32_t p1;
} SfUpIfc;

void iInterfaceUpdatePointers(uint8_t *iface, uint8_t *mat)
{
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    extern uint16_t gSysInfo;
    extern int abs(int);
    SfUpVec v;
    SfUpVec *vp;
    int16_t *src;
    int32_t sx;
    int32_t sz;
    int32_t a;
    int32_t b;
    int32_t c;
    int32_t e;
    uint8_t *p;
    int32_t x0;
    int32_t y0;
    int32_t angA;
    int32_t angB;
    int32_t i;
    int32_t dx;
    int32_t dy;
    int32_t px;
    int32_t base;
    int32_t py;

    src = *(int16_t **)(*(uint8_t **)(**(uint8_t ***)(iface + 0x20) + 8) + 0xc);
    vp = &v;
    v.x = src[2];
    v.y = src[5];
    v.z = src[8];
    v.y = 0;
    GTEMath_VectorNormal((uint32_t *)vp, (uint32_t *)vp);
    ApplyMatrixLV(mat, (uint32_t *)vp, (uint32_t *)vp);
    sx = v.x < 0 ? -1 : 1;
    sz = v.z < 0 ? -1 : 1;
    a = (v.x * 24 / 4096 - sx) / 8;
    b = (-v.z * 20 / 4096 - sz) / 8;
    c = (v.x * 20 / 4096 - sx) / 6;
    e = (-v.z * 24 / 4096 - sz) / 6;
    base = *(int32_t *)(iface + (0x2e8 + PAL_HUD_SHIFT));
    {
        ((SfUpIfc *)iface)->p0 = XYAdd(base, (uint16_t)a | ((uint16_t)b << 16));
        ((SfUpIfc *)iface)->p1 = XYAdd(base, (uint16_t)(e - a) | ((uint16_t)(-c - b) << 16));
        *(int32_t *)(iface + (0x90c + PAL_HUD_SHIFT)) = XYAdd(base, (uint16_t)(-e - a) | ((uint16_t)(c - b) << 16));
    }
    switch ((int16_t)(gSysInfo - 6)) {
    default:
        v.x = v.y = 0;
        v.z = 0x1000;
        break;
    case 5:
        v.x = v.y = 0;
        v.z = -0x1000;
        break;
    case 0:
    case 4:
    case 6:
    case 7:
        v.x = -0x1000;
        v.y = v.z = 0;
        break;
    }
    ApplyMatrixLV(mat, (uint32_t *)&v, (uint32_t *)&v);
    p = iface + (0x2e8 + PAL_HUD_SHIFT);
    x0 = *(int16_t *)(iface + (0x2e8 + PAL_HUD_SHIFT));
    y0 = *(int16_t *)(iface + (0x2ea + PAL_HUD_SHIFT));
    {
        int32_t ang = ratan2(v.z, v.x);
        angA = ang + 0x71;
        angB = ang - 0x71;
    }
    dx = v.x;
    dy = -v.z;
    for (i = 0; i < 3; i++) {
        if (abs(dx) > abs(dy)) {
            dy = dy * 20;
            if (dx > 0) {
                dy = dy / dx;
                dx = 24;
            } else {
                dy = dy / -dx;
                dx = -24;
            }
        } else {
            dx = dx * 24;
            if (dy > 0) {
                dx = dx / dy;
                dy = 20;
            } else {
                dx = dx / -dy;
                dy = -20;
            }
        }
        switch (i) {
        case 0:
            px = x0 + dx;
            *(int32_t *)(p + 0x714) = (uint16_t)px | ((uint16_t)(y0 + dy) << 16);
            py = y0 + dy;
            {
                int32_t tx = v.x * 9 / 4096;
                int32_t tz = v.z * 7 / 4096;
                *(int32_t *)(p + 0x71c) = *(int32_t *)(p + 0x730) = (uint16_t)(px + tx) | ((uint16_t)(py - tz) << 16);
            }
            dx = rcos(angA);
            dy = -rsin(angA);
            break;
        case 1:
            *(int32_t *)(p + 0x738) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            dx = rcos(angB);
            dy = -rsin(angB);
            break;
        case 2:
            *(int32_t *)(p + 0x740) = (uint16_t)(x0 + dx) | ((uint16_t)(y0 + dy) << 16);
            break;
        }
    }
}
