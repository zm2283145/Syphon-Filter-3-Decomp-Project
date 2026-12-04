#include "sf3/recovered.h"

/* iHotboxAddToQueue: name is a GUESS (SF3-only routine between HotboxIDMatchToObjectID and iHotboxFlushQueue; the SF2 prototype has no hotbox queue). Adds a hotbox event (hotbox, gobj id, gobj word 17, param) to gHotboxQueue unless the gobj id is already queued; the count saturates at 30 (the last slot is overwritten). */

typedef struct SfHotboxQueueEntry {
    int32_t hotbox_00;
    int32_t id_04;
    int32_t data_08;
    int32_t param_0c;
} SfHotboxQueueEntry;

extern int32_t gHotboxQueueCount;
extern SfHotboxQueueEntry gHotboxQueue[];

void iHotboxAddToQueue(int32_t hotbox, int32_t *gobj, int32_t param)
{
    SfHotboxQueueEntry *entry = &gHotboxQueue[gHotboxQueueCount];
    SfHotboxQueueEntry *p = gHotboxQueue;
    int32_t i;

    for (i = 0; i < gHotboxQueueCount; i++) {
        if (p[i].id_04 == gobj[0])
            return;
    }
    if (gHotboxQueueCount < 30)
        gHotboxQueueCount++;
    entry->hotbox_00 = hotbox;
    entry->id_04 = gobj[0];
    entry->data_08 = gobj[17];
    entry->param_0c = param;
}
