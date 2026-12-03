#include "sf3/recovered.h"

// SYM menuIndex_8012E2C4=0x8012E2C4
// SYM menuChecks_80146AF8=0x80146AF8
// SYM menuText_8014F388=0x8014F388
// SYM menuYes_8014FBA0=0x8014FBA0
// SYM menuNo_8014FBA4=0x8014FBA4
typedef struct MenuCheck { int32_t unknown0; int32_t unknown4; int32_t enabled; int32_t (*check)(void); } MenuCheck;
extern int16_t menuIndex_8012E2C4;
extern MenuCheck menuChecks_80146AF8[];
extern void *menuText_8014F388;
extern int32_t menuYes_8014FBA0;
extern int32_t menuNo_8014FBA4;

void MenuFunction_06268(void)
{
    MenuCheck *check = &menuChecks_80146AF8[menuIndex_8012E2C4];
    int32_t ok;
    if (menuIndex_8012E2C4 < 19) {
        if (check->enabled) {
            if (check->check)
                ok = check->check();
            else
                ok = 1;
        } else {
            ok = 0;
        }
        if (ok) {
            menuText_8014F388 = &menuYes_8014FBA0;
            return;
        }
    }
    menuText_8014F388 = &menuNo_8014FBA4;
}
