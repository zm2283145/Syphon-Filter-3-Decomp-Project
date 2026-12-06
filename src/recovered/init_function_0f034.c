/* SF3 retail BIN/INIT.OVL +0xF034..+0xF108: InitFunction_0F034 (212 bytes); the assembler pads its .text to 224 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* InitFunction_0F034 (offset placeholder; SF2 InitFunction_0EDC0): camera lens setup after CameraInit. Renamed labels: D_8011F04C->D_80121D44, D_80158BEC->D_8015EC60, func_80167510->CameraInit. */
/* InitFunction_0F034: Camera lens setup after CameraInit: copies the default 16-byte vector at 0x80158BEC twice and calls 0x80167510 with the projection distance rcos(0x19D) * 192 / rsin(0x19D), the table at 0x8011F04C, 0 and 2400. */
void InitFunction_0F034(void)
{
    typedef struct { int32_t v[4]; } Q;
    extern Q D_8015EC60;
    extern int32_t D_80121D44;
    extern int32_t rsin(int32_t a);
    extern void CameraInit(Q *a, Q *b, int32_t c, int32_t *d, int32_t e, int32_t f);
    Q a, b;
    int32_t s;

    a = D_8015EC60;
    b = D_8015EC60;
    s = rcos(0x19D);
    CameraInit(&a, &b, s * 192 / rsin(0x19D), &D_80121D44, 0, 0x960);
}
