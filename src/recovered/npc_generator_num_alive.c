#include "sf3/recovered.h"

/* Authored views: a game object's record at +0x18 holds its hit points at
 * +8. Original layouts are unavailable. */
typedef struct SfNpcHealthView {
    uint8_t unknown_00[8];
    int16_t hitpoints;
} SfNpcHealthView;

typedef struct SfNpcGobjView {
    uint8_t unknown_00[0x18];
    SfNpcHealthView *health;
} SfNpcGobjView;

extern int32_t npcGetActive(int32_t restart, int32_t type);
extern int32_t NPCGetGeneratorIndex(int32_t npc);

int32_t NPCGetGeneratorNumAlive(int32_t generator)
{
    int32_t alive = 0;
    int32_t npc;
    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            if (((SfNpcGobjView *)(uintptr_t)gGobjArray[npc])->health->hitpoints > 0)
                alive++;
        }
    }
    return alive;
}