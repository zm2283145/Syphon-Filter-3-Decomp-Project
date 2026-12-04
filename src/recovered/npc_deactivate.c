#include "sf3/recovered.h"

/* NPCDeactivate: SYPHON.MAP name by position (SF2 order NPCActivate, NPCDeactivate, NPCDeactivateImmediate; same callee sequence NPCRadarRemove, CASReset, NPCGetGeneratorIndex, EGSDisplayHMDCache, MovementRemoveGobj, WeaponDrop, CobjRemove*, NPCSetLOSFirstSeen, NPCListDelete, NPCPutFireOnNPCHide, TargetAcquire, npcFreeGrenade). Deactivates an active NPC: posts the alert message, clears pop/all-clear/aim ids, removes radar/collision/movement, drops its weapon (mode 1 for object type 37 on level 18), frees the generator slot, calls mNPCDeactivateCallback, decrements NPCNumActive. mNPCAlertGobjID (gp 0x801225FC) and mNPCAlertActive (gp 0x80122620) are guessed names (SF3 replaces SF2's NPCFlashlightToggle call there); playAllClearID by SF2 reference order. gPlayerInfoFar is an alias of gPlayerInfo so the second load is not CSEd (retail reloads it). */

typedef struct SfNpcDeactInfo {
    uint32_t flags;
    uint32_t flags2;
} SfNpcDeactInfo;

typedef struct SfNpcDeactGenerator {
    uint32_t active : 11;
    uint32_t rest : 21;
    uint8_t pad_04[12];
} SfNpcDeactGenerator;

void NPCDeactivate(int32_t id)
{
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern uint8_t *sObjectsInfo __asm__("gameObjectsInfo");
    extern SfNpcDeactGenerator *sGenerators __asm__("generatorInfo");
    extern int16_t sLevel __asm__("sf3_level_index");
    extern uint8_t *sPlayer __asm__("gPlayerInfo");
    extern uint8_t *sPlayerB __asm__("gPlayerInfoFar");
    extern int32_t gParachuteSystemGobjID;
    extern int16_t mNPCAlertGobjID;
    extern uint8_t mNPCAlertActive;
    extern int16_t NPCPopRemoveID;
    extern int16_t playAllClearID;
    extern int16_t aimID;
    extern uint8_t NPCNumActive;
    extern uint8_t npcDeathfallScreamFlag;
    extern void (*mNPCDeactivateCallback)(int16_t id);
    extern void NPCRadarRemove(int32_t id);
    extern void CASReset(int32_t id);
    extern int32_t NPCGetGeneratorIndex(int32_t id);
    extern void EGSDisplayHMDCache(uint8_t *model, int32_t mode);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t mode);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen);
    extern void NPCListDelete(uint8_t *gobj);
    extern void NPCPutFireOnNPCHide(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void TargetAcquire(uint8_t *player, int32_t mode);
    extern void npcFreeGrenade(uint8_t *gobj);
    uint8_t *gobj = sGobjArray[id];
    SfNpcDeactInfo *npc = *(SfNpcDeactInfo **)(gobj + 28);
    uint32_t flags;

    if (npc == 0 || !(npc->flags & 0x80)) {
        return;
    }
    if (mNPCAlertGobjID != -1 && mNPCAlertActive) {
        SysPostMessage(4, 5, id, mNPCAlertGobjID, 0, 0, 0, 0);
    }
    if (NPCPopRemoveID == id) {
        NPCPopRemoveID = -1;
    }
    NPCRadarRemove(id);
    if ((npc->flags2 & 0x400) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
        SysPostMessage(17, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
        CASReset(id);
    }
    if (npc->flags & 4) {
        *(int32_t *)(sObjectsInfo + id * 76 + 44) = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            sGenerators[NPCGetGeneratorIndex(id)].active++;
        }
    }
    EGSDisplayHMDCache(*(uint8_t **)(gobj + 8), 0);
    MovementRemoveGobj(gobj);
    if (sLevel == 18 && *(int16_t *)(sObjectsInfo + id * 76 + 74) == 37) {
        WeaponDrop(gobj, 1);
    } else {
        WeaponDrop(gobj, 0);
    }
    CobjRemoveBulletCollisionBoxGobj(gobj);
    if (npc->flags & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        npc->flags &= ~0x8000;
    }
    NPCSetLOSFirstSeen(gobj, 0);
    NPCListDelete(gobj);
    flags = npc->flags;
    npc->flags = flags & ~0x80;
    if (flags & 2) {
        NPCPutFireOnNPCHide(id);
    }
    if (!(npc->flags & 4) && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) < 0) {
        gobj[39] |= 2;
    }
    if (playAllClearID == id) {
        playAllClearID = -1;
    }
    if (npc->flags2 & 0x80000000) {
        SysStopGobjXA(id);
        npcDeathfallScreamFlag = 0;
        npc->flags2 &= 0x7FFFFFFF;
    }
    if (mNPCDeactivateCallback) {
        mNPCDeactivateCallback(id);
    }
    if (id == **(int16_t **)(sPlayerB + 20)) {
        TargetAcquire(sPlayer, 2);
    }
    npcFreeGrenade(gobj);
    if (id == aimID) {
        aimID = -1;
    }
    NPCNumActive--;
}