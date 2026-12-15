/* SF3 unit: i_delete_doodads | iDeleteDoodads */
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

/* SF3 unit: interface_hud_color | iInterfaceHUDColor */
/* Localized PAL version of src/recovered/interface_hud_color.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>

/* iInterfaceHUDColor: SF2 prototype SYPHON.MAP name (called by the IR-view switch with three HUD
 * colours). Stores the dark/light/text colours in the interface record, re-colours the HUD frame
 * primitives (semi-transparent POLY_F4 0x28, POLY_G3 0x30, LINE_F2 0x40, LINE_G2 0x50), the text
 * intensity of the HUD strings and the weapon-name records, then sets the HUD state to 3.
 * Offsets are raw; field names are guesses. */
extern void TextSetStringIntensity(int handle, int r, int g, int b);

#define W(p, o) (*(uint32_t *)((uint8_t *)(p) + (o)))
#define SEMI(p, o) (((uint8_t *)(p))[(o) + 3] |= 2)

void iInterfaceHUDColor(uint8_t *iface, uint32_t dark, uint32_t light, uint32_t text)
{
    uint8_t *col = iface + (3168 + PAL_HUD_SHIFT);
    uint8_t *ln = iface + 116;
    uint8_t *rec = iface + (2608 + PAL_HUD_SHIFT);
    uint8_t *hud = iface + (744 + PAL_HUD_SHIFT);
    int r, g, b;
    int i;

    dark &= 0xFFFFFF;
    light &= 0xFFFFFF;
    text &= 0xFFFFFF;
    W(iface, (3172 + PAL_HUD_SHIFT)) = dark;
    W(iface, (3168 + PAL_HUD_SHIFT)) = light;
    W(iface, (3176 + PAL_HUD_SHIFT)) = text;
    for (i = 0; i < 2; i++) {
        W(hud, 1588 + i * 32) = dark | 0x28000000;
        SEMI(hud, 1588 + i * 32);
    }
    W(hud, 1652) = 0x30000000;
    SEMI(hud, 1652);
    W(hud, 1660) = dark;
    W(hud, 1668) = dark;
    for (i = 0; i < 5; i++) {
        W(hud, 1688 + i * 24) = light | 0x40000000;
        SEMI(hud, 1688 + i * 24);
    }
    for (i = 0; i < 4; i++) {
        W(col, 24 + i * 24) = light | 0x40000000;
        SEMI(col, 24 + i * 24);
    }
    for (i = 0; i < 6; i++) {
        W(ln, 140 + i * 24) = light | 0x40000000;
        SEMI(ln, 140 + i * 24);
    }
    W(hud, 1816) = light;
    W(hud, 1836) = light | 0x30000000;
    W(hud, 1844) = dark;
    W(hud, 1852) = dark;
    W(hud, 1808) = text | 0x50000000;
    r = ((uint8_t *)&text)[0];
    g = ((uint8_t *)&text)[1];
    b = ((uint8_t *)&text)[2];
    if (W(ln, 272) != -1)
        TextSetStringIntensity(W(ln, 272), r, g, b);
    if (W(ln, 276) != -1)
        TextSetStringIntensity(W(ln, 276), r, g, b);
    if (W(ln, 280) != -1)
        TextSetStringIntensity(W(ln, 280), r, g, b);
    for (i = 0; i < 3; i++) {
        rec[i * 44 + 20] = r;
        rec[i * 44 + 21] = g;
        rec[i * 44 + 22] = b;
    }
    TextSetStringIntensity(W(iface, (2848 + PAL_HUD_SHIFT)), r, g, b);
    W(iface, (3164 + PAL_HUD_SHIFT)) = 3;
}

/* SF3 unit: i_interface_threat_max_flash | iInterfaceThreatMaxFlash */
/* Localized PAL version of src/recovered/i_interface_threat_max_flash.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x80059730 (960 bytes). iInterfaceThreatMaxFlash: SF2 prototype SYPHON.MAP name. Port of SF2
 * claude/sf2-match-main 548ca03 iInterfaceThreatMaxFlash (src/recovered/sf2_claude_main_r18.c, SF2 0x800581DC, 960
 * bytes, opcode shape 1.000); SF3 layout shifts only: threat records at interface +0x2EC and the interface anchor at
 * +0x2E8 (SF2 +0x2E8/+0x2E4; interface +4 from +0x64). builds the max-threat flash arrow of marker i: adds its POLY_G4
 * (+0x28) to the display list if needed, takes the direction ratan2(y, x) and for the two edge angles (+/-0xAA)
 * projects rsin/rcos onto the 48x40 interface box (edge-aligned cases, else the nearer edge by |0x18000/cos| vs
 * |0x14000/sin| with 31/4096 scaling), picks the apex (midpoint when the edges share an axis, else the larger
 * component per axis) and writes the four corners relative to the interface anchor (+0x2E4) through the nested inline
 * packed XY add, colour 0x38400040 / 0xFF and the semi-transparency bit. Fresh C */
void iInterfaceThreatMaxFlash(uint8_t *iface, int32_t i, int32_t x, int32_t y)
{
    typedef struct SfFlashPt { int16_t x, y; } SfFlashPt;
    extern int ratan2(int y, int x);
    extern int rsin(int a);
    extern int rcos(int a);
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    SfFlashPt pts[3];
    uint8_t *t;
    uint32_t *poly;
    int32_t ang;
    int32_t a;
    int32_t s;
    int32_t c;
    int32_t base;
    int32_t k;

    t = iface + ((i << 7) + (0x2EC + PAL_HUD_SHIFT));
    ang = ratan2(y, x);
    poly = (uint32_t *)(t + 0x28);
    if (poly[0] == 0)
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    for (k = 0; k < 2; k++) {
        if (k != 0)
            a = ang - 0xaa;
        else
            a = ang + 0xaa;
        s = rsin(a);
        c = rcos(a);
        if (s == 0) {
            pts[k].y = 0;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else if (c == 0) {
            pts[k].x = 0;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        } else if (__builtin_abs(0x18000 / c) < __builtin_abs(0x14000 / s)) {
            pts[k].y = s * 31 / 4096;
            if (c > 0)
                pts[k].x = 24;
            else
                pts[k].x = -24;
        } else {
            pts[k].x = c * 31 / 4096;
            if (s > 0)
                pts[k].y = 20;
            else
                pts[k].y = -20;
        }
    }
    if (pts[0].x == pts[1].x || pts[0].y == pts[1].y) {
        pts[2].x = (pts[0].x + pts[1].x) / 2;
        pts[2].y = (pts[0].y + pts[1].y) / 2;
    } else {
        if (__builtin_abs(pts[0].x) < __builtin_abs(pts[1].x))
            pts[2].x = pts[1].x;
        else
            pts[2].x = pts[0].x;
        if (__builtin_abs(pts[0].y) < __builtin_abs(pts[1].y))
            pts[2].y = pts[1].y;
        else
            pts[2].y = pts[0].y;
    }
    base = *(int32_t *)(iface + (0x2e8 + PAL_HUD_SHIFT));
    poly[4] = base;
    poly[6] = XYAdd(base, (uint16_t)pts[0].x | ((uint16_t)pts[0].y << 16));
    poly[8] = XYAdd(base, (uint16_t)pts[1].x | ((uint16_t)pts[1].y << 16));
    poly[10] = XYAdd(base, (uint16_t)pts[2].x | ((uint16_t)pts[2].y << 16));
    poly[3] = 0x38400040;
    poly[5] = 0xff;
    poly[7] = 0xff;
    poly[9] = 0xff;
    ((uint8_t *)poly)[0xf] |= 2;
}

/* SF3 unit: i_interface_threat_blink | iInterfaceThreatBlink */
/* Localized PAL version of src/recovered/i_interface_threat_blink.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x80059AF0 (776 bytes). iInterfaceThreatBlink: SF2 prototype SYPHON.MAP name. Port of SF2 claude/sf2-match-
 * main 548ca03 iInterfaceThreatBlink (src/recovered/sf2_claude_main_r18.c, SF2 0x8005859C, 776 bytes, opcode shape
 * 1.000); SF3 layout shifts only: threat records at interface +0x2EC (SF2 +0x2E8; interface +4 from +0x64), camera
 * blink byte +0x580 (SF2 +0x548; character-info +0x38 shift). per threat marker (12 records of 128 bytes at interface
 * +0x2E8): when its gobj is the camera's target and the camera blink byte (+0x548) is set, the corner colours pulse
 * between the marker colour and 0x503028 (iInterpColor, period 4); when the gobj has flag 0x20 at +0x27 they pulse to
 * 0x503028 (period 8); otherwise the POLY_G4 (+0x54) fades out (iFadeColor) and is deleted once fully faded. Pulsing
 * markers get their four packed corners offset by (-1,-1), (1,-1), (-1,1), (1,1) through the nested inline packed XY
 * add and are added to the display list when not yet listed. Fresh C */
void iInterfaceThreatBlink(uint8_t *iface)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    extern uint32_t sfTick __asm__("gSystemTick");
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    int32_t i;
    uint8_t *t;
    uint32_t *poly;
    uint8_t *obj;
    uint8_t *cam;
    uint32_t a;
    uint32_t b;

    for (i = 0; i < 12; i++) {
        t = iface + ((i << 7) + (0x2EC + PAL_HUD_SHIFT));
        poly = (uint32_t *)(t + 0x54);
        obj = *(uint8_t **)t;
        if (obj != 0) {
            cam = **(uint8_t ***)(iface + 0x20);
            if (**(int16_t **)(cam + 0x14) == *(int16_t *)(obj + 2) && (*(uint8_t **)(cam + 0x20))[0x580]) {
                a = *(uint32_t *)(t + 0x14) & 0xffffff;
                b = a;
                a = iInterpColor(b, 0x503028, 4, sfTick);
                b = iInterpColor(0x503028, b, 4, sfTick);
                goto set;
            }
            if (*(uint8_t **)t != 0 && ((*(uint8_t **)t)[0x27] & 0x20)) {
                a = iInterpColor(*(uint32_t *)(t + 0x14), 0x503028, 8, sfTick);
                b = a;
                goto set;
            }
        }
        if (poly[0] != 0 && poly[3] == 0x38503028) {
            EGSDisplayDeletePoly(*(int32_t *)(iface + 0x1c), (uint8_t *)poly);
            continue;
        }
        poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
        poly[5] = iFadeColor(poly[5], 0x503028);
        poly[7] = iFadeColor(poly[7], 0x503028);
        poly[9] = iFadeColor(poly[9], 0x503028);
        continue;
set:
        poly[3] = a | 0x38000000;
        poly[5] = b;
        poly[7] = b;
        poly[9] = a;
        poly[4] = XYAdd(*(int32_t *)(t + 0x18), 0xFFFFFFFF);
        poly[6] = XYAdd(*(int32_t *)(t + 0x1c), 0xFFFF0001);
        poly[8] = XYAdd(*(int32_t *)(t + 0x20), 0x0001FFFF);
        poly[10] = XYAdd(*(int32_t *)(t + 0x24), 0x00010001);
        if (poly[0] == 0)
            EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1c), (uint8_t *)poly);
    }
}

