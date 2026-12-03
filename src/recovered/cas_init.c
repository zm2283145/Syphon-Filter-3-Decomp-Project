#include "sf3/recovered.h"

/* CASInit: SF2 prototype SYPHON.MAP name. Allocates a game object's CAS state (flag bits + anim
 * data with room for numAnims animation pointers) and the shared CAS runtime buffer on first use.
 * Field names are guesses; mCASRtBuf is the SF2 map name of the shared buffer record. */
typedef struct {
    uint8_t state;
    uint8_t numAnims;
    uint8_t pad2[2];
    SfAddress anims;
    int32_t current;
    int32_t weight[3];
    int32_t time[3];
    uint8_t pad36[72];
    int16_t flags108;
    uint8_t pad110[62];
} CASData; /* 172 bytes */

typedef struct {
    uint8_t bits[12];
    uint8_t active;
    uint8_t visible;
    uint8_t pad14[2];
    CASData *data;
} CASState; /* 20 bytes */

typedef struct {
    uint8_t count;
    uint8_t size;
    uint8_t pad[2];
    SfAddress buffer;
} CASRtBuf;

extern CASRtBuf mCASRtBuf;
extern void BFClear(void *bits, int first, int count);

void CASInit(int id, SfAddress a1, SfAddress a2, int numAnims)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    CASState *cas = (CASState *)EGSMemMalloc(20);
    CASData *data = (CASData *)EGSMemMalloc(172);
    SfAddress *buffer;
    int i;

    data->anims = EGSMemMalloc(numAnims * 4);
    data->state = 0;
    data->numAnims = numAnims;
    data->current = -1;
    data->flags108 = 0;
    for (i = 0; i < 3; i++) {
        data->weight[i] = 255;
        data->time[i] = 0;
    }
    cas->active = 1;
    cas->visible = 1;
    cas->data = data;
    *(CASState **)(gobj + 16) = cas;
    BFClear(cas, 0, 43);
    *(int32_t *)(*(uint8_t **)(gobj + 16) + 8) = 0;
    {
        extern SfAddress mCASRtBuf_buffer[] __asm__("mCASRtBuf+4");
        buffer = mCASRtBuf_buffer;
    }
    if (*buffer == 0) {
        mCASRtBuf.count = 0;
        mCASRtBuf.size = 20;
        *buffer = EGSMemMalloc(172);
    }
}
