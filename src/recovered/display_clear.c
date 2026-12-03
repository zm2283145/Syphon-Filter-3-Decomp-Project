#include <stdint.h>

/* Names are SF2 prototype SYPHON.MAP / PsyQ libgpu names. */
typedef struct SfRect16 {
    int16_t x, y, w, h;
} SfRect16;

extern void EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height);
extern int32_t ClearImage(SfRect16 *rect, uint8_t r, uint8_t g, uint8_t b);
extern int32_t DrawSync(int32_t mode);

int32_t EGSDisplayClear(void)
{
    SfRect16 rect;
    uint16_t width, height;
    EGSDeviceGraphicsGetResolution(&width, &height);
    rect.y = 0;
    rect.x = 0;
    rect.w = width;
    rect.h = height * 2;
    ClearImage(&rect, 0, 0, 0);
    return DrawSync(0);
}