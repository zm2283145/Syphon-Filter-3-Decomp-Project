/* SF3 unit: interface_add_target_cursor | iAddTargetCursor */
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

/* SF3 unit: i_delete_target_cursor | iDeleteTargetCursor */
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

/* SF3 unit: i_draw_target_cursor | iDrawTargetCursor */
/* Localized PAL version of src/recovered/i_draw_target_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawTargetCursor: SYPHON.MAP name (SF2 claude/sf2-match-main 8531ddb twin, sf2_claude_main_r28.c, opcode shape
 * identical; SF3 shifts: cursor prims at iface +3276 (SF2 +3272), lock value +88 (SF2 +84), camera pointer +0xF8 (SF2
 * +0xE0); claude match-main round 10). Draws the target-lock cursor: shifts the cursor trail lines (prims 35..20 take
 * prims[i-8] xy pair with z + 4; prims 20..12 likewise when trailing, else parked at (1024,1024)), then for an on-
 * screen target with a valid lock value (+88) sizes the reticle from the camera's +4 halfword * 60 / depth (at least
 * 4) scaled by the lock value, writes the twelve LINE_F2 segments of the cross, the inner bars and the corner brackets
 * around the screen point, and gives each a random green colour (code 0x40, flag bit 2 set) and depth (depth >> 3) -
 * 10 (at least 1); off screen all twelve are parked at (1024,1024). Fresh C from the disassembly. Keys: the screen xy
 * pack is (uint16)x | ((uint16)y << 16) so plain coordinates load as lhu; one working variable is reused for the
 * successive sizes (division result, scaled size, half-size product) with the clamp and the previous size kept in
 * their own variables, which gives retail's copies; the depth clamp is a self-assignment ternary. */
void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int32_t trail)
{
    typedef struct SfTcPrim { uint32_t tag; uint16_t z; uint8_t pad06[6]; uint32_t col; uint32_t xy0, xy1; } SfTcPrim;
#define XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
    SfTcPrim *prims = (SfTcPrim *)(iface + (3276 + PAL_HUD_SHIFT));
    int32_t i;
    int32_t s;
    int32_t m;
    int32_t t;
    int32_t h;
    int32_t w;
    int32_t k;
    int32_t size;
    int32_t r;

    for (i = 35; i >= 20; i--) {
        prims[i].xy0 = prims[i - 8].xy0;
        prims[i].xy1 = prims[i - 8].xy1;
        prims[i].z = prims[i - 8].z + 4;
    }
    if (trail) {
        for (i = 20; i >= 12; i--) {
            prims[i].xy0 = prims[i - 8].xy0;
            prims[i].xy1 = prims[i - 8].xy1;
            prims[i].z = prims[i - 8].z + 4;
        }
    } else {
        for (i = 20; i >= 12; i--) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
    if (pos[2] > 0 && (k = *(int32_t *)(iface + 88)) >= 0) {
        s = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 248) + 4) * 60 / pos[2];
        m = s;
        if (m < 4)
            m = 4;
        s = m * k / 4;
        h = s / 2;
        t = s;
        s = s * k / 4;
        prims[0].xy0 = XY(pos[0] - s * 2, pos[1]);
        prims[0].xy1 = XY(pos[0] - s, pos[1]);
        prims[1].xy0 = XY(pos[0] + s, pos[1]);
        prims[1].xy1 = XY(pos[0] + s * 2, pos[1]);
        prims[2].xy0 = XY(pos[0], pos[1] - t);
        prims[2].xy1 = XY(pos[0], pos[1] - h);
        prims[3].xy0 = XY(pos[0], pos[1] + h);
        prims[3].xy1 = XY(pos[0], pos[1] + t);
        w = s / 3;
        prims[4].xy0 = XY(pos[0] - w, pos[1] - h);
        prims[4].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[5].xy0 = XY(pos[0] - w, pos[1] + h);
        prims[5].xy1 = XY(pos[0] + w, pos[1] + h);
        w = s - w;
        prims[6].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[6].xy1 = XY(pos[0] - s, pos[1] + h);
        prims[7].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[7].xy1 = XY(pos[0] + s, pos[1] + h);
        prims[8].xy0 = XY(pos[0] - s, pos[1] - h);
        prims[8].xy1 = XY(pos[0] - w, pos[1] - h);
        prims[9].xy0 = XY(pos[0] - s, pos[1] + h);
        prims[9].xy1 = XY(pos[0] - w, pos[1] + h);
        prims[10].xy0 = XY(pos[0] + s, pos[1] - h);
        prims[10].xy1 = XY(pos[0] + w, pos[1] - h);
        prims[11].xy0 = XY(pos[0] + s, pos[1] + h);
        prims[11].xy1 = XY(pos[0] + w, pos[1] + h);
        size = (pos[2] >> 3) - 10;
        size = size <= 0 ? 1 : size;
        for (i = 0; i < 12; i++) {
            r = rand() & 31;
            prims[i].col = ((r + 16) << 16) | ((r | 0xE0) << 8) | (r + 16) | 0x40000000;
            prims[i].z = size;
            ((uint8_t *)&prims[i].col)[3] |= 2;
        }
    } else {
        for (i = 0; i < 12; i++) {
            prims[i].xy1 = 0x04000400;
            prims[i].xy0 = 0x04000400;
        }
    }