/* SF3 unit: i_interface_threat_set_position | iInterfaceThreatSetPosition */
/* Localized PAL version of src/recovered/i_interface_threat_set_position.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

void iInterfaceThreatSetPosition(uint8_t *interface, const uint8_t *matrix)
{
    typedef union {
        uint32_t packed;
        uint16_t component[2];
    } ScreenPosition;
    struct {
        volatile int32_t relative[4];
        volatile int32_t world[4];
        volatile ScreenPosition translated;
        volatile ScreenPosition offset;
        uint32_t unused[2];
        const uint8_t *volatile transform;
        uint32_t unused44;
        volatile uint32_t anchor;
        uint32_t unused4c;
    } scratch;
    extern void iInterfaceThreatMaxFlash(uint8_t *iface, int index, int32_t x, int32_t y);
    extern void ObjectIDGetPosition(int16_t id, int32_t *position);
    register uint8_t *iface __asm__("$19") = interface;
    register int32_t x __asm__("$18") = 0;
    register int32_t y __asm__("$17") = 0;
    int32_t maxX = 24;
    register int32_t maxY __asm__("$23") = 20;
    register int32_t index __asm__("$20") = 0;
    register int32_t minX __asm__("$22") = -24;
    register int32_t minY __asm__("$21");
    register uint32_t anchor __asm__("$8");

    __asm__ ("" : "=r"(iface), "=r"(x), "=r"(y), "=r"(maxX), "=r"(maxY)
                : "0"(iface), "1"(x), "2"(y), "3"(maxX), "4"(maxY));
    __asm__ ("" : "=r"(index), "=r"(minX) : "0"(index), "1"(minX));
    scratch.transform = matrix;
    anchor = *(uint32_t *)(iface + (744 + PAL_HUD_SHIFT));
    __asm__ ("" : "=r"(anchor) : "0"(anchor));
    minY = -20;
    __asm__ ("" : "=r"(minY), "=r"(anchor) : "0"(minY), "1"(anchor));
    scratch.anchor = anchor;
    do {
        register int32_t entryOffset __asm__("$2") = index * 128 + (748 + PAL_HUD_SHIFT);
        register uint8_t *entry __asm__("$16");
        register int32_t *relative __asm__("$5");
        __asm__ ("" : "=r"(entryOffset) : "0"(entryOffset));
        entry = iface + entryOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(iface));
        if (*(uint8_t **)entry) {
            register uint32_t *packet __asm__("$7");
            register int32_t corner __asm__("$6");
            register const uint8_t *rotation __asm__("$4");
            register uint32_t *transformed __asm__("$6");

            ObjectIDGetPosition(*(int16_t *)(*(uint8_t **)entry + 2), (int32_t *)scratch.world);
#define PLAYER_FRAME() (*(int32_t **)(**(uint8_t **volatile *)(iface + 32) + 12))
            {
                register int32_t *frame __asm__("$3");
                frame = PLAYER_FRAME();
                __asm__ ("" : "=r"(frame) : "0"(frame));
                scratch.relative[0] = scratch.world[0] - frame[0];
                frame = PLAYER_FRAME();
                __asm__ ("" : "=r"(frame) : "0"(frame));
                scratch.relative[1] = scratch.world[1] - frame[1];
            }
#undef PLAYER_FRAME
            {
                register uint8_t **owner __asm__("$2") = *(uint8_t **volatile *)(iface + 32);
                register uint8_t *object __asm__("$2");
                register int32_t *frame __asm__("$3");
                register int32_t worldZ __asm__("$2"), centerZ __asm__("$3");
                __asm__ ("" : "=r"(owner) : "0"(owner) : "$5");
                relative = (int32_t *)scratch.relative;
                __asm__ ("" : "=r"(owner), "=r"(relative) : "0"(owner), "1"(relative));
                object = *owner;
                __asm__ ("" : "=r"(object) : "0"(object));
                transformed = (uint32_t *)relative;
                __asm__ ("" : "=r"(object), "=r"(transformed) : "0"(object), "1"(transformed));
                frame = *(int32_t **)(object + 12);
                __asm__ ("" : "=r"(frame) : "0"(frame));
                worldZ = scratch.world[2];
                centerZ = frame[2];
                __asm__ ("" : "=r"(worldZ), "=r"(centerZ) : "0"(worldZ), "1"(centerZ));
                rotation = scratch.transform;
                __asm__ ("" : "=r"(rotation), "=r"(worldZ), "=r"(centerZ) : "0"(rotation), "1"(worldZ), "2"(centerZ));
                ((int32_t *)scratch.relative)[2] = worldZ - centerZ;
            }
            ApplyMatrixLV(rotation, (const uint32_t *)relative, transformed);
            x = scratch.relative[0];
            y = scratch.relative[1];
            if (maxX < x)
                x = maxX;
            else if (x < minX)
                x = minX;
            if (maxY < y)
                y = maxY;
            else if (y < minY)
                y = minY;
            packet = (uint32_t *)(entry + 8);
            __asm__ ("" : "=r"(packet) : "0"(packet));
            corner = 0;
            do {
                register int32_t adjust __asm__("$4") = 1;
                register int32_t axis __asm__("$3");
                register uint32_t packed __asm__("$2");
                register uint32_t base __asm__("$8");
                register uint32_t offX __asm__("$4");
                register uint32_t offY __asm__("$5");
                register uint32_t baseX __asm__("$2");
                register uint32_t baseY __asm__("$3");
                register uint32_t screen __asm__("$3");
                register uint32_t yBit __asm__("$2");
                register int32_t yClamp __asm__("$2");
                if (corner >= 4)
                    adjust = 2;
                __asm__ ("" : "=r"(adjust) : "0"(adjust));
                if (corner & 1) {
                    axis = x + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (maxX < axis)
                        axis = maxX;
                } else {
                    axis = x - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    if (axis < minX)
                        axis = minX;
                }
                yBit = corner & 2;
                __asm__ ("" : "=r"(axis), "=r"(yBit) : "0"(axis), "1"(yBit));
                offY = axis;
                if (yBit) {
                    axis = y + adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = maxY < axis;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = maxY;
                } else {
                    axis = y - adjust;
                    __asm__ ("" : "=r"(axis) : "0"(axis));
                    yClamp = axis < minY;
                    __asm__ ("" : "=r"(yClamp) : "0"(yClamp));
                    if (yClamp)
                        axis = minY;
                }
                packed = (uint16_t)offY;
                axis = (uint32_t)axis << 16;
                __asm__ ("" : "=r"(axis), "=r"(packed) : "0"(axis), "1"(packed));
                base = scratch.anchor;
                __asm__ ("" : "=r"(axis), "=r"(base) : "0"(axis), "1"(base));
                packed |= axis;
                scratch.offset.packed = packed;
                offX = scratch.offset.component[0];
                offY = scratch.offset.component[1];
                __asm__ ("" : "=r"(offX), "=r"(offY), "=r"(base)
                            : "0"(offX), "1"(offY), "2"(base));
                scratch.translated.packed = base;
                baseX = scratch.translated.component[0];
                baseY = scratch.translated.component[1];
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                baseX += offX;
                baseY += offY;
                __asm__ ("" : "=r"(baseX), "=r"(baseY) : "0"(baseX), "1"(baseY));
                ((ScreenPosition *)&scratch.translated)->component[0] = baseX;
                ((ScreenPosition *)&scratch.translated)->component[1] = baseY;
                screen = scratch.translated.packed;
                switch (corner) {
                case 0:
                    packet[4] = screen;
                    break;
                case 1:
                    packet[5] = screen;
                    break;
                case 2:
                    packet[6] = screen;
                    break;
                case 3:
                    packet[7] = screen;
                    break;
                }
            } while (++corner < 4);
        }

        {
            register uint32_t mask __asm__("$3") = 0x00ff0000;
            register uint32_t color __asm__("$2");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            color = *(uint32_t *)(entry + 68);
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            mask |= 0xffff;
            __asm__ ("" : "=r"(mask), "=r"(color) : "0"(mask), "1"(color));
            if (color & mask) {
                register uint32_t half __asm__("$5") = 0x007f7f7f;
                register uint32_t polygon __asm__("$4") = 0x38000000;
                register uint32_t fade __asm__("$3");
                __asm__ ("" : "=r"(half), "=r"(polygon) : "0"(half), "1"(polygon));
                color = *(uint32_t *)(entry + 52);
                fade = *(uint32_t *)(entry + 68);
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                color = ((color >> 1) & half) | polygon;
                fade >>= 1;
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                *(uint32_t *)(entry + 52) = color;
                color = entry[55];
                __asm__ ("" : "=r"(color), "=r"(fade) : "0"(color), "1"(fade));
                fade &= half;
                *(uint32_t *)(entry + 76) = fade;
                *(uint32_t *)(entry + 68) = fade;
                *(uint32_t *)(entry + 60) = fade;
                __asm__ ("" : "=r"(color) : "0"(color) : "memory");
                entry[55] = color | 2;
            } else if (*(int32_t *)(entry + 4) >= 3686 && *(uint32_t *)entry) {
                iInterfaceThreatMaxFlash(iface, index, x, y);
            } else if (*(uint32_t *)(entry + 40)) {
                EGSDisplayDeletePoly(*(SfAddress *)(iface + 28), entry + 40);
            }
        }
    } while (++index < 12);
}

/* SF3 unit: i_interface_threat_add | iInterfaceThreatAdd */
/* Localized PAL version of src/recovered/i_interface_threat_add.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x8005A33C (312 bytes). iInterfaceThreatAdd: SF2 prototype SYPHON.MAP name (0x800568D8, unique best opcode-
 * shape twin, ratio 1.000). Port of SF2 iInterfaceThreatAdd (zm2283145/Syphon-Filter-2-Decomp-Project branch
 * claude/sf2-match-main cced30b, src/recovered/sf2_claude_main_r10.c, SF2 0x80058DD0, 312 bytes, all opcodes equal)
 * with the SF3 layout shift only: the threat records start at interface +748 (SF2 +744). adds threat marker i
 * (128-byte record at interface +748 + i*128) to the interface display list and offsets its four packed screen corners
 * by (-3,+3), (-3,-3), (+3,+3), (+3,-3) as a white POLY_F4. The corner adds go through a nested inline helper that
 * adds the packed 16-bit halves through memory, which is what gives retail its stack round trip */
void iInterfaceThreatAdd(uint8_t *iface, int32_t i)
{
    typedef struct { int32_t hdr[2]; int32_t prim[3]; int32_t code; int32_t xy[4]; } Threat;
    auto inline int32_t XYAdd(int32_t a, int32_t b);
    inline int32_t XYAdd(int32_t a, int32_t b)
    {
        ((uint16_t *)&a)[0] += ((uint16_t *)&b)[0];
        ((uint16_t *)&a)[1] += ((uint16_t *)&b)[1];
        return a;
    }
    Threat *t = (Threat *)(iface + ((i << 7) + (0x2EC + PAL_HUD_SHIFT)));
    EGSDisplayAddPoly(*(int32_t *)(iface + 0x1C), t->prim);
    t->code = 0x28FFFFFF;
    t->xy[0] = XYAdd(t->xy[0], 0x0003FFFD);
    t->xy[1] = XYAdd(t->xy[1], 0xFFFDFFFD);
    t->xy[2] = XYAdd(t->xy[2], 0x00030003);
    t->xy[3] = XYAdd(t->xy[3], 0xFFFD0003);
}

/* SF3 unit: i_interface_threat_remove | iInterfaceThreatRemove */
/* Localized PAL version of src/recovered/i_interface_threat_remove.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_threat_remove.c with SF3 field offsets/constants (744->748); names from the SF2 SYPHON.MAP. */

void iInterfaceThreatRemove(uint8_t *iface, int index)
{
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *t = iface + (index * 128 + (748 + PAL_HUD_SHIFT));
    uint32_t *poly2 = (uint32_t *)(t + 8);
    uint32_t *poly = (uint32_t *)(t + 84);

    if (poly[0]) {
        if (poly[3] != 0x38503028) {
            poly[3] = iFadeColor(poly[3], 0x503028) | 0x38000000;
            poly[5] = iFadeColor(poly[5], 0x503028);
            poly[7] = iFadeColor(poly[7], 0x503028);
            poly[9] = iFadeColor(poly[9], 0x503028);
        } else {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly);
        }
    }
    if (poly2[0]) {
        if (poly2[3] != 0x28503028) {
            poly2[3] = iFadeColor(poly2[3], 0x503028) | 0x28000000;
        } else if (*(int *)(t + 40) == 0 && *(int *)(t + 84) == 0) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), poly2);
        }
    }
}

/* SF3 unit: i_interface_radar_deactivate | iInterfaceRadarDeactivate */
/* Localized PAL version of src/recovered/i_interface_radar_deactivate.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_radar_deactivate.c with SF3 field offsets/constants (740->744); names from the SF2 SYPHON.MAP. */

void iInterfaceRadarDeactivate(uint8_t *iface)
{
    uint8_t *radar = iface + (744 + PAL_HUD_SHIFT);
    int display = *(int *)(iface + 28);
    int i;

    for (i = 0; i < 12; i++) {
        uint8_t *t = radar + (i * 128 + 4);
        if (*(int *)(t + 8)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 8);
        }
        if (*(int *)(t + 40)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 40);
        }
        if (*(int *)(t + 84)) {
            EGSDisplayDeletePoly(*(int *)(iface + 28), t + 84);
        }
    }
    EGSDisplayDeletePoly(display, radar + 1540);
    EGSDisplayDeletePoly(display, radar + 1576);
    EGSDisplayDeletePoly(display, radar + 1608);
    EGSDisplayDeletePoly(display, radar + 1796);
    EGSDisplayDeletePoly(display, radar + 1824);
    EGSDisplayDeletePoly(display, radar + 1640);
    for (i = 0; i < 5; i++) {
        EGSDisplayDeletePoly(display, radar + 1676 + i * 24);
    }
}

