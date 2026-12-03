#include "sf3/recovered.h"

/* npcList is the SF2 prototype SYPHON.MAP counterpart name; field names are guesses. */
typedef struct SfNpcListAiView {
    uint32_t word_00;
    uint32_t word_04;
    uint32_t word_08;
    signed int flags_0c_0 : 8;
    signed int list_index : 4;
    signed int flags_0c_12 : 20;
} SfNpcListAiView;

extern int32_t npcList[];

void NPCListDelete(SfAddress gobj)
{
    npcList[((SfNpcListAiView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->list_index] = -1;
    ((SfNpcListAiView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->word_08 = 0;
    NPCUninitSlot((SfNpcSlot *)(uintptr_t)gobj);
}