#undef XY
}

/* SF3 unit: i_draw_sniper_cursor | iDrawSniperCursor */
/* Localized PAL version of src/recovered/i_draw_sniper_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

void iDrawSniperCursor(uint8_t *interface, int32_t *position,
                       int32_t locked, int32_t depthBias)
{
    typedef struct {
        uint32_t next;
        uint16_t depth;
        uint8_t pad[6];
        uint32_t color, first, last;
    } CursorLine;
    extern int32_t cursorRand(void) __asm__("rand");
    register uint8_t *view __asm__("$11") = interface;
    register volatile int32_t *point __asm__("$5") = position;
    register CursorLine *lines __asm__("$9");
    register CursorLine *copy __asm__("$8");
    register int32_t i __asm__("$16");
    register int32_t zoom __asm__("$10");
    const uint32_t hidden = 0x04000400;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define WRITE_H(line, vertex, op, offset) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = ((volatile uint16_t *)point)[2]; \
    __asm__ ("" : "=r"(x_), "=r"(y_) : "0"(x_), "1"(y_)); \
    lines[line].vertex = ((uint16_t)(x_ op (offset))) | (y_ << 16); \
} while (0)
#define WRITE_V(line, vertex, op, offset, rx, ry) do { \
    register uint32_t y_ __asm__(ry) = point[1]; \
    register uint32_t x_ __asm__(rx) = ((volatile uint16_t *)point)[0]; \
    __asm__ ("" : "=r"(y_), "=r"(x_) : "0"(y_), "1"(x_)); \
    lines[line].vertex = x_ | ((y_ op (offset)) << 16); \
} while (0)
#define WRITE_CORNER(line, vertex, xop, h, yop, v) do { \
    register uint32_t x_ __asm__("$2") = point[0]; \
    register uint32_t y_ __asm__("$3") = point[1]; \
    BIND(x_); BIND(y_); \
    lines[line].vertex = (uint16_t)(x_ xop (h)) | ((y_ yop (v)) << 16); \
} while (0)
    BIND(view);
    lines = (CursorLine *)(view + (0xccc + PAL_HUD_SHIFT));
    BIND(lines);
    i = 29;
    BIND(i);
    copy = (CursorLine *)(view + (0xf84 + PAL_HUD_SHIFT));
    BIND(copy);
    do {
        register uint32_t first __asm__("$3");
        register uint32_t last __asm__("$4");
        register uint32_t depth __asm__("$2");
        --i;
        first = copy[-6].first;
        depth = copy[-6].depth;
        last = copy[-6].last;
        __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                   : "0"(first), "1"(depth), "2"(last));
        depth += 4;
        BIND(depth);
        copy->first = first;
        copy->last = last;
        copy->depth = depth;
        --copy;
    } while (i >= 18);

    i = 17;
    if (locked) {
        register CursorLine *p __asm__("$6") = lines + 17;
        BIND(p);
        do {
            register uint32_t first __asm__("$3");
            register uint32_t last __asm__("$4");
            register uint32_t depth __asm__("$2");
            --i;
            first = p[-8].first;
            depth = p[-8].depth;
            last = p[-8].last;
            __asm__ ("" : "=r"(first), "=r"(depth), "=r"(last)
                       : "0"(first), "1"(depth), "2"(last));
            depth += 4;
            BIND(depth);
            p->first = first;
            p->last = last;
            p->depth = depth;
            --p;
        } while (i >= 12);
    } else {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4") = hidden;
        BIND(blank);
        p = lines + 17;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            --i;
            --p;
        } while (i >= 12);
    }

    {
        register int32_t height __asm__("$4") = point[2];
        BIND(height);
        if (height <= 0)
            goto hidePrimary;
        zoom = *(int32_t *)(view + 88);
        if (zoom >= 0) {
            uint8_t *state = *(uint8_t **)(view + 32);
            uint8_t *camera = **(uint8_t ***)(state + 248);
            register int32_t projection __asm__("$3") = *(uint16_t *)(camera + 4);
            register int32_t dividend __asm__("$2");
            register int32_t size __asm__("$6");
            register int32_t clamped __asm__("$4");
            register int32_t horizontalProduct __asm__("$2");
            register int32_t needsClamp __asm__("$2");
            register int32_t r __asm__("$8");
            register int32_t doubled __asm__("$6");
            register int32_t verticalProduct __asm__("$4");
            register int32_t fullHeight __asm__("$6");
            register int32_t h __asm__("$10");
            register int32_t hSign __asm__("$11");
            register int32_t hQuarter __asm__("$6");
            register int32_t finalX __asm__("$4");
            register int32_t finalY __asm__("$6");
            register int32_t depth __asm__("$18");
            register CursorLine *colorLine __asm__("$17");
            register uint32_t lineOpcode __asm__("$19");
            BIND(projection);
            dividend = projection * 30;
            BIND(dividend);
            size = dividend / height;
            BIND(size);
            clamped = size;
            BIND(clamped);
            needsClamp = size < 4;
            BIND(needsClamp);
            if (needsClamp)
                clamped = 4;
            horizontalProduct = clamped * zoom;
            BIND(horizontalProduct);
            r = horizontalProduct / 4;
            BIND(r);
            verticalProduct = r * zoom;
            doubled = r * 2;
            if (verticalProduct < 0)
                verticalProduct += 3;
            WRITE_H(0, first, -, doubled);
            WRITE_H(0, last, -, r);
            WRITE_H(1, first, +, r);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = ((volatile uint16_t *)point)[2];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + doubled) | (y << 16);
                BIND(x);
                fullHeight = verticalProduct >> 2;
                clamped = fullHeight + ((uint32_t)verticalProduct >> 31);
                BIND(clamped);
                h = clamped >> 1;
                hSign = clamped >> 31;
                BIND(h);
                BIND(hSign);
                __asm__ ("" : "=r"(r) : "0"(r), "r"(hSign));
                finalX = r;
                BIND(finalX);
                lines[1].last = x;
            }
            WRITE_V(2, first, -, fullHeight, "$2", "$3");
            WRITE_V(2, last, -, h, "$2", "$3");
            WRITE_V(3, first, +, h, "$3", "$2");
            WRITE_V(3, last, +, fullHeight, "$3", "$2");
            WRITE_CORNER(4, first, -, r, -, h);
            WRITE_CORNER(4, last, +, r, -, h);
            WRITE_CORNER(5, first, -, r, +, h);
            WRITE_CORNER(5, last, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x - r) | ((y - h) << 16);
                BIND(x);
                y = h - hSign;
                BIND(y);
                hQuarter = (int32_t)y >> 1;
                BIND(hQuarter);
                lines[6].first = x;
            }
            WRITE_CORNER(6, last, -, r, -, hQuarter);
            WRITE_CORNER(7, first, -, r, +, h);
            WRITE_CORNER(7, last, -, r, +, hQuarter);
            WRITE_CORNER(8, first, +, r, -, h);
            WRITE_CORNER(8, last, +, r, -, hQuarter);
            WRITE_CORNER(9, first, +, r, +, h);
            {
                register uint32_t x __asm__("$2") = point[0];
                register uint32_t y __asm__("$3") = point[1];
                long long product;
                int32_t upper;
                register int32_t high __asm__("$12");
                __asm__ ("" : "=r"(x), "=r"(y) : "0"(x), "1"(y));
                x = (uint16_t)(x + finalX) | ((y + hQuarter) << 16);
                BIND(x);
                lines[9].last = x;
                if (finalX < 0)
                    finalX += 7;
                product = (long long)h * 0x2aaaaaab;
                finalX >>= 3;
                BIND(finalX);
                y = point[1];
                x = ((volatile uint16_t *)point)[0];
                /* The product is in HI:LO; the empty constraint selects its signed upper word. */
                __asm__ ("" : "=h"(upper) : "x"(product));
                high = upper;
                __asm__ ("" : "=r"(high) : "0"(high), "r"(x), "r"(y));
                finalY = high - hSign;
                BIND(finalY);
                lines[10].first = x | ((y - finalY) << 16);
            }
            WRITE_V(10, last, +, finalY, "$3", "$2");
            WRITE_H(11, first, -, finalX);
            WRITE_H(11, last, +, finalX);
            {
                register int32_t sort __asm__("$2") = point[2];
                BIND(sort);
                sort = (sort >> 3) + depthBias;
                BIND(sort);
                depth = sort - 18;
                BIND(depth);
                sort = depth < 0 ? 0 : depth;
                BIND(sort);
                depth = sort;
                BIND(depth);
            }
            __asm__ ("" : "=r"(depth) : "0"(depth));
            i = 0;
            BIND(i);
            lineOpcode = 0x40000000;
            __asm__ ("" : "=r"(lineOpcode) : "0"(lineOpcode), "r"(i));
            colorLine = lines;
            BIND(colorLine);
            do {
                uint32_t bright = cursorRand() & 31;
                uint32_t edge = bright + 16;
                uint32_t color = (edge << 16) | ((bright | 0xe0) << 8) | edge | lineOpcode;
                ++i;
                colorLine->color = color;
                colorLine->depth = depth;
                ++colorLine;
            } while (i < 12);
            return;
        }
    }