/* SF3 unit: i_interface_radar_activate | iInterfaceRadarActivate */
/* Localized PAL version of src/recovered/i_interface_radar_activate.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_interface_radar_activate.c with SF3 field offsets/constants (740->744, 2280->2284, 2316->2320, 2348->2352, 2564->2568, 2536->2540, 2380->2384); names from the SF2 SYPHON.MAP. */

void iInterfaceRadarActivate(uint8_t *radar)
{
    struct radar_polys { char pad[1676]; char poly[5][24]; };
    uint8_t *display = *(uint8_t **)(radar + 28);
    struct radar_polys *polys = (struct radar_polys *)(radar + (744 + PAL_HUD_SHIFT));
    int i;
    EGSDisplayAddPoly(display, radar + (2284 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2320 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2352 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2568 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2540 + PAL_HUD_SHIFT));
    EGSDisplayAddPoly(display, radar + (2384 + PAL_HUD_SHIFT));
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly(display, (uint8_t *)polys->poly[i]);
}

/* SF3 unit: interface_radar_add_gobj | InterfaceRadarAddGobj */
/* Localized PAL version of src/recovered/interface_radar_add_gobj.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceRadarAddGobj: name from the SF2 prototype SYPHON.MAP. The radar (interface +744) holds 12 128-byte blip
 * records whose +4 is the tracked game object; the object is put in the record that already tracks it, else in the
 * first free one. Walks the records with a byte offset, as retail does. */
#include <stdint.h>

extern uint8_t **gGobjArray;

void InterfaceRadarAddGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + (744 + PAL_HUD_SHIFT);
    int32_t slot = -1;
    int32_t i;
    int32_t off;
    uint8_t **p;
    uint8_t *gobj = gGobjArray[id];

    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == 0) {
            if (slot < 0) {
                slot = i;
            }
        } else if (*p == gobj) {
            slot = i;
        }
    }
    if (slot >= 0) {
        p = (uint8_t **)(radar + (slot * 128 + 4));
        i = slot;
    }
    if (i < 12) {
        *p = gobj;
    }
}

/* SF3 unit: interface_radar_remove_gobj | InterfaceRadarRemoveGobj */
/* Localized PAL version of src/recovered/interface_radar_remove_gobj.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceRadarRemoveGobj: name from the SF2 prototype SYPHON.MAP. Clears the radar blip record (+4 object, +8)
 * that tracks the game object, on both gInterface entries when iface is NULL. */
#include <stdint.h>

extern uint8_t **gGobjArray;
extern uint8_t *gInterface[];

void InterfaceRadarRemoveGobj(uint8_t *iface, int32_t id)
{
    uint8_t *radar = iface + (744 + PAL_HUD_SHIFT);
    uint8_t *gobj = gGobjArray[id];
    uint8_t **p;
    int32_t off;
    int32_t i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0) {
                InterfaceRadarRemoveGobj(gInterface[i], id);
            }
        }
        return;
    }
    for (i = 0, off = 4; i < 12; i++, off += 128) {
        p = (uint8_t **)(radar + off);
        if (*p == gobj) {
            break;
        }
    }
    if (i < 12) {
        p[0] = 0;
        p[1] = 0;
    }
}

/* SF3 unit: i_interface_update_radar | iInterfaceUpdateRadar */
/* Localized PAL version of src/recovered/i_interface_update_radar.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

void iInterfaceUpdateRadar(uint8_t *interface)
{
    typedef struct { int32_t xyz[3]; } RadarOrigin;
    typedef struct { int16_t xyz[3]; } RadarAxis;
    typedef struct { RadarAxis axis[3]; } RadarRotation;
    typedef struct {
        RadarRotation rotation;
        int16_t pad;
        int32_t origin[3];
    } RadarTransform;
    extern uint16_t RadarHorizontalScale[];
    extern const RadarAxis RadarVerticalAxis;
    extern const RadarOrigin RadarBasisOrigin;
    extern uint8_t gMultiPlayerFlag;
    extern int16_t radarBlinkPeriod, radarBlinkCountdown;
    extern uint8_t radarBlinkState;
    extern int16_t gInterfaceHighlightSlot, radarHighlightLimit;
    extern void InterfaceRadarAddGobj(uint8_t *, int32_t);
    extern int16_t SysPlaySong(int32_t, int32_t, void *, void *);
    extern void iInterfaceRadarDeactivate(uint8_t *iface);
    extern void iInterfaceRadarActivate(uint8_t *iface);
    extern void MatrixNormal_0(RadarTransform *src, RadarTransform *dst);
    extern void MulMatrix0(const RadarTransform *lhs, const RadarTransform *rhs,
                           RadarTransform *out);
    extern void iInterfaceUpdatePointers(uint8_t *iface, uint8_t *transform);
    extern void iInterfaceThreatSetPosition(uint8_t *iface, const uint8_t *transform);
    extern int32_t iInterfaceThreatSetLevel(uint8_t *entry);
    extern int32_t EGSMathFIXMul(int32_t lhs, int32_t rhs);
    extern void iInterfaceThreatAdd(uint8_t *iface, int index);
    extern void iInterfaceThreatRemove(uint8_t *iface, int index);
    extern void iInterfaceThreatBlink(uint8_t *iface);
    RadarTransform view, basis, prepared;
    RadarRotation axes;
    RadarAxis x, z;
    register uint8_t *iface __asm__("$18") = interface;
    register uint32_t *anchor __asm__("$20");
    register RadarTransform *viewPtr __asm__("$16");
    register int32_t index __asm__("$17");
    register int32_t slotOffset __asm__("$19");
    register int32_t component __asm__("$2");
    register int32_t depth __asm__("$3");
    register RadarTransform *viewSource __asm__("$4");
    register RadarTransform *viewTarget __asm__("$5");
    uint8_t *seat, *camera;
    register uint32_t position __asm__("$3");
    register const volatile RadarTransform *input __asm__("$3");
    int32_t level;

    __asm__ volatile ("" : "=r"(iface) : "0"(iface) : "memory");
    component = RadarHorizontalScale[0];
    __asm__ ("" : "=r"(component) : "0"(component));
    anchor = (uint32_t *)(iface + (744 + PAL_HUD_SHIFT));
    __asm__ ("" : "=r"(component), "=r"(anchor) : "0"(component), "1"(anchor));
    x.xyz[1] = 0;
    x.xyz[2] = 0;
    x.xyz[0] = component;
    axes.axis[0] = x;
    __asm__ ("" : : : "memory");
    component = RadarHorizontalScale[1];
    __asm__ ("" : "=r"(component) : "0"(component));
    z.xyz[0] = 0;
    z.xyz[1] = 0;
    z.xyz[2] = component;
    axes.axis[1] = z;
    axes.axis[2] = RadarVerticalAxis;
    prepared.rotation = axes;
    *(RadarOrigin *)prepared.origin = RadarBasisOrigin;
    basis = prepared;
    __asm__ ("" : : : "memory");

    {
        register uint8_t *packet __asm__("$16");
        register uint32_t color __asm__("$2");
        register uint32_t blink __asm__("$2") = radarBlinkState;
        int16_t period;
        packet = iface + (2320 + PAL_HUD_SHIFT);
        if (blink) {
            InterfaceSetRadarWorldRadius(20);
            blink = radarBlinkState;
            __asm__ ("" : "=r"(blink) : "0"(blink));
            if (blink) {
                color = 0x28006E64;
                goto applyColor;
            }
        }
        color = 0x28503028;
applyColor:
        __asm__ ("" : "=r"(color) : "0"(color));
        *(uint32_t *)(iface + (2332 + PAL_HUD_SHIFT)) = color;
        packet[15] |= 2;
        if (radarBlinkState && gInterfaceHighlightSlot != -1 && radarHighlightLimit < 20)
            InterfaceRadarAddGobj(iface, gInterfaceHighlightSlot);
        period = radarBlinkPeriod;
        if (period != 0) {
            if (--radarBlinkCountdown == 0) {
                radarBlinkCountdown = period;
                radarBlinkState = !radarBlinkState;
                if (radarBlinkState)
                    SysPlaySong(5, 7, 0, 0);
            }
        } else {
            radarBlinkState = 0;
        }
    }

    {
        register int32_t left __asm__("$2") = *(int32_t *)(iface + 12);
        register int32_t top __asm__("$3") = *(int32_t *)(iface + 24);
        register uint32_t previous __asm__("$4") = *anchor;
        __asm__ ("" : "=r"(left), "=r"(top), "=r"(previous) : "0"(left), "1"(top), "2"(previous));
        left += 24;
        top -= 20;
        __asm__ ("" : "=r"(left), "=r"(top) : "0"(left), "1"(top));
        left &= 0xffff;
        top = (uint32_t)top << 16;
        position = left | top;
        __asm__ ("" : "=r"(position) : "0"(position));

        if (previous != position) {
            uint8_t multiplayer = gMultiPlayerFlag;
            *anchor = position;
            if (!multiplayer) {
                iInterfaceRadarDeactivate(iface);
                iInterfaceRadarActivate(iface);
            }
        }
    }
    __asm__ ("" : "=r"(anchor) : "0"(anchor));

    seat = *(uint8_t **)(iface + 32);
    camera = **(uint8_t ***)(seat + 248);
    input = *(const volatile RadarTransform **)camera;
    __asm__ ("" : "=r"(input) : "0"(input));
#define RADAR_LOAD(axisIndex, componentIndex)                                 \
    component = (uint16_t)input->rotation.axis[axisIndex].xyz[componentIndex]; \
    __asm__ ("" : "=r"(component), "=r"(input) : "0"(component), "1"(input))
#define RADAR_SAVE(axisIndex, componentIndex, sign)                          \
    component = sign component;                                             \
    __asm__ ("" : "=r"(component) : "0"(component));                          \
    view.rotation.axis[axisIndex].xyz[componentIndex] = component;           \
    __asm__ ("" : : : "memory")
#define RADAR_COPY(axisIndex, componentIndex, sign) \
    RADAR_LOAD(axisIndex, componentIndex);         \
    RADAR_SAVE(axisIndex, componentIndex, sign)
    RADAR_COPY(0, 0, +);
    RADAR_COPY(0, 1, -);
    RADAR_COPY(0, 2, +);
    RADAR_COPY(1, 0, -);
    RADAR_COPY(1, 1, +);
    RADAR_COPY(1, 2, -);
    RADAR_LOAD(2, 0);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$16");
    viewPtr = &view;
    __asm__ ("" : "=r"(viewPtr), "=r"(component) : "0"(viewPtr), "1"(component));
    RADAR_SAVE(2, 0, +);
    RADAR_LOAD(2, 1);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$4");
    viewSource = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewSource) : "0"(component), "1"(viewSource));
    RADAR_SAVE(2, 1, -);
    RADAR_LOAD(2, 2);
    __asm__ volatile ("" : "=r"(component) : "0"(component) : "$5");
    viewTarget = viewPtr;
    __asm__ ("" : "=r"(component), "=r"(viewTarget) : "0"(component), "1"(viewTarget));
    RADAR_SAVE(2, 2, +);
#undef RADAR_COPY
#undef RADAR_SAVE
#undef RADAR_LOAD
    component = input->origin[0];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$17");
    index = 0;
    __asm__ ("" : "=r"(index), "=r"(component) : "0"(index), "1"(component));
    view.origin[0] = component;
    component = input->origin[1];
    __asm__ volatile ("" : "=r"(component), "=r"(input)
                : "0"(component), "1"(input) : "$19");
    slotOffset = 4;
    __asm__ ("" : "=r"(slotOffset), "=r"(component) : "0"(slotOffset), "1"(component));
    view.origin[1] = -component;
    __asm__ ("" : : : "memory");
    depth = input->origin[2];
    __asm__ ("" : "=r"(depth), "=r"(index), "=r"(slotOffset)
                : "0"(depth), "1"(index), "2"(slotOffset));
    view.rotation.axis[2].xyz[1] = 0;
    view.rotation.axis[1].xyz[2] = 0;
    view.rotation.axis[1].xyz[0] = 0;
    view.rotation.axis[0].xyz[1] = 0;
    view.rotation.axis[1].xyz[1] = 4096;
    view.origin[2] = depth;
    MatrixNormal_0(viewSource, viewTarget);
    TransposeMatrix((const uint8_t *)viewPtr, (uint8_t *)viewPtr);
    {
        volatile int32_t *origin = view.origin;
        int32_t x = origin[0], y = origin[1], z = origin[2];
        view.origin[0] = x;
        view.origin[1] = y;
        view.origin[2] = z;
    }
    iInterfaceUpdatePointers(iface, (uint8_t *)viewPtr);
    MulMatrix0(&basis, viewPtr, viewPtr);
    iInterfaceThreatSetPosition(iface, (const uint8_t *)viewPtr);

    do {
        register uint8_t *entry __asm__("$16") = (uint8_t *)anchor + slotOffset;
        __asm__ ("" : "=r"(entry) : "0"(entry), "r"(index));
        if (*(uint32_t *)entry) {
            int32_t amount = iInterfaceThreatSetLevel(entry);
            level = amount;
            if (amount > 0) {
                amount = EGSMathFIXMul(*(int32_t *)(iface + 96), 4096 - amount);
                level = amount;
                *(int32_t *)(iface + 96) = amount;
            }
            __asm__ ("" : : "m"(level));
            if (!*(uint32_t *)(entry + 8))
                iInterfaceThreatAdd(iface, index);
        } else if (*(uint32_t *)(entry + 8)) {
            iInterfaceThreatRemove(iface, index);
        }
        ++index;
        slotOffset += 128;
    } while (index < 12);
    iInterfaceThreatBlink(iface);
}

/* SF3 unit: interface_update_bars | iInterfaceUpdateBars */
/* Localized PAL version of src/recovered/interface_update_bars.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/interface_update_bars.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define BAR_BEFORE(p, q) ((int32_t)(uintptr_t)(p) < (int32_t)(uintptr_t)(q))
#define BAR_REGISTER(reg) __asm__(reg)
#define BAR_ASSIGN(dst, src) __asm__("" : "=r"(dst) : "0"(src))
#define BAR_KEEP_WITH(q, v) __asm__("" : "=r"(q) : "0"(q), "r"(v))
#define BAR_KEEP2(a, b) __asm__("" : : "r"(a), "r"(b))
#define BAR_KEEP3(a, b, c) __asm__("" : : "r"(a), "r"(b), "r"(c))
#define BAR_MEMORY() __asm__("" : : : "memory")
#define BAR_RELEASE_A0() __asm__("" : : : "$4")
#else
#define BAR_BEFORE(p, q) ((p) < (q))
#define BAR_REGISTER(reg)
#define BAR_ASSIGN(dst, src) ((dst) = (src))
#define BAR_KEEP_WITH(q, v) ((void)0)
#define BAR_KEEP2(a, b) ((void)0)
#define BAR_KEEP3(a, b, c) ((void)0)
#define BAR_MEMORY() ((void)0)
#define BAR_RELEASE_A0() ((void)0)
#endif

/* Clamp each change to five pixels. The lower bound has three
   register allocations across the four original call sites. */
