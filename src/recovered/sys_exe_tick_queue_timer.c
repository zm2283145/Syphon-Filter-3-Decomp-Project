/* SysExeTickQueueTimer: name from the SF2 prototype SYPHON.MAP. Queues (or re-arms) a per-tick timer: an existing
 * entry with the same callback and argument gets the new tick count, or is removed when ticks == 0; otherwise a free
 * entry of the 16-entry pool is filled and linked into the timer list. Global names are GUESSES. */
#include <stdint.h>

typedef struct { void *callback; int32_t ticks; int32_t arg; } SfTickTimer;
typedef struct SfListNode { void *item; int32_t unknown_04; struct SfListNode *next; } SfListNode;

extern SfListNode *gExeTickTimerList;
extern SfTickTimer gExeTickTimerPool[16];
extern void *EGSListRemove(SfListNode **list, SfListNode *node);
extern void *EGSListAdd(SfListNode **list, void *item);

void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t arg)
{
    SfListNode *node;
    SfTickTimer *timer;
    int32_t i;

    for (node = gExeTickTimerList; node != 0; node = node->next) {
        timer = node->item;
        if (timer->callback == callback && timer->arg == arg) {
            if (ticks == 0) {
                EGSListRemove(&gExeTickTimerList, node);
                timer->callback = 0;
            } else {
                timer->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        timer = &gExeTickTimerPool[i];
        if (timer->callback == 0) {
            break;
        }
    }
    timer->callback = callback;
    timer->ticks = ticks;
    timer->arg = arg;
    EGSListAdd(&gExeTickTimerList, timer);
}