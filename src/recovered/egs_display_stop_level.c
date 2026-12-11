#include "sf3/recovered.h"

typedef struct {
    uint8_t pad[480];
} Camera;

void EGSDisplayStopLevel(void)
{
    extern volatile uint16_t displayFlags;
    extern volatile uint16_t monitorCount;
    extern volatile uint8_t displayDirty;
    extern void *volatile displayTarget, *volatile displayBuffer;
    extern void *volatile displayCamera, *volatile displayQueue;
    extern volatile uint16_t displayDrawMode;
    extern void *volatile displayOrderingTable;
    extern Camera displayMonitors[];
    uint32_t framePadding[2];
    uint16_t oldFlags = displayFlags;
    register int count __asm__("$2");
    register int monitor __asm__("$17");
    register Camera *camera __asm__("$16");

    /* Preserve the native split prologue and its stack reservation. */
    __asm__ ("" : "=r"(oldFlags), "=m"(framePadding[0]) : "0"(oldFlags) : "$17");
    displayFlags = oldFlags & 0xffce;
    displayFlags = oldFlags & 0xff0e;
    count = monitorCount;
    __asm__ ("" : "=r"(count) : "0"(count));
    __asm__ ("" : : : "memory");
    displayDirty = 0;
    displayTarget = 0;
    displayBuffer = 0;
    displayCamera = 0;
    displayQueue = 0;
    displayDrawMode = 0;
    displayOrderingTable = 0;
    __asm__ ("" : "=m"(framePadding));
    if (count > 0) {
        monitor = 0;
        camera = displayMonitors;
        do {
            EGSDisplayFlushCamera(camera->pad);
            count = monitorCount;
            __asm__ ("" : "=r"(count) : "0"(count), "r"(monitor));
            monitor++;
            if (monitor >= count)
                break;
            camera++;
        } while (1);
    }
}
