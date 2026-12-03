#include "sf3/recovered.h"

/* NPCRadarAdd: SF2 prototype SYPHON.MAP name. Puts a living NPC on the radar once (AI flag
 * 0x20000): skips object kind 66, posts the escort message when one is pending, adds the NPC's
 * special marker string (or turns on its object string), adds the radar blip and posts message
 * 0x29xxxx. Names of the gp globals are guesses. */
typedef struct { uint8_t pad[74]; int16_t kind; } NpcObjectInfo76;

extern int16_t gNpcRadarEscortID;   /* guess (gp) */
extern uint8_t gNpcRadarEscortOn;   /* guess (gp) */
extern uint32_t gFlakJacketMarker[];
extern int NPCGetSpecialString(int id, int which);
extern void InterfaceAddMarker(uint32_t marker, uint8_t *gobj, int string, int time);
extern void ObjectTurnOnString(uint8_t *gobj);
extern void ObjectRadarAdd(int id);

void NPCRadarAdd(int id)
{
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern NpcObjectInfo76 *gameObjectsInfo_l[] __asm__("gameObjectsInfo");
    uint8_t *npc = gGobjArray_l[0][id];
    uint32_t *ai = *(uint32_t **)(npc + 28);
    int string;

    if (ai == NULL || (ai[1] & 0x20000) || *(int16_t *)(*(uint8_t **)(npc + 24) + 8) <= 0)
        return;
    ai[1] |= 0x20000;
    if (gameObjectsInfo_l[0][id].kind == 66)
        return;
    if (gNpcRadarEscortID != -1 && gNpcRadarEscortOn)
        SysPostMessage(5, 5, id, gNpcRadarEscortID, 0, 0, 0, 0);
    string = NPCGetSpecialString(id, 1);
    if (string)
        InterfaceAddMarker(gFlakJacketMarker[0], npc, string, 60);
    else if (npc[39] & 0x40)
        ObjectTurnOnString(npc);
    ObjectRadarAdd(id);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(npc + 2) | 0x290000, 0, 0, 0);
}
