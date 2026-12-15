/* SF3 unit: egs_device_graphics_init | EGSDeviceGraphicsInit */
/* PAL adaptation of src/recovered/egs_device_graphics_init.c. Address notes below refer to US. */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsdevice_graphics_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int EGSDeviceGraphicsInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern short sf3_GsDISPENV_screen[];
    extern void GsInit3D(void);
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
        sf3_GsDISPENV_screen[1] = 24;
        sf3_GsDISPENV_screen[3] = height - 2;
        GsInit3D();
        gScreenWidth = width;
        gScreenHeight = height;
        mColorMode = mode;
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}