hidePrimary:
    {
        register CursorLine *p __asm__("$3");
        register uint32_t blank __asm__("$4");
        i = 0;
        BIND(i);
        blank = hidden;
        __asm__ ("" : "=r"(blank) : "0"(blank), "r"(i));
        p = lines;
        BIND(p);
        do {
            p->last = blank;
            p->first = blank;
            __asm__ ("" : : : "memory");
            ++i;
            ++p;
        } while (i < 12);
    }
#undef WRITE_CORNER
#undef WRITE_V
#undef WRITE_H
#undef BIND
}

/* SF3 unit: i_draw_crossbow_cursor | iDrawCrossbowCursor */
/* Localized PAL version of src/recovered/i_draw_crossbow_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawCrossbowCursor: SYPHON.MAP name (claude WORKLIST candidate; copilot round 9). Sibling of iDrawGrenadeCursor.
 * Ages the eight trail polys at iface +3276 (24-byte flat primitives, newest four copied from the live markers at
 * iface +5196 with halved colour), then, when the projected point is in front of the camera, sizes the four live
 * 28-byte gradient-line markers from the screen depth against the projection distance (clamped 8..12) and scatters
 * them at random angles around the aim point, tinted red (or green when initWord_80121A80 is set); otherwise parks
 * the markers at (1024,1024). sfDcMax is the inlined max helper retail reproduces (quotient copied into the
 * helper's return value before the compare). */

