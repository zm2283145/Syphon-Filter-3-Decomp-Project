/* SF3 unit: script_gabe_force_walk | ssGabeForceWalk */
#include "sf3/script.h"

void CASRequestAction(int16_t index, uint32_t action);

void ssGabeForceWalk(uint16_t on)
{
    if (on) {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 129);
    } else {
        CASRequestAction(*(int16_t *)(uintptr_t)(gPlayerInfo + 2u), 130);
    }
}

/* SF3 unit: script_gabe_teleport | ssGabeTeleport */
#include "sf3/script.h"

void ObjectTeleportPlayer(SfAddress player, uint32_t point, uint32_t angle, uint32_t flag);

void ssGabeTeleport(uint16_t point, uint32_t angle)
{
    ObjectTeleportPlayer(gPlayerInfo, point, angle, 1);
}

/* SF3 unit: script_npc_enable | ssNpcEnable */
#include "sf3/script.h"

void ssNpcEnable(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);
    int16_t hitpoints = *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 8u);

    if (hitpoints > 0 || hitpoints == -2) {
        *(uint8_t *)(uintptr_t)(gobj + 0x27u) &= ~2;
    }
}

/* SF3 unit: script_npc_disable | ssNpcDisable */
#include "sf3/script.h"

void NPCDeactivateImmediate(uint16_t index);

void ssNpcDisable(uint32_t index)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ(index) + 0x27u) |= 2;
    NPCDeactivateImmediate(index);
}

/* SF3 unit: script_npc_make_cop | ssNpcMakeCop */
#include "sf3/script.h"

void ssNpcMakeCop(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->cop = 1;
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0xcu) &= ~0x4000u;
    **(int16_t **)(uintptr_t)(gobj + 0x14u) = -1;
}

/* SF3 unit: script_npc_make_robber | ssNpcMakeRobber */
#include "sf3/script.h"

void ssNpcMakeRobber(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->cop = 0;
    **(int16_t **)(uintptr_t)(gobj + 0x14u) = -1;
}

/* SF3 unit: script_npc_death | ssNpcDeath */
#include "sf3/script.h"

void DamageGOBJ(int16_t source, int16_t weapon, int16_t target, int16_t damage, int16_t type);

void ssNpcDeath(int16_t index, int16_t type)
{
    DamageGOBJ(-1, -1, index, 32000, type);
}

/* SF3 unit: script_npc_surrender | ssNpcSurrender */
#include "sf3/script.h"

void NPCSetSurrenderFlag(uint32_t index, uint32_t value);

void ssNpcSurrender(uint16_t index, uint32_t value)
{
    NPCSetSurrenderFlag(index, value);
}

/* SF3 unit: script_npc_invulnerable | ssNpcInvulnerable */
#include "sf3/script.h"

void ssNpcInvulnerable(int16_t index)
{
    int16_t *hitpoints = &SS_GOBJ_HITPOINTS(index);

    if (*hitpoints > 0) {
        *hitpoints = 0x7fff;
    }
}

/* SF3 unit: script_npc_radar_blink | ssNpcRadarBlink */
#include "sf3/script.h"

void ssNpcRadarBlink(void)
{
}

/* SF3 unit: script_npc_set_aggression | ssNpcSetAggression */
#include "sf3/script.h"

void ssNpcSetAggression(int16_t index, uint32_t aggression)
{
    *(uint8_t *)(uintptr_t)(SS_GOBJ_FIELD(index, 0x1cu) + 0x13u) = aggression;
}

/* SF3 unit: script_npc_set_awareness | ssNpcSetAwareness */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetAwareness (same position between ssNpcSetAggression and
 * ssNpcSetCoverFire); SF3 forwards to npcForceAwarenessLevel. The level argument passes through in a1. */
extern SfAddress *gGobjArray_far[];
void npcForceAwarenessLevel();

void ssNpcSetAwareness(int16_t npc, uint32_t level)
{
    npcForceAwarenessLevel(gGobjArray_far[0][npc], level);
}
/* SF3 unit: script_npc_set_cover_fire | ssNpcSetCoverFire */
#include "sf3/script.h"

void ssNpcSetCoverFire(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->cover_fire = enable;
}

