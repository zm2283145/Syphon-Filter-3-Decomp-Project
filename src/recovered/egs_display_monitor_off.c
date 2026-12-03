/* EGSDisplayMonitorOff: name by position from the SF2 prototype SYPHON.MAP; monitor layout and the
 * global name gEGSMonitor are guesses. */
#include <stdint.h>
typedef struct {
    int32_t active;
    uint16_t pad4;
    uint16_t flags;
    uint8_t pad8[152];
    int32_t anim;
} EGSMonitor;
extern EGSMonitor *gEGSMonitor;

void EGSDisplayMonitorOff(void)
{
    EGSMonitor *m = gEGSMonitor;
    m->anim = 0;
    m->active = 0;
    m->flags &= ~1;
}

