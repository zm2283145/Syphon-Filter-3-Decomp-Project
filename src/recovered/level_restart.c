#include "sf3/recovered.h"

void sf3_level_restart_first_call_view(void);
void sf3_level_restart_second_call_view(void);
void sf3_level_restart_fourth_call_view(uint32_t value);

void LevelDoRestart(void)
{
    sf3_level_restart_first_call_view();
    sf3_level_restart_second_call_view();
    InterfaceForceOff(0, 0);
    sf3_level_restart_fourth_call_view(0);
    SysHalt(3);
}
