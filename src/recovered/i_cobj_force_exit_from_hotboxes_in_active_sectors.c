#include "sf3/recovered.h"

/* iCobjForceExitFromHotboxesInActiveSectors 0x8009A904 (772 bytes): SF2 prototype SYPHON.MAP name;
 * CobjForceExitFromHotboxesInActiveSectors (0x8009AC08) calls it with all=0. Fresh C from the SF3
 * disassembly (copilot round 9). Walks the active sector and its neighbours and forces the gobj out of
 * every hotbox it is in. Keys: the sector dispatch is a nested if/else chain (retail's -1, default,
 * -2, -3 body order; a switch builds a compare tree), and the hotbox event is written through a
 * local pointer. Field names are guesses. */
typedef struct {
    uint8_t *box;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    uint8_t hit;
    void (*callback)();
    int32_t data;
} SfCfeEvent;

typedef struct {
    uint8_t *gobj;
    uint8_t pad04[0xF4];
    uint8_t **camera;
    uint8_t padFC[0x594 - 0xFC];
} SfCfePlayer;

typedef struct {
    uint8_t pad00[0x90];
    uint8_t neighbours[1][16];
} SfCfeLev;

extern SfCfePlayer gPlayerInfo[];
extern uint8_t *gLevData;
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern uint8_t gCobjDummySector_RotBox[];
extern uint8_t gCobjDummySector_Gobj[];
extern void HotboxCallback();
extern void EGSDisplayGetSectorRotBoxList(int32_t *anim, uint32_t *count, uint8_t **boxes);
extern void iHotboxAddToQueue(int32_t *anim, uint8_t *box, uint8_t *gobj);

static inline uint8_t sfCfeBitTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all)
{
    SfCfeEvent ev;
    SfCfeEvent *e;
    uint32_t count;
    uint8_t *boxes;
    int32_t player;
    int32_t sector;
    int32_t i;
    uint32_t j;
    uint8_t *s;
    uint8_t *nb;
    uint32_t *inside;
    uint32_t *exited;

    if (gobj != gPlayerInfo[0].gobj)
        player = gobj == gPlayerInfo[1].gobj ? 1 : -1;
    else
        player = 0;
    sector = *(int16_t *)(*gPlayerInfo[player].camera + 0x1A0);
    if (sector < 0)
        return;
    nb = ((SfCfeLev *)gLevData)->neighbours[sector];
    inside = *(uint32_t **)(*(uint8_t **)(gobj + 0x20) + 0x578);
    exited = *(uint32_t **)(*(uint8_t **)(gobj + 0x20) + 0x57C);
    ev.box = 0;
    ev.b4 = 1;
    ev.b5 = 1;
    ev.b6 = 0;
    ev.b7 = 0;
    ev.callback = HotboxCallback;
    ev.hit = 0;
    ev.data = 0;
    for (i = -1;; i++) {
        if (i != -3) {
            if (i != -2) {
                if (i == -1) {
                    s = 0;
                    if (sector < gTerrSectorCount && sector >= 0)
                        s = gTerrSector + sector * 64;
                } else if (nb[i] < gTerrSectorCount)
                    s = gTerrSector + nb[i] * 64;
                else
                    s = 0;
            } else
                s = gCobjDummySector_RotBox;
        } else
            s = gCobjDummySector_Gobj;
        if (!s)
            return;
        if (all && (*(uint32_t *)(s + 0x3C) & 0x100))
            continue;
        EGSDisplayGetSectorRotBoxList(*(int32_t **)s, &count, &boxes);
        e = &ev;
        for (j = 0; j < count; j++) {
            uint8_t *box = boxes + j * 0x48;
            int32_t w = *(int32_t *)box;
            int32_t id;

            if (!(uint8_t)w)
                continue;
            id = w >> 20;
            if (!sfCfeBitTest(inside, id))
                continue;
            if (all && sfCfeBitTest(exited, id))
                continue;
            e->box = box;
            e->hit = 1;
            iHotboxAddToQueue(*(int32_t **)s, box, gobj);
        }
    }
}