static inline int32_t sfDcMax(int32_t a, int32_t b)
{
    return a > b ? a : b;
}

void iDrawCrossbowCursor(uint8_t *iface, int32_t *scr, int32_t unused, int32_t size)
{
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col; uint32_t xy0, xy1; } SfDcF;
    typedef struct { uint32_t tag; uint16_t size; uint8_t pad[6]; uint32_t col0; uint32_t xy0; uint32_t col1; uint32_t xy1; } SfDcG;
    extern int32_t initWord_80121A80;
    SfDcF *t = (SfDcF *)(iface + (3276 + PAL_HUD_SHIFT));
    SfDcG *p = (SfDcG *)(iface + (5196 + PAL_HUD_SHIFT));
    int32_t i;
    int32_t d;
    int32_t r;
    int32_t a;
    int32_t x;
    int32_t y;
    uint32_t xy;
    int32_t sz;
    uint8_t b;

    for (i = 11; i >= 4; i--) {
        t[i].xy0 = t[i - 4].xy0;
        t[i].xy1 = t[i - 4].xy1;
        t[i].col = ((t[i - 4].col >> 1) & 0x7F7F7F) | 0x40000000;
        t[i].size = t[i - 4].size + 4;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    for (i = 3; i >= 0; i--) {
        t[i].xy0 = p[i].xy0;
        t[i].xy1 = p[i].xy1;
        t[i].size = p[i].size + 4;
        t[i].col = (p[i].col1 & 0xFFFFFF) | 0x40000000;
        ((uint8_t *)&t[i].col)[3] |= 2;
    }
    if (scr[2] > 0 && *(int32_t *)(iface + 88) >= 0) {
        d = *(uint16_t *)(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 248) + 4);
        if (scr[2] <= d)
            r = 12;
        else if (scr[2] >= d * 2)
            r = 8;
        else {
            r = d * 12 / scr[2];
            r = sfDcMax(r, 8);
        }
        sz = (scr[2] >> 3) + size - 18;
        xy = *(uint16_t *)&scr[0] | (*(uint16_t *)&scr[1] << 16);
        sz = sz < 0 ? 0 : sz;
        for (i = 0; i < 4; i++) {
            a = rand() & 0xFFF;
            x = rcos(a) * r / 16384;
            y = rsin(a) * r / 20480;
            p[i].xy0 = xy;
            p[i].xy1 = (uint16_t)(scr[0] + x) | ((scr[1] + y) << 16);
            a = rand() & 31;
            if (initWord_80121A80 == 0) {
                p[i].col0 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0xE0) | 0x50000000;
                p[i].col1 = ((a + 16) << 16) | ((a + 16) << 8) | (uint8_t)(a + 0x80);
            } else {
                b = a + 16;
                p[i].col0 = (b << 16) | (((a + 0xE0) & 0xFF) << 8) | b | 0x50000000;
                p[i].col1 = (b << 16) | (((a + 0x80) & 0xFF) << 8) | b;
            }
            p[i].size = sz;
            ((uint8_t *)&p[i].col0)[3] |= 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            p[i].xy1 = 0x04000400;
            p[i].xy0 = 0x04000400;
        }
    }
}

