/* InterfaceSetDoneCallback: name from the SF2 prototype SYPHON.MAP. With iface == NULL it is applied to both
 * gInterface entries. When the interface is busy (+108) the callback is stored at +112 and the previous one
 * returned; otherwise the callback runs at once. Returns the previous callback (or NULL). */
#include <stdint.h>

typedef void (*SfCallback)(void);
extern uint8_t *gInterface[];

SfCallback InterfaceSetDoneCallback(uint8_t *iface, SfCallback cb)
{
    SfCallback old = 0;
    uint8_t **p;
    int i;

    if (iface == 0) {
        for (i = 0, p = gInterface; i < 2; i++, p++) {
            if (*p != 0) {
                InterfaceSetDoneCallback(*p, cb);
            }
        }
        return old;
    }
    if (*(int32_t *)(iface + 108) != 0) {
        old = *(SfCallback *)(iface + 112);
        *(SfCallback *)(iface + 112) = cb;
    } else {
        cb();
    }
    return old;
}