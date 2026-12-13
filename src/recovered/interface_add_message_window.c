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
    TextSetWindowBackground(window, (uint8_t *)iface + 0x2c4);
    *(int32_t *)(iface + 0x2c0) = window;
    return window;
}
