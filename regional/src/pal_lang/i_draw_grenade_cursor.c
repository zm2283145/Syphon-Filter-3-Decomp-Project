/* Localized PAL version of src/recovered/i_draw_grenade_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawGrenadeCursor: SYPHON.MAP name (SF2 claude/sf2-match-main 7458bee twin, sf2_claude_main_r26.c, opcode shape
 * identical; SF3 shifts: camera pointer at view +0xF8 (SF2 +0xE0), cursor polys at iface +4972 (SF2 +4968); claude
 * match-main round 10). Draws the grenade landing cursor: projects the target point, sizes the four marker polys from
 * the screen depth (size clamped at 0) with a random green flicker, copies the previous frame's marker geometry into
 * the trail polys (+112), then places the eight rim points of a ring spun by gSystemTick (two per poly, 512 apart)
 * around the target in the plane normal to the throw direction; off screen it parks all twelve polys at (1024,1024). */
void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, int32_t *dir, int32_t unused, int32_t size)
{
    typedef struct { int32_t x, y, z, pad; } SfGcVec;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1, xy2; } SfGcPoly;
    extern SfGcVec D_8010D2B0;
    extern SfGcVec D_8010D2C0;
    extern uint32_t sfGcTick __asm__("gSystemTick");
    extern void sfSetupW2S(int32_t *m) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfW2S(int32_t *in, SfGcVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfOuter12(int32_t *a, SfGcVec *b, SfGcVec *out) __asm__("OuterProduct12");
    uint8_t *p = iface + (4972 + PAL_HUD_SHIFT);
    uint8_t *q;
    SfGcVec pt;
    SfGcVec u;
    SfGcVec v;
    int32_t c;
    int32_t i;
    int32_t a;
    int32_t r;
    uint32_t xy;

    sfSetupW2S(**(int32_t ***)(*(uint8_t **)(iface + 32) + 248));
    sfW2S(pos, &pt);
    if (pt.z > 0) {
        size = (pt.z >> 3) + size - 18;
        size = size < 0 ? 0 : size;
        r = rand() & 31;
        xy = (uint16_t)pt.x | (-pt.y << 16);
        for (i = 0; i < 4; i++) {
            q = p + i * 28;
            {
            uint32_t a0 = *(uint32_t *)(q + 16);
            uint32_t a1 = *(uint32_t *)(q + 20);
            uint32_t a2 = *(uint32_t *)(q + 24);
            uint16_t a3 = *(uint16_t *)(q + 4);

            *(uint32_t *)(q + 16) = xy;
            *(uint32_t *)(q + 12) = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x20000000;
            *(uint16_t *)(q + 4) = size;
            *(uint32_t *)(q + 128) = a0;
            *(uint32_t *)(q + 132) = a1;
            *(uint32_t *)(q + 136) = a2;
            *(uint16_t *)(q + 116) = a3;
            }
        }
        if (__builtin_abs(dir[0]) >= 2909)
            sfOuter12(dir, &D_8010D2B0, &u);
        else
            sfOuter12(dir, &D_8010D2C0, &u);
        sfOuter12(dir, &u, &v);
        u.x = EGSMathFIXMul(u.x, 64);
        u.y = EGSMathFIXMul(u.y, 64);
        u.z = EGSMathFIXMul(u.z, 64);
        v.x = EGSMathFIXMul(v.x, 64);
        v.y = EGSMathFIXMul(v.y, 64);
        v.z = EGSMathFIXMul(v.z, 64);
        a = (sfGcTick << 6) & 0xfff;
        for (i = 0; i < 4; i++) {
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy1 = (uint16_t)pt.x | (-pt.y << 16);
            size = rsin(a);
            c = rcos(a);
            pt.x = pos[0] + (size * u.x + c * v.x) / 4096;
            pt.y = pos[1] + (size * u.y + c * v.y) / 4096;
            pt.z = pos[2] + (size * u.z + c * v.z) / 4096;
            sfW2S(&pt.x, &pt);
            a += 512;
            ((SfGcPoly *)p)[i].xy2 = (uint16_t)pt.x | (-pt.y << 16);
        }
    } else {
        for (i = 0; i < 12; i++) {
            q = p + i * 28;
            *(uint32_t *)(q + 24) = 0x04000400;
            *(uint32_t *)(q + 20) = 0x04000400;
            *(uint32_t *)(q + 16) = 0x04000400;
        }
    }
}
