#include "sf3/recovered.h"

/* npcAreYouAnEnemy: SF2 port (SF2 main-a source) adapted to SF3: player records are 0x594 bytes,
 * a cop with object flag 0x4000 treats the player as an enemy, and on level 9 (gSysInfo) NPCs
 * compare the first word of their 76-byte game-object info records (team) instead. */
typedef struct { int32_t team; uint8_t pad[72]; } NpcObjectInfo;

int npcAreYouAnEnemy(char *npc, char *target)
{
    extern struct { char *gobj; char pad[0x590]; } gPlayerInfo[];
    extern int npcAreYouACop(char *);
    extern int16_t gSysInfo[];
    extern NpcObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    int enemy = 0;
    if (target == gPlayerInfo[0].gobj || target == gPlayerInfo[1].gobj) {
        if (!npcAreYouACop(npc) || (*(int *)(*(char **)(npc + 28) + 12) & 0x4000))
            enemy = 1;
    } else if (*(int *)(target + 28)) {
        if (gSysInfo[0] == 9) {
            if (gameObjectsInfo_l[*(int16_t *)(npc + 2)].team != gameObjectsInfo_l[*(int16_t *)(target + 2)].team)
                enemy = 1;
        } else if (npcAreYouACop(npc)) {
            if (!npcAreYouACop(target))
                enemy = 1;
        } else {
            if (npcAreYouACop(target))
                enemy = 1;
        }
    }
    return enemy;
}