/* SF3 unit: i_draw_grenade_cursor | iDrawGrenadeCursor */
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

/* SF3 unit: i_draw_grenade_arc | iDrawGrenadeArc */
/* Localized PAL version of src/recovered/i_draw_grenade_arc.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iDrawGrenadeArc: SYPHON.MAP name. Draws the predicted grenade arc as line primitives (24 bytes each, +3276..+4116):
 * steps the 20.12 position from 'origin' by the velocity (gravity 10518 per step, sub-stepped by the frame phase),
 * transforms both ends of each segment to the screen and sets the depth; unused segments are hidden. */
void iDrawGrenadeArc(uint8_t *iface, int32_t *origin, int32_t *target, int32_t *vel)
{
    extern void EGSDisplayTransformWorldToScreen(int32_t *in, int32_t *out);
    uint8_t *prim = iface + (3276 + PAL_HUD_SHIFT);
    int32_t cur[3];
    int32_t pt[3];
    int32_t scr[3];
    int32_t m[3];
    int32_t d[3];
    int32_t phase;
    int32_t z;
    int16_t depth;

    if (origin != 0 && target != 0 && vel != 0) {
        cur[0] = origin[0] << 12;
        cur[1] = origin[1] << 12;
        cur[2] = origin[2] << 12;
        phase = gSystemTick[0] & 3;
        while ((vel[1] > 0 || pt[1] > target[1]) && prim < iface + (4116 + PAL_HUD_SHIFT)) {
            d[0] = vel[0] / 4;
            d[1] = vel[1] / 4;
            d[2] = vel[2] / 4;
            m[0] = d[0] * phase;
            m[1] = d[1] * phase;
            m[2] = d[2] * phase;
            pt[0] = (cur[0] + m[0]) / 4096;
            pt[1] = (cur[1] + m[1]) / 4096;
            pt[2] = (cur[2] + m[2]) / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 16) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = scr[2];
            pt[0] += d[0] / 4096;
            pt[1] += d[1] / 4096;
            pt[2] += d[2] / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 20) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = ((z + scr[2]) / 2 >> 3) - 18;
            depth = z;
            if (z < 0)
                depth = 0;
            *(int16_t *)(prim + 4) = depth;
            cur[0] += vel[0];
            cur[1] += vel[1];
            cur[2] += vel[2];
            prim += 24;
            vel[1] -= 10518;
        }
    }
    for (; prim < iface + (4140 + PAL_HUD_SHIFT); prim += 24) {
        *(uint32_t *)(prim + 20) = 0x04000400;
        *(uint32_t *)(prim + 16) = 0x04000400;
    }
}

