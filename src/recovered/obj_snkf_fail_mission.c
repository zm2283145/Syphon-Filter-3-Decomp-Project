#include "sf3/recovered.h"

void SF3ObjSnkfFailMission(void)
{
    extern int8_t InitGlobal_8011F5A0;
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed(InitGlobal_8011F5A0, -1, 0);
}