/* SF3 unit: script_npc_set_fire_mode | ssNpcSetFireMode */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetFireMode (masked-relocation match). Field meanings are authored. */
void ssNpcSetFireMode(uint32_t npc, uint32_t mode)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *aim;
    *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) = (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 0xC) & ~0xF) | (mode & 0xF);
    if (mode) {
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) |= 0x40;
        if (**(uint32_t **)(object + 0x1C) & 0x80) {
            aim = *(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8);
            if ((*(uint32_t *)(aim + 0x24) & 0x1F0000) == 0) {
                aim[0x38] = 0;
            }
        }
    }
}
/* SF3 unit: script_npc_head_aiming_target | ssNpcSetHeadAimingTarget */
#include "sf3/script.h"

void ssNpcSetHeadAimingTarget(int16_t index, int16_t target)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->head_aiming = 1;
    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->head_aiming_target_10 = target;
}

/* SF3 unit: script_npc_set_head_shot | ssNpcSetHeadShot */
#include "sf3/script.h"

void ssNpcSetHeadShot(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->head_shot = enable;
}

/* SF3 unit: script_npc_set_hitpoints | ssNpcSetHitpoints */
#include "sf3/script.h"

void ssNpcSetHitpoints(int16_t index, uint32_t hitpoints)
{
    SS_GOBJ_HITPOINTS(index) = hitpoints;
}

/* SF3 unit: script_npc_set_miss_fire | ssNpcSetMissFire */
#include "sf3/script.h"

void ssNpcSetMissFire(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->miss_fire = enable;
}

/* SF3 unit: script_npc_set_on_fire | ssNpcSetOnFire */
#include "sf3/script.h"

void NPCPutFireOnNPCMove(uint32_t index, uint32_t value);

void ssNpcSetOnFire(uint16_t index, uint32_t value)
{
    NPCPutFireOnNPCMove(index, value);
}

/* SF3 unit: script_npc_set_target | ssNpcSetTarget */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetTarget (masked-relocation match). Field meanings are authored. */
void NPCChangingTarget(int32_t id, uint32_t target, int32_t current);

void ssNpcSetTarget(uint32_t npc, uint32_t target)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (**(uint32_t **)(object + 0x1C) & 0x80) {
        NPCChangingTarget(*(int16_t *)(object + 2), target, **(int16_t **)(object + 0x14));
        (*(uint8_t **)(*(uint8_t **)(object + 0x1C) + 8))[0x38] = 0;
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = target;
}
/* SF3 unit: script_npc_set_hit_probability | ssNpcSetTargetHitProbability */
#include "sf3/script.h"

void ssNpcSetTargetHitProbability(int16_t index, uint32_t probability)
{
    SS_NPC_AI(index)->hit_probability = probability;
}

/* SF3 unit: script_npc_set_target_normal | ssNpcSetTargetNormal */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1100); names from the SF2 SYPHON.MAP. */

void ssNpcSetTargetNormal(uint32_t npc)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data = *(uint8_t **)(object + 0x1C);
    int16_t *target;
    if (*(uint32_t *)data & 0x80) {
        *(uint32_t *)(*(uint8_t **)(data + 8) + 0x24) &= 0xFFE0FFFF;
        target = *(int16_t **)(object + 0x14);
        if (*target == *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10)) {
            *target = -1;
        }
    }
    *(int16_t *)(*(uint8_t **)(object + 0x1C) + 0x10) = -1;
    **(uint32_t **)(object + 0x1C) &= ~0x40000;
}

/* SF3 unit: script_npc_visibility_distances | ssNpcSetVisibilityDistances */
#include "sf3/recovered.h"

/* Global names from the SF2 prototype SYPHON.MAP counterparts. */
extern uint32_t npcCluelessVisibilityOverride;
extern uint32_t npcCombatVisibilityOverride;

void ssNpcSetVisibilityDistances(uint16_t clueless, uint32_t combat)
{
    npcCluelessVisibilityOverride = clueless;
    npcCombatVisibilityOverride = combat;
}

/* SF3 unit: script_npc_set_target_modifier | ssNpcSetTargetModifier */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcSetTargetModifier (masked-relocation match). Stores (modifier - 7)
 * into bits 8-11 of the object-info halfword at +0x24 (76-byte gameObjectsInfo records). */
