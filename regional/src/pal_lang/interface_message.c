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