static inline int32_t maximum(int32_t a, int32_t b)
{
    if (a < b)
        a = b;
    return a;
}
static inline int32_t minimum(int32_t a, int32_t b)
{
    if (a > b)
        a = b;
    return a;
}

static inline int maxThird(int a, int b)
{
    {
        register int v BAR_REGISTER("$6");
        BAR_ASSIGN(v, a);
        a = v;
    }
    if (a < b)
        a = b;
    return a;
}
static inline int maxFourth(int a, int b)
{
    {
        register int v BAR_REGISTER("$3");
        BAR_ASSIGN(v, a);
        a = v;
    }
    if (a < b)
        a = b;
    return a;
}

/* Two adjoining widths share the first box. The two additional boxes
 * are only updated in single-player mode. Empty constraints preserve the
 * retail register allocation and load scheduling without emitting code. */
void iInterfaceUpdateBars(uint8_t *iface)
{
    typedef struct {
        int32_t unknown[3];
        uint32_t color;
        int16_t x0, y0, x1, y1, x2, y2, x3, y3;
    } Bar;
    typedef struct {
        int16_t x, y;
    } Point;
    typedef struct {
        Bar bars[4];
        uint8_t box[3][48];
        int32_t ids[3];
        /* INIT initializes a contiguous block of 16-byte text sprites at +0x11C. */
        uint8_t label0[PAL_FIRST_LABEL * 16];
        uint8_t label1[PAL_SECOND_LABEL * 16];
        uint8_t label2[(PAL_HUD_GLYPHS - PAL_FIRST_LABEL - PAL_SECOND_LABEL) * 16];
    } Group;
    typedef union {
        uint32_t word;
        uint8_t c[4];
    } Color;
    extern int32_t TextAddPersistentString(SfAddress, int32_t, int16_t, int16_t);
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern int32_t TextReplaceString(int32_t, char *);
    extern void TextRemoveString(uint32_t);
    extern int32_t iAnimateBarBox(uint8_t *, int16_t *, uint8_t);
    extern char *D_8013C34C, *D_8013C350, *D_8013C354, *D_8013C358;
    extern uint32_t D_8010D16C, D_8010D170, D_8010D174;
#define FIELD(n) (*(int32_t *)(iface + (n)))
#define HIDDEN ((0x1f81 >> FIELD(100)) & 1)
#define SET_COLOR(b, v)                                                    \
    (b)->color = (v) | 0x28000000;                                         \
    ((uint8_t *)&(b)->color)[3] |= 2
#define ADD_LABEL(k, t)                                                          \
    if ((g->ids[k] = TextAddPersistentString(                                    \
             (SfAddress)(uintptr_t)(t), (int32_t)(uintptr_t)g->label##k,       \
             pos.x + (int16_t)(x + 2), pos.y + (int16_t)(y - 8))) != -1)        \
        TextSetStringIntensity(g->ids[k], iface[(3176 + PAL_HUD_SHIFT)], iface[(3177 + PAL_HUD_SHIFT)], iface[(3178 + PAL_HUD_SHIFT)])
#define REMOVE_LABEL(k)                                                    \
    TextRemoveString(g->ids[k]);                                           \
    g->ids[k] = -1
#define LIMIT(a, n)                                                        \
    a = maximum(a, (n) - 5);                                               \
    a = minimum(a, (n) + 5)
/* Interpolate the three color channels, leaving the command byte clear. */
#define PULSE(b, v, w)                                                     \
    {                                                                      \
        uint8_t *p, *q, *r;                                                \
        Color *result;                                                     \
        int32_t u, t;                                                      \
        colors[0].word = v;                                                \
        colors[1].word = w;                                                \
        u = ((int32_t)rcos(gSystemTick[0] << 8) + 4096) >> 5;              \
        t = 256 - u;                                                       \
        result = &out;                                                     \
        BAR_ASSIGN(result, result);                                        \
        r = result->c;                                                     \
        q = colors[1].c;                                                   \
        p = colors[0].c;                                                   \
        out.c[3] = 0;                                                      \
        do {                                                               \
            int32_t value = u * *p++ + t * *q;                             \
            value >>= 8;                                                   \
            BAR_ASSIGN(value, value);                                      \
            {                                                              \
                register uint8_t *h BAR_REGISTER("$6");                    \
                BAR_ASSIGN(h, q);                                          \
                q = h;                                                     \
            }                                                              \
            BAR_KEEP_WITH(q, value);                                       \
            *r++ = value;                                                  \
            q++;                                                           \
        } while (BAR_BEFORE(r, out.c + 3));                                \
        (b)->color = out.word | 0x28000000;                                \
    }
    register Group *g BAR_REGISTER("$19") = (Group *)(iface + 116);
    uint8_t *obj = **(uint8_t ***)(iface + 32);
    int32_t x, y;
    Point pos;
    /* The third word preserves the gap before the interpolated color. */
    Color colors[3], out;
    Bar *first = &g->bars[0];
    Bar *second;
    register Bar *b BAR_REGISTER("$17");
    register char *title BAR_REGISTER("$5");
    int32_t innerWidth;
    int32_t totalWidth;
    int32_t previousWidth;
    int32_t previousTotal;
    BAR_ASSIGN(first, first);
    second = (Bar *)(iface + 148);
    pos.x = FIELD(12) + 7;
    pos.y = FIELD(16) + 6;
    x = FIELD(4);
    y = FIELD(8);

    if (!HIDDEN && FIELD(40) > 0) {
        int16_t *hp = *(int16_t **)(obj + 24);
        int a = hp[3];
        innerWidth = a / 12;
        {
            int h = hp[4];
            totalWidth = h / 3;
        }
        if (!innerWidth) {
            PULSE(second, 255, 0);
            BAR_MEMORY();
            title = D_8013C34C;
        } else {
            SET_COLOR(second, D_8010D16C);
            title = D_8013C350;
        }
    } else {
        totalWidth = 0;
        innerWidth = 0;
        title = 0;
    }
    {
        int x1 = first->x1, x0 = first->x0, x2 = second->x1;
        BAR_KEEP3(x1, x0, x2);
        previousWidth = x1 - x0;
        previousTotal = x2 - x0;
    }
    {
        register int32_t tmp BAR_REGISTER("$21");
        BAR_ASSIGN(tmp, previousWidth);
        previousWidth = tmp;
    }
    BAR_KEEP2(innerWidth, first);

    if (title) {
        int32_t id = g->ids[0];
        if (id != -1) {
            if (previousWidth > 0 && innerWidth == 0)
                g->ids[0] = TextReplaceString(id, title);
            else if (previousWidth == 0 && innerWidth > 0)
                g->ids[0] = TextReplaceString(g->ids[0], title);
        } else {
            BAR_RELEASE_A0();
            ADD_LABEL(0, title);
        }
    } else if (g->ids[0] != -1) {
        REMOVE_LABEL(0);
    }

    iAnimateBarBox(g->box[0], &pos.x, FIELD(40) > 0 && !HIDDEN);
    {
        register int tmp BAR_REGISTER("$21");
        BAR_ASSIGN(tmp, previousWidth);
        previousWidth = tmp;
    }
    if (innerWidth != previousWidth) {
        int32_t width;
        width = maximum(innerWidth, previousWidth - 5);
        width = minimum(width, previousWidth + 5);
        first->x1 = second->x0 = first->x0 + width;
        first->x3 = second->x2 = first->x2 + width;
        totalWidth = maximum(totalWidth, width);
    } else {
        {
            register int tmp BAR_REGISTER("$21");
            BAR_ASSIGN(tmp, previousWidth);
            previousWidth = tmp;
        }
        totalWidth = maximum(totalWidth, innerWidth);
    }
    if (totalWidth != previousTotal) {
        LIMIT(totalWidth, previousTotal);
        second->x1 = first->x0 + totalWidth;
        second->x3 = first->x2 + totalWidth;
    }

    /* The lower two bars have their own show and hide thresholds. */
    if (!gMultiPlayerFlag) {
        int32_t previousFourth, level;
        pos.x += 0; /* The retail point update writes both halfwords. */
        pos.y += 15;
        b = &g->bars[2];
        if (FIELD(40) > 0) {
            level = -1;
            if ((*(uint8_t **)(obj + 32))[0x580]) {
                int16_t *state = *(int16_t **)(obj + 20);
                if (state[0] >= 0) {
                    int v = minimum(state[31], 100);
                    level = ((int)((unsigned)v >> 31) + v) >> 1;
                }
            }
        } else
            level = -1;
        {
            unsigned int t;
            int x1 = b->x1;
            b->color = D_8010D170 | 0x28000000;
            t = ((uint8_t *)b)[15];
            BAR_MEMORY();
            {
                t |= 2;
                previousWidth = x1 - b->x0;
            }
            ((uint8_t *)b)[15] = t;
        }
        if (g->ids[1] == -1) {
            if (level >= 0) {
                ADD_LABEL(1, D_8013C354);
            }
        } else if (level < 0) {
            REMOVE_LABEL(1);
        }
        iAnimateBarBox(g->box[1], &pos.x, level != -1);
        if (level < 0)
            level = 0;
        if (level != previousWidth) {
            level = maxThird(level, previousWidth - 5);
            level = minimum(level, previousWidth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }

        level = 0;
        pos.x += 0; /* The retail point update writes both halfwords. */
        pos.y += 15;
        b = &g->bars[3];
        if (FIELD(40) > 0) {
            level = 50 - FIELD(96) * 50 / 4096;
            if (level < 3)
                level = 0;
            else if (level > 50)
                level = 50;
        }
        if (level >= 49) {
            PULSE(b, 0, 255);
        } else {
            SET_COLOR(b, D_8010D174);
        }
        previousFourth = b->x1 - b->x0;
        if (g->ids[2] == -1) {
            if (level > 0) {
                ADD_LABEL(2, D_8013C358);
            }
        } else if (!level) {
            REMOVE_LABEL(2);
        }
        iAnimateBarBox(g->box[2], &pos.x, level);
        if (level != previousFourth) {
            level = maxFourth(level, previousFourth - 5);
            level = minimum(level, previousFourth + 5);
            b->x1 = b->x0 + level;
            b->x3 = b->x2 + level;
        }
        FIELD(96) = 4096;
    }
#undef FIELD
#undef HIDDEN
#undef SET_COLOR
#undef ADD_LABEL
#undef REMOVE_LABEL
#undef LIMIT
#undef PULSE
}

/* SF3 unit: interface_update_pointers | iInterfaceUpdatePointers */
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

/* SF3 unit: interface_update | InterfaceUpdate */
/* Localized PAL version of src/recovered/interface_update.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* InterfaceUpdate: SF2 SYPHON.MAP name (same slot: after iPlaceTargetCursor; SF3 368 vs SF2 348 bytes - SF3 adds a mode 5
 * case). Per-frame update of both players' interfaces (gInterface[0..1]): target cursor (mode 1), radar, the owner's
 * weapon, countdown (+2952 record), markers; an animating interface (+108) skips the rest, otherwise the scope /
 * sniper doodads are updated by mode and the bars refreshed. iInterfaceModeFiveUpdate (0x80063224) is an AUTHORED
 * guess name for an SF3-only routine; the other callee names are the SF2 MAP names of the same call sites. */
void InterfaceUpdate(void)
{
    extern uint8_t *gInterface[];
    extern void iPlaceTargetCursor(uint8_t *iface);
    extern void iInterfaceUpdateRadar(uint8_t *iface);
    extern void WeaponUpdate(uint8_t *gobj);
    extern void iInterfaceCountdownUpdate(uint8_t *iface, uint8_t *cd);
    extern void iInterfaceUpdateMarkers(uint8_t *iface);
    extern void InterfaceAnimate(uint8_t *iface);
    extern void iInterfaceDoScope(uint8_t *iface);
    extern void iInterfaceModeFiveUpdate(uint8_t *iface);
    extern void InterfaceSetSniperDoodads(uint8_t *iface);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t i;

    for (i = 0; i < 2; i++) {
        uint8_t *iface = gInterface[i];
        uint8_t *owner;

        if (iface == NULL)
            continue;
        owner = **(uint8_t ***)(iface + 32);
        if (*(int32_t *)(iface + 104) == 1)
            iPlaceTargetCursor(iface);
        if (*(int32_t *)(iface + (2320 + PAL_HUD_SHIFT)) != 0)
            iInterfaceUpdateRadar(iface);
        if (*(int32_t *)(iface + 32) != 0 && owner != NULL)
            WeaponUpdate(owner);
        if (*(int32_t *)(iface + (3160 + PAL_HUD_SHIFT)) != 0)
            iInterfaceCountdownUpdate(iface, iface + (2952 + PAL_HUD_SHIFT));
        if (*(int32_t *)(iface + (740 + PAL_HUD_SHIFT)) != 0)
            iInterfaceUpdateMarkers(iface);
        if (*(int32_t *)(iface + 108) != 0) {
            InterfaceAnimate(iface);
            continue;
        }
        switch (*(int32_t *)(iface + 104)) {
        case 0:
        case 14:
            break;
        case 4:
            iInterfaceDoScope(iface);
            InterfaceSetSniperDoodads(iface);
            break;
        case 5:
            iInterfaceModeFiveUpdate(iface);
            break;
        case 6:
            InterfaceSetSniperDoodads(iface);
            break;
        }
        if (*(int32_t *)(iface + 32) != 0)
            iInterfaceUpdateBars(iface);
    }
}

/* SF3 unit: i_interface_countdown_display | iInterfaceCountdownDisplay */
/* Localized PAL version of src/recovered/i_interface_countdown_display.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iInterfaceCountdownDisplay: SF2 SYPHON.MAP name (SF2 source sf2_i_interface_countdown_display.c, adapted: SF3 passes
 * the countdown record separately and samples "over 1200 ticks" before regenerating the text). Regenerates the countdown
 * text and creates or replaces its string; up to 1200 ticks it is drawn at full alert intensity (192,80,96), otherwise in
 * the interface colour (the IR colour in mode 1). sf_interface_ir_color_80121e50 is an AUTHORED name (3 colour bytes at
 * gp+1304, the counterpart of SF2's authored sf_interface_ir_color_8011f12c). */
void iInterfaceCountdownDisplay(uint8_t *iface, uint8_t *cd)
{
    extern void iInterfaceCountdownGenerateString(uint8_t *iface, uint8_t *cd, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, uint8_t *owner, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, uint8_t r, uint8_t g, uint8_t b);
    extern uint8_t sf_interface_ir_color_80121e50[3];
    char text[16];
    uint8_t calm = *(uint32_t *)(cd + 196) > 1200;

    iInterfaceCountdownGenerateString(iface, cd, text);
    if (*(int32_t *)(cd + 192) != -1) {
        *(int32_t *)(cd + 192) = TextReplaceString(*(int32_t *)(cd + 192), text);
    } else {
        *(int32_t *)(cd + 192) = TextAddPersistentString(text, cd, 400, 400);
        TextSetStringJustification(*(int32_t *)(cd + 192), 0);
    }
    if (calm) {
        if (*(int32_t *)(cd + 212) != 2) {
            *(int32_t *)(cd + 212) = 2;
            if (*(int32_t *)(iface + 100) == 1)
                TextSetStringIntensity(*(int32_t *)(cd + 192), sf_interface_ir_color_80121e50[0] + 20,
                                       sf_interface_ir_color_80121e50[1] + 30, sf_interface_ir_color_80121e50[2] + 40);
            else
                TextSetStringIntensity(*(int32_t *)(cd + 192), iface[(3176 + PAL_HUD_SHIFT)], iface[(3177 + PAL_HUD_SHIFT)], iface[(3178 + PAL_HUD_SHIFT)]);
        }
    } else if (*(int32_t *)(cd + 212) != 0) {
        *(int32_t *)(cd + 212) = 0;
        TextSetStringIntensity(*(int32_t *)(cd + 192), 192, 80, 96);
    }
}

/* SF3 unit: interface_countdown_place | iInterfaceCountdownPlace */
/* Localized PAL version of src/recovered/interface_countdown_place.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* SF3 MAIN 0x8005DEF8. Own SF3 C reconstruction (main-a draft, 12 words off; closed by building the slide from 12 down,
 * a separate multiply step and one documented register hint for the final offset).
 * iInterfaceCountdownPlace: SF2 prototype SYPHON.MAP name (0x8005A360, shape ratio 0.918) (between iInterfaceCountdownDisplay and iInterfaceCountdownUpdate in both
 * games). Moves the countdown string (cd+192) to the interface's packed countdown anchor (+744: x in the low half, y in
 * the high half) relative to the client origin (+4/+8), sliding it down while the interface scrolls in (+40, 0..12). */
void iInterfaceCountdownPlace(uint8_t *iface, uint8_t *cd)
{
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t pos;
    /* Register hint (SF1-derived technique): retail keeps the slide offset in v0. */
    register int32_t off __asm__("$2");
    int32_t slide = 12;
    int32_t h = 68;
    slide -= *(int32_t *)(iface + 40);
    slide *= h;
    off = slide / 12 - 30;
    pos = *(int32_t *)(iface + (744 + PAL_HUD_SHIFT));
    TextMoveString_l(*(int32_t *)(cd + 192), (pos & 0xFFFF) + *(int32_t *)(iface + 4),
                     (pos >> 16) + off + *(int32_t *)(iface + 8));
}

/* SF3 unit: interface_start_countdown | InterfaceStartCountdown */
/* Localized PAL version of src/recovered/interface_start_countdown.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceStartCountdown: name from the SF2 prototype SYPHON.MAP. Starts the countdown display (+2952) of the given
 * interface, or of both gInterface entries when iface is NULL, through iInterfaceCountdownSetup (name is a GUESS). */
#include <stdint.h>

extern uint8_t *gInterface[];
extern void iInterfaceCountdownSetup(uint8_t *iface, uint8_t *countdown, int16_t x, int16_t y, int32_t time);

void InterfaceStartCountdown(uint8_t *iface, int32_t x, int32_t y, int32_t time)
{
    int i;

    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            uint8_t *it = gInterface[i];
            if (it != 0) {
                iInterfaceCountdownSetup(it, it + (2952 + PAL_HUD_SHIFT), x, y, time);
            }
        }
    } else {
        iInterfaceCountdownSetup(iface, iface + (2952 + PAL_HUD_SHIFT), x, y, time);
    }
}