typedef struct SfObjectInfoMod {
    uint8_t pad_00[0x24];
    uint16_t low_24 : 8;
    uint16_t target_modifier_24 : 4;
    uint16_t high_24 : 4;
    uint8_t pad_26[76 - 0x26];
} SfObjectInfoMod;
extern SfObjectInfoMod *gObjectInfoMod __asm__("gameObjectsInfo");

void ssNpcSetTargetModifier(uint32_t npc, int32_t modifier)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoMod[*(int16_t *)(object + 2)].target_modifier_24 = modifier - 7;
}
/* SF3 unit: script_npc_clueless_aiming | ssNpcSetCluelessAiming */
#include "sf3/script.h"

void ssNpcSetCluelessAiming(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->clueless_aiming = enable;
}

/* SF3 unit: script_npc_throw_grenade | ssNpcThrowGrenade */
#include "sf3/script.h"

void ssNpcThrowGrenade(int16_t index, uint32_t target)
{
    SfAddress gobj = SS_GOBJ(index);
    uint32_t *ai = *(uint32_t **)(uintptr_t)(gobj + 0x1cu);

    if (!(ai[0] & 0x100)) {
        ai[1] |= 0x800;
        *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0x14u) = target;
    }
}

/* SF3 unit: script_npc_change_weapon | ssNpcChangeWeapon */
#include "sf3/script.h"

void NPCChangeWeapon(uint32_t index, uint32_t value);

void ssNpcChangeWeapon(uint16_t index, uint32_t value)
{
    NPCChangeWeapon(index, value);
}

/* SF3 unit: script_npc_run | ssNpcRun */
#include "sf3/script.h"

void ssNpcRun(int16_t index, uint32_t run)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->walking = 0;
    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->running = run;
}

/* SF3 unit: script_npc_stop | ssNpcStop */
#include "sf3/script.h"

void ssNpcStop(int16_t index)
{
    SfNpcAiFlagsView *ai = SS_NPC_AI(index);

    ai->stopped = 1;
    ai->moving = 0;
}

/* SF3 unit: script_npc_walk | ssNpcWalk */
#include "sf3/script.h"

void ssNpcWalk(int16_t index, uint32_t walk)
{
    SfAddress gobj = SS_GOBJ(index);

    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->running = 0;
    ((SfNpcAiFlagsView *)(uintptr_t)*(SfAddress *)(uintptr_t)(gobj + 0x1cu))->walking = walk;
}

/* SF3 unit: ss_npc_crouch | ssNpcCrouch */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B13B4); names from the SF2 SYPHON.MAP. */

void ssNpcCrouch(uint32_t npc, uint32_t crouch)
{
    extern void CASRequestAction(int32_t index, uint32_t action);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    if (crouch) {
        data = *(uint8_t **)(object + 0x1C);
        if (*(uint32_t *)data & 0x80) {
            if (!(*(uint32_t *)(data + 4) & 0x100)) {
                CASRequestAction(*(int16_t *)(object + 2), 11);
            }
        } else {
            *(uint32_t *)(data + 4) |= 0x100;
        }
        *(uint32_t *)(*(uint8_t **)(object + 0x1C) + 4) &= ~0x200;
        (*(uint8_t **)(object + 0x1C))[0x16] = 0xFF;
        return;
    }
    npcCrouchRelease(object);
}

/* SF3 unit: ss_npc_follow_gabe | ssNpcFollowGabe */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1478); names from the SF2 SYPHON.MAP. */

void ssNpcFollowGabe(uint32_t npc, uint32_t distance)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    if (distance) {
        **(uint32_t **)(object + 0x1C) |= 0x20800000;
        **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
        npcCrouchRelease(object);
        (*(uint8_t **)(object + 0x1C))[0x15] = distance;
        return;
    }
    **(uint32_t **)(object + 0x1C) |= 0x20800000;
    **(uint32_t **)(object + 0x1C) &= 0xE7FCFFFF;
    npcCrouchRelease(object);
    (*(uint8_t **)(object + 0x1C))[0x15] = 0xFF;
}

/* SF3 unit: script_npc_move_normal | ssNpcMoveNormal */
#include "sf3/script.h"