/* SF3 unit: i_constrain_target_pos | iConstrainTargetPos */
/* Localized PAL version of src/recovered/i_constrain_target_pos.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iConstrainTargetPos: SF2 SYPHON.MAP name (same slot and size: after iGetTargetCursorPosition in both games, 384 bytes).
 * Clamps the target point pos to at most 320 units from the player's aim origin (player +5308/+5312/+5316). */
void iConstrainTargetPos(uint8_t *player, int32_t *pos)
{
    extern int32_t SquareRoot0(int32_t value);
    int32_t dx = pos[0] - *(int32_t *)(player + (5308 + PAL_HUD_SHIFT));
    int32_t dy = pos[1] - *(int32_t *)(player + (5312 + PAL_HUD_SHIFT));
    int32_t dz = pos[2] - *(int32_t *)(player + (5316 + PAL_HUD_SHIFT));
    int32_t len = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (len > 320) {
        dx = (dx * 320) / len;
        dy = (dy * 320) / len;
        dz = (dz * 320) / len;
        pos[0] = *(int32_t *)(player + (5308 + PAL_HUD_SHIFT)) + dx;
        pos[1] = *(int32_t *)(player + (5312 + PAL_HUD_SHIFT)) + dy;
        pos[2] = *(int32_t *)(player + (5316 + PAL_HUD_SHIFT)) + dz;
    }
}

/* SF3 unit: i_place_target_cursor | iPlaceTargetCursor */
/* Localized PAL version of src/recovered/i_place_target_cursor.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iPlaceTargetCursor: SYPHON.MAP name. Per-frame target cursor update: picks the cursor type (1 sniper/aim,
 * 2 sniper, 3 crossbow, 4 grenade), (re)creates it, tracks the aim point (+5308..+5316) and draws it. Ported from SF2 with SF3 offsets
 * (player-info +1408/+228, gobj camera +248, interface +88/+5308..+5320; weapon ids 28 crossbow, 31/32 grenade). */
