#include "sf3/recovered.h"

extern int32_t titleMpCurrentItem[2];
extern void titleMpProgramController(int32_t player, int32_t mask);

void iModifyMpController(int32_t player, int32_t choice)
{
    if (titleMpCurrentItem[player] == 8) {
        if (choice == 1) {
            choice = 0x2000;
        } else {
            choice = 0x8000;
        }
        titleMpProgramController(player, choice);
    }
}
