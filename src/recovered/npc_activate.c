#include "sf3/recovered.h"

/* NPCActivate: SYPHON.MAP name by position (SF2 order NPCListDelete, NPCActivate, NPCDeactivate; same callee sequence EGSDisplayHMDCache, NPCListAdd, MovementAddGobj, WeaponReplace, CobjAddBulletCollisionBoxGobj, PlayerCASInit, NPCPutFireOnNPCShow, CobjAddCollisionBoxGobj, NPCSetLOSFirstSeen, NPCSetSurrenderFlag, CASRequestAction, NPCRadarAdd, NPCGetGeneratorIndex, SysPostMessage, NPCGetMoveMode). Activates an inactive NPC: display cache, lists, movement, weapon and CAS init from gWeaponInfo, collision boxes, LOS first-seen when within 2560 of pcPos, pending surrender/crouch actions, radar, generator count and spawn message, move mode. Returns 0 if already active, else 1. Field names are authored. */

typedef struct SfNpcActInfo {
    uint32_t flags;
    uint32_t flags2;
    uint8_t *state;
    uint32_t mode;
    uint8_t pad_10[2];
    uint8_t slot;
} SfNpcActInfo;

typedef struct SfNpcActBits {
    uint32_t flags;
    uint32_t low : 17;
    uint32_t los : 1;
    uint32_t high : 14;
} SfNpcActBits;

typedef struct SfNpcActGenerator {
    uint32_t active : 11;
    uint32_t rest : 21;
    uint8_t pad_04[12];
} SfNpcActGenerator;

typedef struct SfNpcActWeapon {
    uint8_t pad_00[12];
    uint32_t low : 27;
    uint32_t cas : 3;
    uint32_t high : 2;
    uint8_t pad_10[20];
} SfNpcActWeapon;

int32_t NPCActivate(int32_t id)
{
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern uint8_t *sObjectsInfo __asm__("gameObjectsInfo");
    extern SfNpcActGenerator *sGenerators __asm__("generatorInfo");
    extern SfNpcActWeapon gWeaponInfo[];
    extern int32_t pcPos[];
    extern uint8_t *gNpcAllOnRadarFlag;
    extern void EGSDisplayHMDCache(uint8_t *model, int32_t mode);
    extern void NPCListAdd(uint8_t *gobj);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void PlayerCASInit(uint8_t *gobj, int32_t type);
    extern void NPCPutFireOnNPCShow(int32_t id);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen);
    extern void NPCSetSurrenderFlag(int32_t id, int32_t flag);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void NPCRadarAdd(int32_t id);
    extern int32_t NPCGetGeneratorIndex(int32_t id);
    extern int32_t sf_func_8007DC4C(uint8_t *gobj);
    uint8_t *gobj = sGobjArray[id];
    SfNpcActInfo *npc = *(SfNpcActInfo **)(gobj + 28);
    int32_t seen;
    int32_t pos[4];
    int32_t dist;

    if (npc->flags & 0x80) {
        return 0;
    }
    npc->flags |= 0x80;
    if (npc->slot == 255) {
        npc->slot = 0;
    }
    EGSDisplayHMDCache(*(uint8_t **)(gobj + 8), 1);
    NPCListAdd(gobj);
    MovementAddGobj(gobj);
    WeaponReplace(gobj);
    CobjAddBulletCollisionBoxGobj(gobj, 1, 0, 0);
    PlayerCASInit(gobj, gWeaponInfo[*(uint16_t *)(sObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F].cas);
    if (npc->flags & 1) {
        npc->mode = (npc->mode & ~0x30) | 0x20;
        NPCPutFireOnNPCShow(id);
    }
    if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 1);
        npc->flags |= 0x8000;
    }
    seen = ((SfNpcActBits *)npc)->los;
    ((SfNpcActBits *)npc)->los = 0;
    {
        int32_t *frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        pos[1] = frame[6];
        pos[2] = frame[7];
        pos[1] = -pos[1];
    }
    EGSGeometry_GetFuzzyDistancePoint2Point(pos, pcPos, &dist);
    if (dist < 2560) {
        NPCSetLOSFirstSeen(gobj, seen);
    }
    npc->flags2 &= ~0x200000;
    if (npc->flags & 0x100000) {
        NPCSetSurrenderFlag(id, 1);
    }
    if (npc->flags2 & 0x100) {
        npc->flags2 &= ~0x100;
        CASRequestAction(id, 11);
    }
    if (npc->flags2 & 0x200) {
        npc->flags2 &= ~0x200;
        CASRequestAction(id, 12);
    }
    *(*(uint8_t **)(gobj + 8) + 22) = 0;
    if (gNpcAllOnRadarFlag) {
        NPCRadarAdd(id);
    }
    if ((*(SfNpcActInfo **)(gobj + 28))->flags & 4) {
        SfNpcActGenerator *g = (SfNpcActGenerator *)(NPCGetGeneratorIndex(id) * 16 + (uintptr_t)sGenerators);
        if (g->active > 0) {
            g->active--;
        }
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)((id << 7) | NPCGetGeneratorIndex(id)) | 0x60000, 0, 0, 0);
    }
    if (*(*(uint8_t **)(gobj + 16) + 12) == 19) {
        CASRequestAction(id, 141);
    }
    (*(SfNpcActInfo **)(gobj + 28))->state[53] = sf_func_8007DC4C(gobj);
    CASRequestAction(id, 6);
    return 1;
}