void ssNpcMoveNormal(int16_t index)
{
    SfAddress gobj = SS_GOBJ(index);

    *(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x1cu) + 0x16u) = 20;
    **(uint32_t **)(uintptr_t)(gobj + 0x1cu) &= 0xc77cffff;
}

/* SF3 unit: ss_npc_force_path | ssNpcForcePath */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1588); names from the SF2 SYPHON.MAP. */

void ssNpcForcePath(uint32_t npc, uint32_t path)
{
    ((void (*)(SfAddress, uint32_t))npcForcePath)(gGobjArray[(int16_t)npc], path);
}

/* SF3 unit: script_npc_destination_point | ssNpcDestinationPoint */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B15C0); names from the SF2 SYPHON.MAP. */

void ssNpcDestinationPoint(uint32_t npc, uint32_t point)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    uint8_t *data;
    **(uint32_t **)(object + 0x1C) |= 0x10800000;
    **(uint32_t **)(object + 0x1C) &= 0xD7FCFFFF;
    data = *(uint8_t **)(object + 0x1C);
    if (*(uint32_t *)data & 0x100) {
        *(uint32_t *)(data + 4) |= 0x2000;
    }
    (*(uint8_t **)(object + 0x1C))[0x15] = point;
}

/* SF3 unit: ss_npc_teleport_to_point | ssNpcTeleportToPoint */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1644); names from the SF2 SYPHON.MAP. */

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c); names from the SF2 SYPHON.MAP. */
void ssNpcTeleportToPoint(uint32_t npc, uint32_t point)
{
    extern void npcTeleportToPoint(SfAddress gobj, uint32_t point);
    npcTeleportToPoint(gGobjArray[(int16_t)npc], point);
}
/* SF3 unit: ss_npc_radio | ssNpcRadio */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B167C); names from the SF2 SYPHON.MAP. */

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c); names from the SF2 SYPHON.MAP. */
void ssNpcRadio(uint32_t npc, uint32_t message)
{
    extern void NPCRadio(SfAddress gobj, uint32_t message);
    NPCRadio(gGobjArray[(int16_t)npc], message);
}
/* SF3 unit: script_npc_ammo_count | ssNpcGetAmmoCountFcn */
#include "sf3/script.h"

/* ssData is the SF2 prototype SYPHON.MAP name of the counterpart global.
 * gGobjArrayFar aliases gGobjArray (0x80121C00); the incomplete array type
 * keeps its absolute LUI addressing while ssData stays GP-relative. */
extern int32_t ssData;
extern SfAddress *gGobjArrayFar[];

int32_t WeaponGetTotalAmmoCount(SfAddress gobj);

void ssNpcGetAmmoCountFcn(int16_t index)
{
    ssData = WeaponGetTotalAmmoCount(gGobjArrayFar[0][index]);
}

/* SF3 unit: script_npc_blind | ssNpcBlind */
#include "sf3/script.h"

void ssNpcBlind(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->blind = enable;
}

/* SF3 unit: script_npc_activate_immediate | ssNpcActivateImmediate */
#include "sf3/script.h"

void NPCActivateImmediate(uint32_t index, uint32_t value);

void ssNpcActivateImmediate(uint16_t index, uint32_t value)
{
    NPCActivateImmediate(index, value);
}

/* SF3 unit: script_npc_radar_visible | ssNpcRadarVisible */
#include "sf3/script.h"

void NPCRadarAdd(uint32_t index, uint32_t value);

void ssNpcRadarVisible(uint16_t index, uint32_t value)
{
    NPCRadarAdd(index, value);
}

/* SF3 unit: script_npc_fake_change_weapon | ssNpcFakeChangeWeapon */
#include "sf3/script.h"

void ssNpcFakeChangeWeapon(int16_t index, uint8_t weapon)
{
    *(uint8_t *)(uintptr_t)SS_GOBJ(index) = weapon;
}

/* SF3 unit: script_npc_fake_set_target_normal | ssNpcFakeSetTargetNormal */
#include "sf3/script.h"

void ssNpcFakeSetTargetNormal(int16_t index)
{
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(uintptr_t)(SS_GOBJ(index) + 2u) * 76 + 0x4a) = -1;
}

/* SF3 unit: script_npc_fake_set_target | ssNpcFakeSetTarget */
#include "sf3/script.h"