void iPlaceTargetCursor(uint8_t *iface)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern void iConstrainTargetPos(uint8_t *iface, int32_t *pos);
    extern void iDeleteTargetCursor(uint8_t *iface);
    extern int iAddTargetCursor(uint8_t *iface, int type);
    extern int iModifyTargetAnimateFactor(uint8_t *iface, int delta);
    extern void iGetTargetCursorPosition(uint8_t *gobj, int32_t *pos);
    extern int32_t *SniperGetTarget(uint8_t *player, int32_t *index);
    extern void EGSDisplayTransformWorldPointToScreen(int32_t *in, uint8_t *camera, int32_t *out);
    extern void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int locked);
    extern void iDrawSniperCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawCrossbowCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, uint8_t *model, int locked, int sort);
    extern void PlayerDetermineGrenadeInitialConditions(uint8_t *player, int32_t *vel, int32_t *start);
    extern void iDrawGrenadeArc(uint8_t *iface, int32_t *vel, int32_t *pos, int32_t *start);
    uint8_t *gobj = *(uint8_t **)(iface + 32);
    uint8_t *player = *(uint8_t **)gobj;
    uint8_t *camera = **(uint8_t ***)(gobj + 248);
    int32_t pos[3];
    int32_t target;
    int scoped;
    int type;
    int locked;
    int cur;
    int sort;

    scoped = 0;
    if (*(*(uint8_t **)(player + 32) + 1408) != 0) {
        int16_t *model = *(int16_t **)(player + 20);
        if (*model >= 0 && (!gMultiPlayerFlag || (*(uint32_t *)model & 0x800000)))
            scoped = 1;
    }
    type = 0;
    if ((uint8_t)SniperModeHasCursor(player)) {
        uint8_t *obj = *(uint8_t **)(player + 16);
        if (obj[12] != 8 || (BIT_ARRAY_TEST(obj, 21) && (uint32_t)(*(int32_t *)(*(uint8_t **)(player + 32) + 228) - 31) >= 2))
            type = 1;
    }
    locked = 0;
    cur = *(int32_t *)(iface + (5320 + PAL_HUD_SHIFT));
    target = -1;
    if ((scoped || type) && *(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0) {
        if (scoped) {
            type = 1;
        } else {
            switch (*(uint32_t *)(*(uint8_t **)(player + 32) + 228)) {
            case 28:
                type = 3;
                break;
            case 31:
            case 32:
                type = 4;
                break;
            default:
                type = 2;
                break;
            }
        }
        if (cur != type) {
            if (cur != 0)
                iDeleteTargetCursor(iface);
            if (!iAddTargetCursor(iface, type))
                type = 0;
            cur = type;
        }
        if (cur != 0) {
            iModifyTargetAnimateFactor(iface, 1);
            if (scoped) {
                iGetTargetCursorPosition(*(uint8_t **)(iface + 32), pos);
            } else {
                int32_t *p = SniperGetTarget(player, &target);
                pos[0] = p[0];
                pos[1] = p[1];
                pos[2] = p[2];
            }
            if (scoped && *(int32_t *)(iface + 88) > 0)
                iConstrainTargetPos(iface, pos);
            if ((uint32_t)(pos[0] - *(int32_t *)(iface + (5308 + PAL_HUD_SHIFT)) + 16) < 33 &&
                (uint32_t)(pos[1] - *(int32_t *)(iface + (5312 + PAL_HUD_SHIFT)) + 16) < 33 &&
                (uint32_t)(pos[2] - *(int32_t *)(iface + (5316 + PAL_HUD_SHIFT)) + 16) < 33) {
                if (*(int32_t *)(iface + 88) < 4)
                    locked = 1;
            } else {
                *(int32_t *)(iface + (5308 + PAL_HUD_SHIFT)) = pos[0];
                *(int32_t *)(iface + (5312 + PAL_HUD_SHIFT)) = pos[1];
                *(int32_t *)(iface + (5316 + PAL_HUD_SHIFT)) = pos[2];
                locked = 1;
            }
        }
    } else {
        if (iModifyTargetAnimateFactor(iface, -1) < 0)
            return;
        pos[0] = *(int32_t *)(iface + (5308 + PAL_HUD_SHIFT));
        pos[1] = *(int32_t *)(iface + (5312 + PAL_HUD_SHIFT));
        pos[2] = *(int32_t *)(iface + (5316 + PAL_HUD_SHIFT));
        locked = 1;
    }
    if (cur != 4) {
        EGSDisplayTransformWorldPointToScreen(pos, camera, pos);
        pos[1] = -pos[1];
    }
    if (cur == 0)
        return;
    if (cur == 1) {
        iDrawTargetCursor(iface, pos, locked);
        return;
    }
    if (target >= 0)
        sort = (int16_t)EGSDisplayHMDSortOffset(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 248), *(uint8_t **)((uint8_t *)gGobjArray[target] + 8));
    else
        sort = 0;
    switch (cur) {
    case 0:
    case 1:
        break;
    case 2:
        iDrawSniperCursor(iface, pos, locked, sort);
        break;
    case 3:
        iDrawCrossbowCursor(iface, pos, locked, sort);
        break;
    case 4:
        iDrawGrenadeCursor(iface, pos, *(uint8_t **)(player + 20) + 108, locked, sort);
        if (!(*(uint32_t *)(*(uint8_t **)(iface + 32) + 52) & 1)) {
            int32_t vel[4];
            int32_t start[4];

            PlayerDetermineGrenadeInitialConditions(player, vel, start);
            iDrawGrenadeArc(iface, vel, pos, start);
        } else {
            iDrawGrenadeArc(iface, 0, 0, 0);
        }
        break;
    }
#undef BIT_ARRAY_TEST
}

