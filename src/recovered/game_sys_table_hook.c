#include "sf3/recovered.h"

extern uint8_t gameSysTable[];
extern SfAddress sf3_game_sys_table_slot;

void GameSysTableHook(void)
{
    sf3_game_sys_table_slot = (SfAddress)(uintptr_t)gameSysTable;
    __asm__ volatile ("" : : : "memory");
}
