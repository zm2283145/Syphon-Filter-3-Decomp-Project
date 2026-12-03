#include "sf3/recovered.h"

extern int32_t menuSelection_8014F1E8;
extern void MenuCallee_80148DBC(int32_t selection);

void iMenuSelectCurrent(void)
{
    MenuCallee_80148DBC(menuSelection_8014F1E8);
}
