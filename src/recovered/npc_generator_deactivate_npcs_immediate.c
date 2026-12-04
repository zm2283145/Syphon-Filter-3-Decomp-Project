/* NPCGeneratorDeactivateNPCsImmediate: names from the SF2 prototype SYPHON.MAP (0x8007C5F8). */
#include <stdint.h>

extern short generatedID;
extern uint8_t **gGobjArray[]; /* unsized: keeps retail's lui addressing beside the GP-relative generatedID */
extern int npcGetActive(int start, int kind);
extern int NPCGetGeneratorIndex(int npc);
extern void NPCDeactivateImmediate(int npc);
extern void NPCAbortGenerator(uint8_t *gobj);

void NPCGeneratorDeactivateNPCsImmediate(int generator)
{
    int npc;

    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
        if (NPCGetGeneratorIndex(npc) == generator) {
            NPCDeactivateImmediate(npc);
        }
    }
    if (generatedID >= 0 && NPCGetGeneratorIndex(generatedID) == generator) {
        NPCAbortGenerator(gGobjArray[0][generatedID]);
    }
}



