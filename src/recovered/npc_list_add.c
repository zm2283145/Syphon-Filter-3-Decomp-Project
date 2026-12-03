#include "sf3/recovered.h"

/* npcList and npcActiveIQ are SF2 prototype SYPHON.MAP counterpart names;
 * the 64-byte record view is authored. */
typedef struct SfNpcIqView {
    uint32_t word[16];
} SfNpcIqView;

extern int32_t npcList[];
extern SfNpcIqView npcActiveIQ[];

void NPCInitSlot(SfAddress gobj, int32_t slot);

void NPCListAdd(SfAddress gobj)
{
    int32_t slot = -1;
    int32_t i;

    for (i = 0; i < 5; i++) {
        if (npcList[i] < 0) {
            slot = i;
            break;
        }
    }
    npcList[slot] = *(int16_t *)(uintptr_t)(gobj + 2u);
    *(SfNpcIqView **)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 8u) = &npcActiveIQ[slot];
    EGSMiscMemset(*(uint32_t **)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 8u), 0, 64);
    NPCInitSlot(gobj, slot);
}
