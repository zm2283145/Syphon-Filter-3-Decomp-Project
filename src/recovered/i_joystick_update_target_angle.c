#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } Vec;

extern void func_8002FCD0(void *a, void *b);
extern void func_8002FD4C(void *a, void *b);
extern void func_8005584C(uint8_t *js, Vec *ang);
extern void func_800558BC(uint8_t *js, Vec *ang);


void iJoystickUpdateTargetAngle(uint8_t *obj, Vec *delta, uint8_t force)
{
    uint8_t *p = *(uint8_t **)(obj + 0x20);
    uint8_t *js = *(uint8_t **)(p + 0xF4);
    uint8_t *cam = *(uint8_t **)(p + 0xF8);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    Vec ang;
    Vec scale;
    Vec cur;
    int32_t diff;
    int32_t mode;

    cur = *(Vec *)(*(uint8_t **)(obj + 0xC) + 0x80);
    if (*(int32_t *)(js + 0x234) != 0 || *(int32_t *)(js + 0x238) != 0 || *(int32_t *)(js + 0x23C) != 0)
        ang = *(Vec *)(js + 0x224);
    else
        ang = cur;

    mode = *(int32_t *)(js + 0x24C);
    if (mode == 1) {
        if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
            ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        else
            ang = *(Vec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
    } else if ((uint32_t)(mode - 2) < 2) {
        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 0;
        *(Vec *)(cam + 0xB0) = *delta;
        *(Vec *)(cam + 0xC4) = scale;
        *(uint8_t *)(cam + 0xD4) = 1;
        func_8002FD4C(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        if (*(int32_t *)(js + 0x24C) == 3) {
            if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
                ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
            else
                ang = *(Vec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        } else {
            ang = cur;
        }
    } else if ((uint32_t)(mode - 4) < 2) {
        int32_t sub = *(int32_t *)(js + 0x248);
        if (sub == 1) {
            if ((*(uint8_t *)(js + 0x211) != sub
                 || (uint32_t)(*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) - 1) >= 2
                 || *(uint8_t *)(cam + 0x129A) != 0)
                && !(*(int32_t *)(js + 0x18) & 4)
                && ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) >= 2
                    || (*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 1
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 2
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 9))) {
                ang = *(Vec *)(*(uint8_t **)(obj + 0xC) + 0x80);
                if (*(uint32_t *)(js + 0x1EC) >= 2) {
                    ang.vy += 0x800;
                    wrap(&ang.vy);
                }
            } else {
                uint8_t *c = *(uint8_t **)(cam + 0xA4);
                if (*(int32_t *)(c + 0x8E0) == 0)
                    ang.vx = *(int32_t *)(c + 0x918);
                else
                    ang = *(Vec *)(c + 0x918);
            }
        } else if (sub == 3) {
            uint8_t *c = *(uint8_t **)(cam + 0xA4);
            if (*(int32_t *)(c + 0x8E0) == 0)
                ang.vx = *(int32_t *)(c + 0x918);
            else
                ang = *(Vec *)(c + 0x918);
        }
        ang.vx += delta->vx;
        wrap(&ang.vx);
        ang.vy += delta->vy;
        wrap(&ang.vy);
        ang.vz += delta->vz;
        wrap(&ang.vz);
        if (*(int32_t *)(js + 0x18) & 4) {
            diff = *(int16_t *)(js + 0x2DC) - ang.vy;
            wrap(&diff);
            if (*(uint8_t *)(js + 0x211) != 1 && diff != 0) {
                int32_t a, b;
                a = diff;
                if (a > 0)
                    a = 1;
                else
                    a >>= 31;
                b = delta->vy;
                if (b > 0)
                    b = 1;
                else
                    b >>= 31;
                if (a == b)
                    goto done;
            }
            *(int32_t *)(js + 0x18) &= ~4;
        done:;
        }
        if (*(int32_t *)(js + 0x24C) == 5) {
            scale.vx = 1;
            scale.vy = 1;
            scale.vz = 0;
            *(Vec *)(cam + 0xB0) = ang;
            *(Vec *)(cam + 0xC4) = scale;
            *(uint8_t *)(cam + 0xD4) = 1;
            func_8002FCD0(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        }
    }
    if (*(int32_t *)(js + 0x24C) != *(int32_t *)(js + 0x248))
        force = 1;
    if (!force)
        func_800558BC(js, &ang);
    else
        func_8005584C(js, &ang);
}
