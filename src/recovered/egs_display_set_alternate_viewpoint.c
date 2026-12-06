#include "sf3/recovered.h"

/* SF3 MAIN 0x8001778C (556 bytes). EGSDisplaySetAlternateViewpoint: SF2 prototype SYPHON.MAP name (0x800172A0,
 * opcode-shape ratio 1.000 with the prototype body of that name). Own SF3 reconstruction. Mirrors the view matrix
 * (negates its first and third columns, m[i][0] and m[i][2]), clears the alternate-view flag at 0x801235B0 and copies the
 * matrix into the view record behind it, sets the view (GsSetView2 on 0x801228E4) and the GTE (EGSDisplaySetupGTE with
 * the identity matrix) and saves GsWSMATRIX to 0x80123600; then undoes the mirror, sets the view again and saves the
 * plain GsWSMATRIX to 0x80123640. The flag and the view matrix are one record (flag at +0, matrix at +4), which keeps
 * retail's per-access address forms. The data record names are placeholders (sf_*). */
void EGSDisplaySetAlternateViewpoint(void *view)
{
    typedef struct SfAltMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfAltMatrix;
    typedef struct SfAltView { int32_t flag; SfAltMatrix view; } SfAltView;
    extern SfAltView sf_view_flag_801235B0;
    extern uint8_t sf_view_801228E4[];
    extern SfAltMatrix sf_ws_matrix_80123600;
    extern SfAltMatrix sf_ws_matrix_80123640;
    extern SfAltMatrix GsWSMATRIX;
    extern void GsSetView2(void *view);
    extern void EGSDisplaySetupGTE(void *matrix);
    extern uint8_t gEGSIdentityMatrix[];
    SfAltMatrix *m = view;

    sf_view_flag_801235B0.flag = 0;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    sf_view_flag_801235B0.view = *m;
    GsSetView2(sf_view_801228E4);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
    sf_ws_matrix_80123600 = GsWSMATRIX;
    m->m[0][2] = -m->m[0][2];
    m->m[1][2] = -m->m[1][2];
    m->m[2][2] = -m->m[2][2];
    m->m[0][0] = -m->m[0][0];
    m->m[1][0] = -m->m[1][0];
    m->m[2][0] = -m->m[2][0];
    sf_view_flag_801235B0.view = *m;
    GsSetView2(sf_view_801228E4);
    sf_ws_matrix_80123640 = GsWSMATRIX;
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}
