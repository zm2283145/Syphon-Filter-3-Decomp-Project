#include <stdint.h>

/* iJoystickModifyVirtualStickDestination: SF2 prototype SYPHON.MAP name (same 688-byte routine
 * before iJoystickHandleBothStrafeKeysPressed in both games). Refreshes the four virtual-stick
 * button records from the current control map (unless locked by bit 7), collects the active
 * destination bits, then walks the destination list from the current entry to the first one whose
 * bit is set and stores its value as the new destination. Field names are guesses. */
static inline uint8_t sfBitTest(uint32_t *bits, int32_t index)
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

typedef struct { int32_t id; int32_t bit; int32_t value; } DestEntry;
typedef struct { int32_t a; int32_t b; uint8_t pad8[16]; int32_t map; } StickButton;

typedef struct {
    uint8_t pad0[96];
    StickButton *buttons;
    uint8_t pad100[360];
    int32_t *maps;
    DestEntry *list;
    DestEntry *table;
    int32_t tableIdx;
    uint32_t active[1];
    uint8_t pad480[100];
    int32_t mapIdx;
    int32_t prevDest;
    int32_t dest;
} JoyState;

void iJoystickModifyVirtualStickDestination(uint8_t *gobj)
{
    uint32_t bits[1];
    JoyState *js = *(JoyState **)(*(uint8_t **)(gobj + 32) + 244);
    StickButton *b = js->buttons;
    int32_t *map = (int32_t *)((uint8_t *)js->maps + js->mapIdx * 32);
    DestEntry *list;
    int i;
    int j;
    int k;
    int e;
    int w;
    int32_t idx;

    for (i = 0; i < 4; i++) {
        int32_t *src = map + b[i].map * 2;
        if (!sfBitTest((uint32_t *)&b[i].a, 7))
            b[i].a = src[0];
        if (!sfBitTest((uint32_t *)&b[i].b, 7))
            b[i].b = src[1];
    }
    idx = js->tableIdx;
    bits[0] = 0;
    js->prevDest = js->dest;
    for (j = 0; j < 19; j++) {
        if (sfBitTest(js->active, j)) {
            int32_t n = js->table[idx].value;
            uint32_t *p = bits;
            int32_t word;

            if ((uint32_t)bits & 3) {
                n += ((uint32_t)bits & 3) << 3;
                p = (uint32_t *)((uint32_t)bits & ~3u);
            }
            word = n >> 5;
            n &= 0x1f;
            p[word] |= 1 << n;
        }
    }
    list = js->list;
    for (k = 0; (e = list[k].id) != js->mapIdx; k++) {
        if (e == -1)
            break;
    }
    if (e != js->mapIdx)
        return;
    w = list[k].bit;
    while (!sfBitTest(bits, w) && w != -1) {
        if (e != js->mapIdx)
            return;
        k++;
        e = list[k].id;
        w = list[k].bit;
    }
    if (e != js->mapIdx)
        return;
    js->dest = list[k].value;
}
