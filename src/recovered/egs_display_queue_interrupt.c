#include "sf3/recovered.h"

/* EGSDisplayQueueInterrupt: SF2 prototype SYPHON.MAP name (prototype in recovered.h). Re-arms a
 * queued display interrupt with the same callback (and argument, unless the argument is the
 * 0x7FFFFFFF wildcard), otherwise takes a free slot from the 12-entry pool and queues it.
 * Pool/queue/reset-flag names are guesses. */
typedef struct {
    SfAddress callback;
    uint32_t count;
    uint32_t arg;
} DisplayInterrupt;

typedef struct InterruptNode {
    DisplayInterrupt *item;
    int32_t pad;
    struct InterruptNode *next;
} InterruptNode;

extern InterruptNode *gDisplayInterruptQueue;    /* guess (gp) */
extern uint8_t gDisplayInterruptPoolReset;       /* guess (gp) */
extern DisplayInterrupt gDisplayInterruptPool[]; /* guess, 12 entries */

void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second)
{
    uint8_t any = second == 0x7FFFFFFF;
    InterruptNode *node = gDisplayInterruptQueue;
    DisplayInterrupt *slot;
    int i;

    if (gDisplayInterruptPoolReset) {
        for (i = 11 * sizeof(DisplayInterrupt); i >= 0; i -= sizeof(DisplayInterrupt))
            *(SfAddress *)((uint8_t *)gDisplayInterruptPool + i) = 0;
        gDisplayInterruptPoolReset = 0;
    }
    for (; node != NULL; node = node->next) {
        DisplayInterrupt *item = node->item;
        if (item->callback == callback && (any || item->arg == second)) {
            item->count = first;
            if (!any)
                return;
        }
    }
    if (first == 0)
        return;
    for (i = 0; i < 12; i++) {
        slot = &gDisplayInterruptPool[i];
        if (slot->callback == 0)
            break;
    }
    if (i < 12) {
        slot->callback = callback;
        slot->count = first;
        slot->arg = second;
        EGSListAdd((SfAddress *)&gDisplayInterruptQueue, (uint32_t)slot);
    }
}
