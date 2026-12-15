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