/* SF3 unit: interface_countdown_abort | InterfaceCountdownAbort */
/* Localized PAL version of src/recovered/interface_countdown_abort.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_countdown_abort.c with SF3 interface offsets (+4); names from the SF2 SYPHON.MAP. */

void InterfaceCountdownAbort(char *iface)
{
    extern char *gInterface[];
    extern int TextIsStringShowing(int);
    extern void TextRemoveString(int);
    int i;
    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceCountdownAbort(gInterface[i]);
        }
        return;
    }
    if (TextIsStringShowing(*(int *)(iface + (0xc48 + PAL_HUD_SHIFT))))
        TextRemoveString(*(int *)(iface + (0xc48 + PAL_HUD_SHIFT)));
    *(int *)(iface + (0xc48 + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc4c + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc50 + PAL_HUD_SHIFT)) = -1;
    *(int *)(iface + (0xc54 + PAL_HUD_SHIFT)) = 0;
    *(int *)(iface + (0xc58 + PAL_HUD_SHIFT)) = 0;
}

/* SF3 unit: interface_countdown_reset | InterfaceCountdownReset */
/* Localized PAL version of src/recovered/interface_countdown_reset.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceCountdownReset: name by position from the SF2 prototype SYPHON.MAP (same 144-byte size).
 * NULL interface resets both players; a negative time aborts the countdown. Field offset is a guess. */
#include <stdint.h>
#include <stddef.h>
extern uint8_t *gInterface[];
extern void InterfaceCountdownAbort(uint8_t *iface);

void InterfaceCountdownReset(uint8_t *iface, int32_t time)
{
    int i;

    if (iface == NULL) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != NULL)
                InterfaceCountdownReset(gInterface[i], time);
        }
    } else if (time < 0) {
        InterfaceCountdownAbort(iface);
    } else {
        *(int32_t *)(iface + (3148 + PAL_HUD_SHIFT)) = time;
    }
}

/* SF3 unit: interface_countdown_get | InterfaceCountdownGet */
/* Localized PAL version of src/recovered/interface_countdown_get.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceCountdownGet: name by position from the SF2 prototype SYPHON.MAP; field names are guesses. */
#include <stdint.h>

int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + (3148 + PAL_HUD_SHIFT));
    *seconds = *(int32_t *)(iface + (3152 + PAL_HUD_SHIFT));
    return *(int32_t *)(iface + (3160 + PAL_HUD_SHIFT));
}

/* SF3 unit: i_interface_weapon_place | iInterfaceWeaponPlace */
/* Localized PAL version of src/recovered/i_interface_weapon_place.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* iInterfaceWeaponPlace: SYPHON.MAP name. Positions the weapon-menu sprite strip (+2736) and its name string (+2844):
 * the strip is centred on the client centre (+20) using the width of the current weapon's icon run (gWeaponInfo[w].+8
 * icons, 44-byte sprites from +2604) and slides in while the interface (+40, 0..12) scrolls; parked at x 400 when hidden. */
