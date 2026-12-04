#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Cycles through the five generator
 * slots and returns the id of the first gobj whose state is not busy. */
extern short npcGenSlotInc;
extern short generatorSlotID;

short NPCFindGobjIDForGenerator(void)
{
    extern uint8_t **gGobjArrayFar[] __asm__("gGobjArray+0");
    int i;
    for (i = 0; i < 5; i++) {
        uint8_t *gobj;
        if (++npcGenSlotInc >= 5)
            npcGenSlotInc = 0;
        gobj = gGobjArrayFar[0][generatorSlotID + npcGenSlotInc];
        if (!(**(int **)(gobj + 28) & 0x80))
            return *(short *)(gobj + 2);
    }
    return -1;
}