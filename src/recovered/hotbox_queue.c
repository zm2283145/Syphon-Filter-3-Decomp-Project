#include "sf3/recovered.h"

/* iHotboxFlushQueue: GUESSED name (SF3-only, no SYPHON.MAP counterpart; calls HotboxCallback 0x800A76AC). Bit test written as the shared statement-expression BIT_ARRAY_TEST macro. */

/* GUESSED names: two SF3-only hotbox helpers between FlushStreamRequests' module and iMaybeTextUpdate (no SYPHON.MAP
 * counterparts). iHotboxQueueEvent (0x800A80B8, not yet matched) appends (tag, object id, object +0x44, gobj) to a 30-entry queue
 * unless the object id is already queued; iHotboxFlushQueue replays each queued entry through HotboxCallback (message 4) unless
 * the tag is set and the gobj's bit array (+0x578 of its +0x20 block) has the id's bit (id >> 20) set. */
typedef struct SfHotboxQueueEntry {
    int32_t *tag_00;
    int32_t id_04;
    int32_t data_08;
    uint8_t *gobj_0c;
} SfHotboxQueueEntry;

extern int32_t gHotboxQueueCount;
extern SfHotboxQueueEntry gHotboxQueue[];

typedef struct SfHotboxEventData {
    int32_t id_00;
    uint8_t pad_04[64];
    int32_t data_44;
} SfHotboxEventData;
typedef struct SfHotboxMessage {
    SfHotboxEventData *data_00;
    int32_t pad_04;
    uint8_t flag_08;
    uint8_t pad_09[15];
} SfHotboxMessage;

extern void HotboxCallback(SfHotboxMessage *message, int32_t type, uint8_t *gobj);

#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })

void iHotboxFlushQueue(void)
{
    SfHotboxMessage message;
    SfHotboxEventData data;
    int32_t i;

    for (i = 0; i < gHotboxQueueCount; i++) {
        SfHotboxQueueEntry *entry = &gHotboxQueue[i];
        uint32_t *bits = *(uint32_t **)(*(uint8_t **)(entry->gobj_0c + 32) + 1400);
        int32_t tagged = *entry->tag_00;
        int32_t id = entry->id_04;
        int32_t bit;

        data.id_00 = id;
        bit = id >> 20;
        data.data_44 = entry->data_08;
        if (tagged == 0 || !BIT_ARRAY_TEST(bits, bit)) {
            message.data_00 = &data;
            message.flag_08 = 1;
            HotboxCallback(&message, 4, entry->gobj_0c);
        }
    }
    gHotboxQueueCount = 0;
}