void ssNpcFakeSetTarget(int16_t index, int16_t target)
{
    *(int16_t *)(gameObjectsInfo + *(int16_t *)(uintptr_t)(SS_GOBJ(index) + 2u) * 76 + 0x4a) = target;
}

/* SF3 unit: script_npc_fake_set_fire_mode | ssNpcFakeSetFireMode */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcFakeSetFireMode (masked-relocation match). Sets the fire mode (bits 4-7) in the
 * object-info word at +0x28 (76-byte gameObjectsInfo records); field names are authored. */
typedef struct SfObjectInfoFlags28 {
    uint8_t pad_00[0x28];
    uint32_t low_28 : 4;
    uint32_t fire_mode_28 : 4;
    uint32_t mid_28 : 5;
    uint32_t miss_fire_28 : 1;
    uint32_t high_28 : 18;
    uint8_t pad_2c[76 - 0x2C];
} SfObjectInfoFlags28;
extern SfObjectInfoFlags28 *gObjectInfoFlags28 __asm__("gameObjectsInfo");

void ssNpcFakeSetFireMode(uint32_t npc, uint32_t value)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoFlags28[*(int16_t *)(object + 2)].fire_mode_28 = value;
}
/* SF3 unit: script_npc_fake_make_cop | ssNpcFakeMakeCop */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_npc_commands.c, SF2 retail 0x800B1888); names from the SF2 SYPHON.MAP. */

void ssNpcFakeMakeCop(uint32_t npc, uint32_t cop)
{
    extern uint8_t *gameObjectsInfo;
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    int16_t *target;
    if (cop) {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) |= 0x100;
    } else {
        *(uint32_t *)(*(int16_t *)(object + 2) * 0x4C + gameObjectsInfo + 0x28) &= ~0x100;
    }
    target = *(int16_t **)(object + 0x14);
    if (target) {
        *target = -1;
    }
}

/* SF3 unit: script_npc_fake_set_miss_fire | ssNpcFakeSetMissFire */
#include "sf3/recovered.h"

/* SF2 prototype SYPHON.MAP ssNpcFakeSetMissFire (masked-relocation match). Sets the miss-fire flag (bit 13) in the
 * object-info word at +0x28 (76-byte gameObjectsInfo records); field names are authored. */
typedef struct SfObjectInfoFlags28 {
    uint8_t pad_00[0x28];
    uint32_t low_28 : 4;
    uint32_t fire_mode_28 : 4;
    uint32_t mid_28 : 5;
    uint32_t miss_fire_28 : 1;
    uint32_t high_28 : 18;
    uint8_t pad_2c[76 - 0x2C];
} SfObjectInfoFlags28;
extern SfObjectInfoFlags28 *gObjectInfoFlags28 __asm__("gameObjectsInfo");

void ssNpcFakeSetMissFire(uint32_t npc, uint32_t value)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    gObjectInfoFlags28[*(int16_t *)(object + 2)].miss_fire_28 = value;
}
/* SF3 unit: script_npc_beating | ssNpcBeating */
#include "sf3/script.h"

void CASRequestAction(uint16_t index, uint32_t action);

void ssNpcBeating(uint16_t index)
{
    CASRequestAction(index, 1);
}

/* SF3 unit: script_npc_cas_action | ssNpcCASAction */
#include "sf3/script.h"

void CASRequestAction(uint32_t index, uint32_t value);

void ssNpcCASAction(uint16_t index, uint32_t value)
{
    CASRequestAction(index, value);
}

/* SF3 unit: script_npc_report | ssNpcReport */
#include "sf3/script.h"

void ssNpcReport(int16_t index, uint32_t enable)
{
    SS_NPC_AI(index)->report = enable;
}

/* SF3 unit: script_generator_enable | ssGeneratorEnable */
#include "sf3/script.h"

void NPCEnableGenerator(uint32_t index, uint32_t value);

void ssGeneratorEnable(uint16_t index, uint32_t value)
{
    NPCEnableGenerator(index, value);
}

/* SF3 unit: script_generator_disable | ssGeneratorDisable */
#include "sf3/script.h"

void ssGeneratorDisable(uint16_t index, uint32_t value)
{
    ((void (*)(uint32_t, uint32_t))NPCDisableGenerator)(index, value);
}

