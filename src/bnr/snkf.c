/* SF3 unit: obj_snkf_dispatch | SF3ObjSnkfDispatch */
#include "sf3/recovered.h"

void SF3ObjSnkfDispatch(uint8_t *msg)
{
    extern uint8_t gLevelAlerted;
    extern int16_t gSneakFailObjID;
    extern void SNEAKFAILObjInit(uint8_t *info, int32_t value);
    extern void SF3ObjSnkfRaiseAlert(int32_t a);
    extern void SF3ObjSnkfHitObject(int32_t a, int32_t b);
    extern void SF3ObjSnkfFailSlot(int32_t a, int32_t b);
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    if (type == 0x10) {
        if (!(info[0x24] & 2))
            info[0x24] |= 2;
    } else if (type == 0x11) {
        if (info[0x24] & 2)
            info[0x24] &= ~2;
    } else if (type == 6) {
        if (info[0x24] & 2)
            SF3ObjSnkfFailSlot(*(int16_t *)(msg + 4), *(int16_t *)(msg + 0xC));
    } else if (type == 0xC) {
        if (info[0x24] & 2)
            SF3ObjSnkfHitObject(*(int16_t *)(msg + 0xC), *(int16_t *)(msg + 4));
    } else if (type == 0x12) {
        if (!gLevelAlerted && (info[0x24] & 2))
            SF3ObjSnkfRaiseAlert(0);
    } else if (type == 0x27) {
        **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        info[0x24] = **(int32_t **)(msg + 0xC) ^ 2;
        SysPostMessage(!(info[0x24] & 2) ? 0x10 : 0x11, 5, gSneakFailObjID, gSneakFailObjID, 0, 0, 0, 0);
    } else if (type == 2)
        SNEAKFAILObjInit(info, value);
}

/* SF3 unit: obj_snkf_fail_mission | SF3ObjSnkfFailMission */
#include "sf3/recovered.h"

void SF3ObjSnkfFailMission(void)
{
    extern int8_t InitGlobal_8011F5A0;
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed(InitGlobal_8011F5A0, -1, 0);
}

/* SF3 unit: obj_snkf_raise_alert | SF3ObjSnkfRaiseAlert */
#include "sf3/recovered.h"

void SF3ObjSnkfRaiseAlert(uint8_t delayed)
{
    extern int16_t gSneakFailObjID;
    extern uint8_t gLevelAlerted;
    extern int8_t InitGlobal_8011F5A0;
    extern void sf3_level_restart_fourth_call_view(int32_t flag);
    extern void npcSetLevelAlert(void);
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    register uint8_t *base __asm__("$23");
    int32_t sound = *(int16_t *)(gameObjectsInfo + gSneakFailObjID * 76 + 0x4A);
    gLevelAlerted = 1;
    ObjectStartAmbientSoundCheck(0x50, sound, 0, 0, 0);
    sf3_level_restart_fourth_call_view(1);
    npcSetLevelAlert();
    if (InitGlobal_8011F5A0 != -1) {
        register uint32_t ticks __asm__("$5") = 3;
        if (!delayed) {
            LevelMissionFailed(InitGlobal_8011F5A0, -1, 0);
        } else {
            register uint8_t *callback __asm__("$4") = base;
            __asm__ ("" : "=r"(callback) : "0"(callback));
            SysExeTickQueueTimer(callback + 0x1C4, ticks, 0);
        }
    }
}

/* SF3 unit: obj_snkf_hit_object | SF3ObjSnkfHitObject */
#include "sf3/recovered.h"

void SF3ObjSnkfHitObject(int16_t id, int16_t source)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gLevelAlerted;
    register uint8_t *base __asm__("$23");
    extern int32_t D_8012A64C;
    extern void InterfaceMessage(int32_t window, char *text, int32_t flag);
    extern void SF3ObjSnkfRaiseAlert(uint8_t delayed);
    uint8_t *gobj;
    int32_t kind;
    gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    kind = gameObjectsInfo[id * 76 + 0x2A];
    if (source == *(int16_t *)(gPlayerInfo + 2)
        || (gMultiPlayerFlag && source == *(int16_t *)(sf_gPlayer2Info + 2))) {
        if ((uint32_t)(kind - 0x7B) < 2 || gobj[0x26] == 7 || gobj[0x26] == 0x11 || kind == 0x27) {
            if (!gLevelAlerted) {
                register char *text __asm__("$5");
                register int32_t window __asm__("$4") = D_8012A64C;
                register uint8_t *start __asm__("$5");
                __asm__ ("" : "=r"(window) : "0"(window));
                start = base;
                __asm__ ("" : "=r"(start) : "0"(start));
                text = (char *)(start + 0x4B0);
                InterfaceMessage(window, text, 0);
                SF3ObjSnkfRaiseAlert(0);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)source | 0x160000, 0, 0, 0);
        }
    }
}

/* SF3 unit: obj_snkf_fail_slot | SF3ObjSnkfFailSlot */
#include "sf3/recovered.h"

void SF3ObjSnkfFailSlot(int32_t id, int16_t slot)
{
    extern uint32_t D_8012F634[];
    extern uint8_t gLevelAlerted;
    extern void SF3ObjSnkfRaiseAlert(uint8_t delayed);
    if (!((D_8012F634[slot * 9] >> 6) & 1)) {
        if (!gLevelAlerted)
            SF3ObjSnkfRaiseAlert(1);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)id | 0x160000, 0, 0, 0);
    }
}