void iInterfaceWeaponPlace(uint8_t *iface)
{
    extern uint8_t gWeaponInfo[];
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t n = *(uint16_t *)(gWeaponInfo + *(int32_t *)(iface + (2604 + PAL_HUD_SHIFT)) * 36 + 8);
    int32_t k = *(int32_t *)(iface + 40);
    int32_t x;
    int32_t y;
    int32_t ox, oy;

    if (n > 0 && k > 0) {
        struct { int32_t pad; int16_t x; int16_t y; uint16_t w; uint8_t rest[34]; } *spr = (void *)(iface + (2608 + PAL_HUD_SHIFT));
        int32_t width;
        k = 12 - k;
        width = spr[n - 1].w + (spr[n - 1].x - spr[0].x);
        if (k != 0) {
            x = ((width + 22) * k) / 12;
            x += *(int32_t *)(iface + 20) - width / 2;
        } else {
            x = *(int32_t *)(iface + 20) - width / 2;
        }
    } else {
        x = 400;
    }
    y = *(int32_t *)(iface + 24) - 10;
    SpriteSetMultiXY((SfSpriteMulti *)(iface + (2740 + PAL_HUD_SHIFT)), x, y);
    { int32_t t = x - 18; ox = t + *(int32_t *)(iface + 4); }
    if (*(int32_t *)(iface + (2604 + PAL_HUD_SHIFT)) == 14)
        ox -= 12;
    oy = *(int32_t *)(iface + 8) + 3;
    TextMoveString_l(*(int32_t *)(iface + (2848 + PAL_HUD_SHIFT)), ox, y + oy);
}

/* SF3 unit: interface_weapon_display_update | InterfaceWeaponDisplayUpdate */
/* Localized PAL version of src/recovered/interface_weapon_display_update.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* InterfaceWeaponDisplayUpdate: SYPHON.MAP name. Rebuilds the weapon rounds string for the interface owner's current
 * weapon (+228 of its info; SF2 +204) and replaces the weapon rounds text (+2848; SF2 +2844) with it. */
void InterfaceWeaponDisplayUpdate(uint8_t *iface)
{
    extern void WeaponMakeRoundsString(int32_t owner, int32_t weapon, char *buf);
    extern int32_t TextReplaceString(int32_t handle, char *text);
    char buf[16];
    uint8_t *info = *(uint8_t **)(iface + 32);
    int32_t handle = *(int32_t *)(iface + (2848 + PAL_HUD_SHIFT));

    WeaponMakeRoundsString(*(int32_t *)info, *(int32_t *)(info + 228), buf);
    handle = TextReplaceString(handle, buf);
    *(int32_t *)(iface + (2848 + PAL_HUD_SHIFT)) = handle;
}

/* SF3 unit: interface_weapon_change | InterfaceWeaponChange */
/* Localized PAL version of src/recovered/interface_weapon_change.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_interface_weapon_change.c with SF3 field offsets/constants (2736->2740, 204->228, 2604->2608, 2600->2604, 2740->2744); names from the SF2 SYPHON.MAP. */

void InterfaceWeaponChange(char *iface)
{
    extern void SpriteHideMulti(int, char *);
    extern struct { char pad[8]; unsigned short count; unsigned short sprite; char pad2[24]; } gWeaponInfo[];
    extern void SpriteGetMulti(int, int, char *);
    extern void SpriteRecenterMulti(char *);
    extern void SpriteShowMulti(int, char *);
    extern void InterfaceWeaponDisplayUpdate(char *);
    extern void iInterfaceWeaponPlace(char *);
    char *multi = iface + (0xab4 + PAL_HUD_SHIFT);
    int weapon;
    unsigned short count;
    SpriteHideMulti(*(int *)(iface + 0x1c), multi);
    weapon = *(int *)(*(char **)(iface + 0x20) + 0xe4);
    *(int *)(iface + (0xa2c + PAL_HUD_SHIFT)) = weapon;
    count = gWeaponInfo[weapon].count;
    SpriteGetMulti(gWeaponInfo[weapon].sprite, count, iface + (0xa30 + PAL_HUD_SHIFT));
    *(int *)(iface + (0xab8 + PAL_HUD_SHIFT)) = count;
    SpriteRecenterMulti(multi);
    SpriteShowMulti(*(int *)(iface + 0x1c), multi);
    InterfaceWeaponDisplayUpdate(iface);
    iInterfaceWeaponPlace(iface);
}

/* SF3 unit: i_make_weapon_menu_sprites | iMakeWeaponMenuSprites */
/* Localized PAL version of src/recovered/i_make_weapon_menu_sprites.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* iMakeWeaponMenuSprites: name from the SF2 prototype SYPHON.MAP; gWeaponSpriteInfo (0x80132B78, 36-byte records)
 * and the sprite/menu layouts are GUESSES. The sprite count passed to SpriteCreateMulti is the clear-loop index,
 * as in retail (it equals the count when the loop ends). */
#include <stdint.h>
typedef struct { uint8_t pad0[36]; int32_t a; int32_t b; } SpriteTemp; /* 44 bytes */
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
typedef struct { uint16_t count; uint16_t id; uint8_t pad[32]; } WeaponSpriteInfo; /* 36 bytes */
extern WeaponSpriteInfo gWeaponSpriteInfo[];
extern int WeaponGetPreviousID(int owner, int weapon);
extern int WeaponGetNextID(int owner, int weapon);
extern SpriteTemp *SpriteGetTemporary(int count);
extern void SpriteGetMulti(int id, int count, SpriteTemp *sprites);
extern void SpriteCreateMulti(MenuSprite *sprite, int count, SpriteTemp *sprites);
extern void SpriteShowMulti(void *display, MenuSprite *sprite);
extern void SpriteSetMultiXY(MenuSprite *sprite, int x, int y);

void iMakeWeaponMenuSprites(uint8_t *iface)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + (2604 + PAL_HUD_SHIFT));
    uint8_t *info = *(uint8_t **)(iface + 32);
    int owner = *(int32_t *)info;
    int weapon = *(int32_t *)(info + 228);
    int i;
    int x;

    for (i = 2; i != -1; i--)
        weapon = WeaponGetPreviousID(owner, weapon);
    for (i = 0, x = -288; i < 7; i++, x += 96) {
        int count = gWeaponSpriteInfo[weapon].count;
        SpriteTemp *sprites = SpriteGetTemporary(count);
        int j;
        SpriteGetMulti(gWeaponSpriteInfo[weapon].id, count, sprites);
        for (j = 0; j < count; j++) {
            sprites[j].a = 0;
            sprites[j].b = 0;
        }
        SpriteCreateMulti(&menu->items[i], j, sprites);
        SpriteShowMulti(*(void **)(iface + 28), &menu->items[i]);
        SpriteSetMultiXY(&menu->items[i], x, *(int32_t *)(iface + 16) + 20);
        weapon = WeaponGetNextID(owner, weapon);
    }
}

/* SF3 unit: i_destroy_weapon_menu_sprites | iDestroyWeaponMenuSprites */
/* Localized PAL version of src/recovered/i_destroy_weapon_menu_sprites.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* iDestroyWeaponMenuSprites: name from the SF2 prototype SYPHON.MAP; menu layout is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
extern void SpriteHideMulti(void *display, MenuSprite *sprite);
extern void SpriteDisposeTemporary(void *temp);
extern void SpriteDestroyMulti(MenuSprite *sprite);

void iDestroyWeaponMenuSprites(uint8_t *iface)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + (2604 + PAL_HUD_SHIFT));
    int i;

    for (i = 0; i < 7; i++) {
        MenuSprite *s = &menu->items[i];
        SpriteHideMulti(*(void **)(iface + 28), s);
        SpriteDisposeTemporary(s->temp);
        SpriteDestroyMulti(s);
    }
}

/* SF3 unit: i_rotate_weapon_menu | iRotateWeaponMenu */
/* Localized PAL version of src/recovered/i_rotate_weapon_menu.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* iRotateWeaponMenu: name from the SF2 prototype SYPHON.MAP; iMakeWeaponMenuSprites (0x8005E63C) named by position. */
#include <stdint.h>
typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite; /* 12 bytes */
typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
extern void iDestroyWeaponMenuSprites(uint8_t *iface);
extern void iMakeWeaponMenuSprites(uint8_t *iface);
extern void SpriteSetMultiXY(MenuSprite *sprite, int x, int y);

void iRotateWeaponMenu(uint8_t *iface, int rot)
{
    WeaponMenu *menu = (WeaponMenu *)(iface + (2604 + PAL_HUD_SHIFT));
    int i;

    iDestroyWeaponMenuSprites(iface);
    iMakeWeaponMenuSprites(iface);
    for (i = 0; i < 7; i++) {
        int slot = i - 3;
        SpriteSetMultiXY(&menu->items[i], (slot + rot) * 96, *(int32_t *)(iface + 16) + 20);
    }
}

/* SF3 unit: interface_weapon_select | InterfaceWeaponSelect */
/* Localized PAL version of src/recovered/interface_weapon_select.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 MAIN 0x8005E8B8: ported from SF2 src/recovered/sf2_sweep_round12.c (InterfaceWeaponSelect) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: interface fields from +0x64 sit 4 bytes later, the gobj sub-object weapon/joystick fields are at +0xE4/+0xF4 (SF2 +0xCC/+0xDC) and the select-next/previous codes are 41/42 (SF2 35/36).
 * Renamed SF2-address labels: D_8011F144->D_80121E68. */
#include "sf2/recovered.h"

/* InterfaceWeaponSelect: Drives the HUD weapon-select menu: opens and closes it, scrolls the weapon sprites and commits the selected weapon. */
void InterfaceWeaponSelect(uint8_t *iface, int32_t open, int32_t dir)
{
    typedef struct { int16_t x; uint8_t rest[10]; } Spr;
    extern uint8_t D_80121E68[4];
    extern int32_t JoystickSetMode(uint8_t *joy, int32_t mode);
    extern void WeaponSelect(uint8_t *gobj, int32_t mode, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(uint8_t *iface);
    extern void SpriteHideMulti(uint8_t *display, uint8_t *multi);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iRotateWeaponMenu(uint8_t *iface, int32_t dir);
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iDeleteDoodads(uint8_t *iface);
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void InterfaceWeaponChange(uint8_t *iface);
    uint8_t *gobj = **(uint8_t ***)(iface + 0x20);
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4);
    uint8_t *m = iface + (0xA2C + PAL_HUD_SHIFT);
    int32_t state;
    int32_t d;
    int32_t n;
    int32_t weapon;
    int32_t ok;

    if ((int32_t)WeaponNumAvailable(gobj) < 2)
        return;
    if ((uint8_t)open && (*(int32_t *)(iface + (0xB24 + PAL_HUD_SHIFT)) == -5 ||
                          *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF4) + 8) != 6))
        *(int32_t *)(iface + (0xB7C + PAL_HUD_SHIFT)) = JoystickSetMode(joy, 6);
    if (*(int32_t *)(m + 0xF8) <= 0) {
        if (*(int32_t *)(iface + (0xCCC + PAL_HUD_SHIFT))) {
            ok = 1;
            goto have;
        }
        if (*(int32_t *)(iface + (0x102C + PAL_HUD_SHIFT))) {
            ok = 1;
            goto have;
        }
    }
    ok = *(int32_t *)(iface + 0x68) != 1;
