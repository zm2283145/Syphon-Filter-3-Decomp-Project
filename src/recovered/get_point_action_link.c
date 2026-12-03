/* getPointActionLink: name from the SF2 prototype SYPHON.MAP (SF3 retries with 0,0 when the first lookup fails). */
#include <stdint.h>
extern int npcFindPathPointLink(int npc, int point, int a, int b);
void getPointActionLink(int npc, uint8_t *action)
{
    if (npcFindPathPointLink(npc, *(uint8_t *)(*(uint8_t **)(action + 0x1c) + 0x12), 2, 2) < 0) {
        npcFindPathPointLink(npc, *(uint8_t *)(*(uint8_t **)(action + 0x1c) + 0x12), 0, 0);
    }
}
