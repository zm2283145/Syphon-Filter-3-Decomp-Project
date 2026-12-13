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