have:
    if (ok) {
        state = *(int32_t *)(m + 0xF8);
        if (state <= 0) {
            if (!(uint8_t)open) {
            if (state < -4)
                return;
            WeaponSelect(gobj, 41, 0);
            *(int32_t *)m = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
            InterfaceWeaponDisplayUpdate(iface);
            *(int32_t *)(m + 0xF8) = -5;
            if (*(int32_t *)(m + 0x150) != 6)
                *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
            return;
            }
            if (state < 0)
                *(int32_t *)(m + 0xF8) = state + 1;
            return;
        }
        open = 0;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state >= 0) {
        if ((uint8_t)open) {
            if (state == 0) {
                EGSDisplayBuildLineF(iface + (0xCCC + PAL_HUD_SHIFT), 0x808080, ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 8) << 16) | 0xC8);
                EGSDisplayBuildLineF(iface + (0xCE4 + PAL_HUD_SHIFT), 0x808080, ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xFF38,
                                     ((*(int32_t *)(iface + 0x10) + 32) << 16) | 0xC8);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0xCCC + PAL_HUD_SHIFT));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0xCE4 + PAL_HUD_SHIFT));
                EGSDisplayBuildPoly4F(iface + (0x102C + PAL_HUD_SHIFT), 0x503028, ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 10) << 16) | 0xC8,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xFF38,
                                      ((*(int32_t *)(iface + 0x10) + 31) << 16) | 0xC8);
                EGSDisplayBuildPoly4F(iface + (0x104C + PAL_HUD_SHIFT), 0x503028, ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 7) << 16) | 0x30,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0xFFD0,
                                      ((*(int32_t *)(iface + 0x10) + 34) << 16) | 0x30);
                iface[(0x103B + PAL_HUD_SHIFT)] |= 2;
                iface[(0x105B + PAL_HUD_SHIFT)] |= 2;
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0x102C + PAL_HUD_SHIFT));
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), iface + (0x104C + PAL_HUD_SHIFT));
                SpriteHideMulti(*(uint8_t **)(iface + 0x1C), iface + (0xAB4 + PAL_HUD_SHIFT));
                iMakeWeaponMenuSprites(iface);
                *(int32_t *)(m + 0xF4) = TextReplaceString(*(int32_t *)(m + 0xF4), D_80121E68);
            }
            if (*(int16_t *)(m + 0x120) != 0) {
                d = *(int16_t *)(m + 0x120);
                if ((uint32_t)(d + 32) > 64)
                    d >>= 2;
                else
                    d >>= 1;
                if (d == 0) {
                    d = -1;
                    if (*(int16_t *)(m + 0x120) > 0)
                        d = 1;
                }
                for (n = 0; n < 7; n++)
                    SpriteSetMultiXY((SfSpriteMulti *)(m + 0xFC + n * 12), ((Spr *)(m + 0xFC))[n].x - d,
                                     *(int32_t *)(iface + 0x10) + 20);
            }
            if (dir != 0) {
                for (n = dir; n > 0; n--)
                    WeaponSelect(gobj, 41, 1);
                for (; n < 0; n++)
                    WeaponSelect(gobj, 42, 1);
                iRotateWeaponMenu(iface, dir);
            }
        } else if (state > 0) {
            iDestroyWeaponMenuSprites(iface);
            iDeleteDoodads(iface);
        }
    }
    if ((uint8_t)open) {
        *(int32_t *)(m + 0xF8) += 1;
        return;
    }
    state = *(int32_t *)(m + 0xF8);
    if (state < -4)
        return;
    if (state < 2) {
        WeaponSelect(gobj, 41, 0);
    } else {
        weapon = *(int32_t *)(*(uint8_t **)(iface + 0x20) + 0xE4);
        if (weapon != *(int32_t *)m) {
            WeaponReload(gobj, weapon);
            CASRequestAction(*(int16_t *)(gobj + 2), 38);
        }
    }
    *(int32_t *)(m + 0xF8) = -5;
    InterfaceWeaponChange(iface);
    if (*(int32_t *)(m + 0x150) != 6)
        *(int32_t *)(m + 0x150) = JoystickSetMode(joy, *(int32_t *)(m + 0x150));
}

/* SF3 unit: interface_animate_fade | iAnimateFade */
/* Localized PAL version of src/recovered/interface_animate_fade.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 MAIN 0x80062B00: ported from SF2 src/recovered/sf2_sweep_round13.c (sf_func_80060798) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 layout: the object fields at +0x50/+0x60 and the poly block at +0xC5C sit 4 bytes later (+0x54/+0x64/+0xC60) and the busy test is mode 12 (SF2 11). */
#include "sf2/recovered.h"

/* iAnimateFade: Steps an object's animate factor; while a slot or timer is busy it reports whether state 11 is active, otherwise it adds or removes the object's 16th display poly (a rectangle 22x18 around its bounds) and sets the poly's grey shade from the factor. */
int32_t iAnimateFade(uint8_t *obj, uint8_t arg1) {
    int32_t iModifyAnimateFactor(int32_t, int32_t *);
    uint8_t *base;
    uint8_t *p;
    int32_t i;
    int32_t level;
    int32_t shade;

    base = obj + (0xC60 + PAL_HUD_SHIFT);
    if (*(int32_t *)(obj + 0x54) < 0) {
        for (i = 16; i < 17; i++) {
            if (*(int32_t *)(base + i * 0x20 + 0x3CC) != 0) {
                goto busy;
            }
        }
        if (*(int32_t *)(obj + 0x28) > 0) {
            goto busy;
        }
    }
    if ((uint8_t)iModifyAnimateFactor(arg1, (int32_t *)(obj + 0x54)) == 0) {
        return 0;
    }
    level = *(int32_t *)(obj + 0x54);
    if (arg1 != 0) {
        if (*(int32_t *)(base + 0x5CC) == 0) {
            for (i = 16; i < 17; i++) {
                int32_t x0, y0, x1, y1;
                p = base + 0x3CC + i * 0x20;
                *(int16_t *)(p + 6) = 2;
                *(int16_t *)(p + 4) = 0;
                x0 = *(int32_t *)(obj + 0xC) - 22;
                y0 = *(int32_t *)(obj + 0x10) - 18;
                x1 = *(int32_t *)(obj + 0x14) + 22;
                y1 = *(int32_t *)(obj + 0x18) + 18;
                *(int32_t *)(p + 0x10) = (x0 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x14) = (x1 & 0xFFFF) | (y0 << 16);
                *(int32_t *)(p + 0x18) = (x0 & 0xFFFF) | (y1 << 16);
                *(int32_t *)(p + 0x1C) = (x1 & 0xFFFF) | (y1 << 16);
                EGSDisplayAddPoly(*(uint8_t **)(obj + 0x1C), p);
            }
        }
    } else if (level < 0) {
        for (i = 16; i < 17; i++) {
            p = base + 0x3CC + i * 0x20;
            *(int16_t *)(p + 6) = 4;
            if (*(int32_t *)p != 0) {
                EGSDisplayDeletePoly(*(SfAddress *)(obj + 0x1C), p);
            }
        }
        return 0;
    }
    shade = (level << 8) / 12;
    if (shade >= 256) {
        goto opaque;
    }
    {
        uint8_t c = shade;
        *(int32_t *)(base + 0x5D8) = (c << 16) | (c << 8) | c | 0x28000000;
    }
    *(uint8_t *)(base + 0x5DB) |= 2;
    goto done;
busy:
    return *(int32_t *)(obj + 0x64) == 12;
opaque:
    *(int32_t *)(base + 0x5D8) = 0x28000000;
done:
    return 1;
}

/* SF3 unit: interface_add_message_window | iInterfaceAddMessageWindow */
/* Localized PAL version of src/recovered/interface_add_message_window.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>

extern int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height);
extern uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet);

int32_t iInterfaceAddMessageWindow(char *iface)
{
    int32_t x, y, window, left, top, raise, right;

    right = *(int32_t *)(iface + 0x14);
    left = *(int32_t *)(iface + 0x0c);
    x = (right + left - 210) / 2;
    raise = x < left;
    top = *(int32_t *)(iface + 0x08) - 8;
    y = *(int32_t *)(iface + 0x18) + top;
    if (raise)
        y -= 20;
    x += *(int32_t *)(iface + 4);
    window = TextAddWindow(x, y, 210, 60);
    TextSetWindowBackground(window, (uint8_t *)iface + (0x2c4 + PAL_HUD_SHIFT));
    *(int32_t *)(iface + (0x2c0 + PAL_HUD_SHIFT)) = window;
    return window;
}

/* SF3 unit: interface_message | InterfaceMessage */
/* Localized PAL version of src/recovered/interface_message.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_interface_message.c: gInterface uses an
 * incomplete type here (absolute addressing) and the window field moved to +0x2c0. Names from the SF2 SYPHON.MAP. */
int InterfaceMessage(char *iface, char *text, int width)
{
    extern char *gInterface[];
    extern int iInterfaceAddMessageWindow(char *);
    extern int strlen();
    extern int TextAddString(int, char *, int, int);
    int window;
    if (iface == 0)
        iface = gInterface[0];
    window = *(int *)(iface + (0x2c0 + PAL_HUD_SHIFT));
    if (window == -1)
        window = iInterfaceAddMessageWindow(iface);
    if (width == 0)
        width = strlen(text) * 2 + 24;
    return TextAddString(window, text, width, 0);
}

/* SF3 unit: interface_add_marker | InterfaceAddMarker */
/* Localized PAL version of src/recovered/interface_add_marker.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* InterfaceAddMarker: ported from SF2 src/recovered/sf2_sweep_round10.c (SF2 0x80061464, 556 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x80063900 twin; SF3 moves the interface marker list and line
 * width four bytes on (0x2E0 -> 0x2E4, 0xC64 -> 0xC68). */
#include "sf2/recovered.h"

/* InterfaceAddMarker: Adds an on-screen interface marker: reuses or picks a free marker slot, fills its type, target and text, and refreshes both interfaces. */
int32_t InterfaceAddMarker(uint8_t *iface, int32_t type, int32_t str, int32_t dur) {
    typedef struct { int32_t str; int32_t type; uint8_t lines[48]; } Mk;
    extern uint8_t gInterface[];
    extern int32_t D_8011F14C;
    extern int32_t TextIsStringShowing();
    extern int32_t TextReplaceString();
    extern void TextChangeStringDuration();
    extern int32_t TextAddMovableString();
    extern void iCreateLines();
    extern void iInterfaceUpdateMarkers(uint8_t *hud);
#define MK ((Mk *)(gInterface + 0x220))
#define IF ((uint8_t **)gInterface)
    Mk *m;
    int32_t i;
    int32_t start;

    if (iface == 0) {
        iface = IF[0];
    }
    {
    int32_t k;
    for (k = 0; k < 6; k++) {
        Mk *p = &MK[k];
        if (type == p->type && EGSListFind(iface + (0x2E4 + PAL_HUD_SHIFT), 0, (uint32_t)p) != 0) {
            if (TextIsStringShowing(p->str) != 0) {
                str = TextReplaceString(p->str, str);
                TextChangeStringDuration(str, dur);
                p->str = str;
                return str;
            }
        }
    }
    }
    str = TextAddMovableString(str, dur);
    if (str != -1) {
        start = D_8011F14C;
        m = &MK[start];
        while (m->type != 0) {
            if (TextIsStringShowing(m->str) == 0) {
                break;
            }
            if (++D_8011F14C >= 6) {
                D_8011F14C = 0;
            }
            m = &MK[D_8011F14C];
            if (D_8011F14C == start) {
                TextChangeStringDuration(m->str, 0);
                for (i = 0; i < 2; i++) {
                    if (IF[i] != 0) {
                        iInterfaceUpdateMarkers(IF[i]);
                    }
                }
                break;
            }
        }
        m->str = str;
        m->type = type;
        EGSListAdd((SfAddress *)(iface + (0x2E4 + PAL_HUD_SHIFT)), (uint32_t)m);
        iCreateLines(m->lines, 2, *(int32_t *)(iface + (0xC68 + PAL_HUD_SHIFT)), 0, 0);
        if (++D_8011F14C >= 6) {
            D_8011F14C = 0;
        }
    }
    return str;
#undef MK
#undef IF
}

/* SF3 unit: interface_move_marker | iInterfaceMoveMarker */
/* Localized PAL version of src/recovered/interface_move_marker.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/interface_move_marker.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"
#include "sf3/interface_markers.h"

#ifdef SF_PS1_MATCHING
#define MARKER_REGISTER(reg) __asm__(reg)
#define MARKER_KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define MARKER_STACK_WORD(word) __asm__ ("" : "=m"(word))
#else
#define MARKER_REGISTER(reg)
#define MARKER_KEEP(value) ((void)0)
#define MARKER_STACK_WORD(word) ((word) = 0)
#endif

/* Project an object marker, attach the two leader segments and clamp
 * the caption to the HUD. Layouts describe only the fields used here. */
