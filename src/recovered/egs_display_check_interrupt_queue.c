#include "sf3/recovered.h"

/* EGSDisplayCheckInterruptQueue: name from the SF2 prototype SYPHON.MAP (positional after
 * EGSDisplayQueueInterrupt). Counts queued display interrupts down (forced, or every frame while
 * the frame counter is running) and fires an entry's callback when its count reaches zero, unless
 * a level change happened inside a callback. Queue/counter global names are guesses. */
typedef struct {
    void (*callback)(int32_t);
    int32_t count;
    int32_t arg;
} DisplayInterrupt;

typedef struct InterruptNode {
    DisplayInterrupt *item;
    int32_t pad;
    struct InterruptNode *next;
} InterruptNode;

extern InterruptNode *gDisplayInterruptQueue;    /* guess (gp) */
extern int32_t gDisplayFrameCounter;             /* guess (gp) */
extern int32_t gSystemState[];
extern int32_t gLevelSerial[];                   /* guess */

void EGSDisplayCheckInterruptQueue(uint8_t force)
{
    InterruptNode *node = gDisplayInterruptQueue;
    InterruptNode *next;
    DisplayInterrupt *item;
    void (*callback)(int32_t);
    int32_t serial = gLevelSerial[0];
    int32_t count;

    if (gSystemState[0] == 9)
        return;
    while (node != NULL) {
        item = node->item;
        next = node->next;
        count = 666;
        if (item->arg == (int32_t)0xE0C00000 || (gDisplayFrameCounter != 0x7FFFFFFF && force))
            count = --item->count;
        if (count < 0) {
            item->callback = NULL;
            EGSListRemove((SfAddress *)&gDisplayInterruptQueue, (SfListNode *)node);
        } else if (count == 0) {
            callback = item->callback;
            item->callback = NULL;
            EGSListRemove((SfAddress *)&gDisplayInterruptQueue, (SfListNode *)node);
            if (gLevelSerial[0] == serial && callback != NULL)
                callback(item->arg);
        }
        node = next;
    }
}
