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