void iInterfaceMoveMarker(void *hud, void *marker)
{
    typedef struct {
        int32_t x, y, z, pad;
    } V;
    typedef struct {
        int16_t rotation[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        void *first;
        uint8_t pad[8];
        Mat *frame;
        V *box;
        int32_t pad2;
        Mat **bones;
    } Anim;
    typedef struct {
        int16_t pad, id;
        int32_t ref;
        Anim *anim;
        uint8_t pad2[16];
        int32_t *flags;
        uint8_t pad3[6];
        uint8_t type;
    } Obj;
    typedef struct {
        int32_t id;
        Obj *object;
        uint32_t lines[12];
    } Marker;
    typedef struct {
        int32_t pad, x, y, left, top, right, bottom;
        void *display;
        uint8_t *player;
        uint8_t data[(3140 + PAL_HUD_SHIFT)];
        uint8_t r, g, b;
    } Hud;
    extern Obj *gPlayerInfo, *sf_gPlayer2Info;
    extern uint8_t *gameObjectsModelInfo;
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern uint32_t TextStringRect(uint32_t, void *);
    extern uint32_t TextChangeStringDuration(uint32_t, uint32_t);
    extern void EGSDisplaySetupTransformWorldToScreen(char *);
    extern void EGSDisplayTransformWorldToScreen(int32_t *, int32_t *);
    extern void ObjectIDGetPosition(int16_t, int32_t *);
    extern void TextSetStringJustification(uint32_t, uint32_t);
    extern int32_t EGSDisplayAddPoly(uint8_t *, uint8_t *);
    extern void TextMoveString(uint32_t, int32_t, int32_t);
#define h ((Hud *)hud)
#define m ((Marker *)marker)
#define PACK(x, y) (((x) & 65535) | ((uint32_t)(-(y)) << 16))
    V a, b, c, label;
    Obj *obj = m->object;
    int32_t human = 0;
    int16_t *r;
    int32_t w, height;
    int32_t line, offset;
    uint32_t *p, *q;
    TextSetStringIntensity(m->id, h->r, h->g, h->b);
    r = (int16_t *)(uintptr_t)TextStringRect(m->id, NULL);
    w = r[2];
    height = r[3];
    /* Keep the two comparisons at the same source location for GCC 2.7. */
    {
        int isPlayer;
#define CHECK_PLAYERS()                               \
        if (obj == gPlayerInfo) {                     \
            isPlayer = 1;                             \
        } else {                                      \
            if (obj == sf_gPlayer2Info) {             \
                isPlayer = 1;                         \
                MARKER_KEEP(isPlayer);                \
            } else {                                  \
                isPlayer = 0;                         \
            }                                         \
        }
        CHECK_PLAYERS()
#undef CHECK_PLAYERS
        if (isPlayer)
            goto actor;
    }
    if (**(uint8_t **)(gameObjectsModelInfo + 20 * *(int32_t *)(gameObjectsInfo + obj->id * 76) + 4)) {
        if (obj->type == 2) {
            if (!(*obj->flags & 128)) {
                TextChangeStringDuration(m->id, 0);
                return;
            }
        actor:
            {
                Mat *frame = obj->anim->bones[14];
                b.x = frame->x;
                b.y = frame->y;
                b.z = frame->z;
                b.y = -b.y;
                frame = obj->anim->bones[0];
                a.x = frame->x;
                a.y = frame->y;
                a.z = frame->z;
                a.y = -a.y;
                a.x -= frame->rotation[1] / 128;
                a.y += frame->rotation[4] / 128;
                a.z -= frame->rotation[7] / 128;
                human = 1;
            }
        } else {
            Anim *anim = obj->anim;
            void *camera = **(void ***)(h->player + 248);
            V *box;
            Mat *frame;
            if (!anim->first) {
                m->lines[4] = m->lines[5] = 0x04000400;
                m->lines[10] = m->lines[11] = 0x04000400;
                return;
            }
            box = anim->box;
            a.x = b.x = (box[0].x + box[1].x) / 2;
            a.y = -box[0].y;
            b.y = -box[1].y;
            a.z = b.z = (box[0].z + box[1].z) / 2;
            EGSFrameTransformVector((uint32_t *)&a, (const SfFrame *)obj->anim->frame, NULL,
                                    (uint32_t *)&a);
            EGSFrameTransformVector((uint32_t *)&b, (const SfFrame *)obj->anim->frame, NULL,
                                    (uint32_t *)&b);
            EGSDisplaySetupTransformWorldToScreen(camera);
            frame = obj->anim->frame;
            c.x = frame->x;
            c.y = frame->y;
            c.z = frame->z;
            c.y = -c.y;
            a.x = c.x + a.x;
            a.y = c.y + a.y;
            a.z = c.z + a.z;
            b.x = c.x + b.x;
            b.y = c.y + b.y;
            b.z = c.z + b.z;
        }
        EGSDisplayTransformWorldToScreen(&a.x, &a.x);
        EGSDisplayTransformWorldToScreen(&b.x, &b.x);
    } else {
        ObjectIDGetPosition(obj->id, &a.x);
        EGSDisplayTransformWorldToScreen(&a.x, &a.x);
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
    }
    /* In retail the offscreen path reads this incoming stack word.
     * Host code uses zero for the offscreen horizontal offset. */
    MARKER_STACK_WORD(label.x);
    if (a.z > 0 || b.z > 0) {
        int32_t depth = b.z;
        if (depth < a.z)
            depth = a.z;
        a.z = b.z = depth;
        if (human) {
            c.x = a.x;
            c.y = a.y;
            c.z = a.z;
        } else {
            c.x = a.x + b.x;
            c.y = a.y + b.y;
            c.z = a.z + b.z;
            c.x /= 2;
            c.y /= 2;
            c.z /= 2;
        }
        label.y = c.y + 8;
        label.y = label.y > h->top ? label.y : h->top;
        label.y = label.y < h->bottom - 8 ? label.y : h->bottom - 8;
        {
            int32_t span = w + 8;
            if (h->right < c.x + span) {
                register int32_t space MARKER_REGISTER("$16");
                register int32_t start MARKER_REGISTER("$2") = c.x - 8;
                label.x = h->right;
                space = h->right - start;
                offset = 6 * space / (w + 16);
                if (offset < 0)
                    offset = 0;
                line = w * space / (w + 16);
                if (line < 0)
                    line = 0;
                line = h->right - line;
                TextSetStringJustification(m->id, 1);
            } else {
                TextSetStringJustification(m->id, -1);
                if (c.x + 8 < h->left)
                    label.x = h->left;
                else
                    label.x = c.x + 8;
                line = label.x;
                offset = 6;
            }
        }
        m->lines[3] = m->lines[9] = ((uint32_t)h->b << 16) | (h->g << 8) | h->r | 0x40000000;
        m->lines[4] = PACK(c.x, c.y);
        m->lines[5] = PACK(line, label.y);
        m->lines[10] = PACK(line + offset, label.y);
        {
            int32_t endX = line - 6;
            m->lines[11] = PACK(endX + offset, label.y);
        }
        p = m->lines;
        q = p + 6;
        if (!*p) {
            EGSDisplayAddPoly(h->display, (uint8_t *)p);
            EGSDisplayAddPoly(h->display, (uint8_t *)q);
        }
        label.y += height;
    } else {
        /* Retail leaves the horizontal coordinate in its stack slot
         * when moving the caption below the screen. */
        label.y = 300;
        p = m->lines;
        if (*p) {
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)h->display, (uint8_t *)p);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)h->display, (uint8_t *)(p + 6));
        }
    }
    TextMoveString(m->id, (uint32_t)label.x + h->x, -label.y + h->y);
#undef PACK
#undef h
#undef m
}

#undef MARKER_STACK_WORD
#undef MARKER_KEEP
#undef MARKER_REGISTER

/* SF3 unit: interface_update_markers | iInterfaceUpdateMarkers */
/* Localized PAL version of src/recovered/interface_update_markers.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/sf2_interface_update_markers.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"
#include "sf3/interface_markers.h"

#ifdef SF_PS1_MATCHING
#define MARKER_REGISTER(reg) __asm__(reg)
#define MARKER_KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#else
#define MARKER_REGISTER(reg)
#define MARKER_KEEP(value) ((void)0)
#endif

/* Update marker visibility and blend the current player's flashing HUD colors. */
void iInterfaceUpdateMarkers(uint8_t *hud)
{
    typedef union {
        int32_t packed;
        uint8_t component[4];
    } Color;
    typedef struct {
        int32_t text, playerId;
        uint32_t firstPoly[6], secondPoly[6];
    } Marker;
    typedef struct Link {
        Marker *marker;
        struct Link *previous, *next;
    } Link;
    typedef struct {
        int32_t id;
        uint8_t pad004[244];
        void **camera;
        uint8_t pad0fc[692];
        uint8_t hidden;
    } Player;
    typedef struct {
        uint8_t pad000[28];
        void *display;
        Player *player;
        uint8_t pad024[4];
        int32_t active;
        uint8_t pad02c[(696 + PAL_HUD_SHIFT)];
        Link *markers;
        uint8_t pad2e8[2424];
        Color palette[3];
    } Interface;
    struct {
        Color flash, normal, spare[2], blend, unused1;
        Color savedSecondary, unused2, savedMain, unused3, savedAccent, unused4;
    } colors;
    extern void EGSDisplaySetupTransformWorldToScreen(char *);
    extern uint32_t TextIsStringShowing(uint32_t);
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    Interface *interface = (Interface *)hud;
    Link *link;
    Link *next;
    Marker *marker;
    int32_t visible;
    register int32_t currentPlayer MARKER_REGISTER("$22");
    int32_t first;
    int32_t second;
    register uint8_t *colorOut MARKER_REGISTER("$21");
    register Color *palette MARKER_REGISTER("$20");
    int32_t weight;

#define BLEND_COLOR(last) do {                                         \
        register int32_t full MARKER_REGISTER("$10") = 256;            \
        register int32_t otherWeight MARKER_REGISTER("$9");            \
        uint8_t *out;                                                  \
        uint8_t *base;                                                 \
        uint8_t *from;                                                 \
        uint8_t *end;                                                  \
        otherWeight = full - weight;                                   \
        out = colorOut;                                                \
        from = colors.normal.component;                                \
        base = colors.flash.component;                                 \
        end = (last ? out : colorOut) + 3;                             \
        colors.blend.component[3] = 0;                                 \
        do {                                                           \
            register int32_t component MARKER_REGISTER("$2") = *base;  \
            register int32_t bright MARKER_REGISTER("$6");             \
            register int32_t ordinary MARKER_REGISTER("$11");          \
            bright = weight * component;                               \
            component = *from;                                         \
            ordinary = otherWeight * component;                        \
            ++base;                                                    \
            component = (bright + ordinary) >> 8;                      \
            MARKER_KEEP(component);                                    \
            *out++ = component;                                        \
            if ((int32_t)(uintptr_t)out >= (int32_t)(uintptr_t)end)    \
                break;                                                 \
            ++from;                                                    \
        } while (1);                                                   \
    } while (0)

    link = interface->markers;
    if (interface->player)
        EGSDisplaySetupTransformWorldToScreen(*interface->player->camera);
    if (!link)
        return;
    colorOut = colors.blend.component;
    while (link) {
        register int32_t markerOwner MARKER_REGISTER("$4");
        int32_t showing;
        marker = link->marker;
        showing = TextIsStringShowing(marker->text);
        markerOwner = marker->playerId;
        currentPlayer = markerOwner == interface->player->id;
        visible = showing;
        if (currentPlayer) {
            register int32_t color MARKER_REGISTER("$10");
            int32_t phase;
            if (!visible)
                goto fade;
            palette = interface->palette;
            MARKER_KEEP(palette);
            color = 255;
            colors.flash.packed = color;
            color = interface->palette[1].packed;
            MARKER_KEEP(color);
            phase = gSystemTick[0];
            colors.savedSecondary.packed = color;
            colors.normal.packed = color;
            color = interface->palette[0].packed;
            colors.savedMain.packed = color;
            color = interface->palette[2].packed;
            colors.savedAccent.packed = color;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = gSystemTick[0];
            color = 255;
            colors.flash.packed = color;
            color = colors.savedMain.packed;
            colors.normal.packed = color;
            first = colors.blend.packed;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = gSystemTick[0];
            color = 255;
            colors.flash.packed = color;
            color = colors.savedAccent.packed;
            colors.normal.packed = color;
            second = colors.blend.packed;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(1);
            iInterfaceHUDColor((uint8_t *)interface, first, second, colors.blend.packed);
            color = colors.savedSecondary.packed;
            palette[1].packed = color;
            color = colors.savedMain.packed;
            palette[0].packed = color;
            color = colors.savedAccent.packed;
            palette[2].packed = color;
        }
        if (visible && interface->active >= 0) {
            if (!currentPlayer || interface->player->hidden)
                goto show;
        }
fade:
        TextSetStringIntensity(marker->text, 0, 0, 0);
        if (marker->firstPoly[0]) {
            register uint32_t *poly MARKER_REGISTER("$16") = marker->firstPoly;
            MARKER_KEEP(poly);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)interface->display, (uint8_t *)poly);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)interface->display, (uint8_t *)marker->secondPoly);
        }
        next = link->next;
        if (!visible) {
            if (currentPlayer) {
                iInterfaceHUDColor((uint8_t *)interface, interface->palette[1].packed,
                            interface->palette[0].packed, interface->palette[2].packed);
            }
            marker->playerId = 0;
            marker->text = -1;
            EGSListRemove((SfAddress *)&interface->markers, (SfListNode *)link);
        }
        link = next;
        continue;
show:
        TextSetStringIntensity(marker->text, 128, 128, 128);
        iInterfaceMoveMarker(interface, marker);
        link = link->next;
    }
#undef BLEND_COLOR
}

#undef MARKER_KEEP
#undef MARKER_REGISTER

