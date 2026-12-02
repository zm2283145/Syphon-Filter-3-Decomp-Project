#include "sf3/recovered.h"

extern int32_t menuQuerySaved;
extern uint32_t menuQueryMode;
extern SfAddress menuQueryCallback;
extern void menuQueryPrepare(void);

void Menu_iExecuteQuery(void)
{
    int32_t saved;
    uint32_t mode;
    saved = menuQuerySaved;
    menuQueryPrepare();
    mode = menuQueryMode;
    if (mode < 2) {
        goto low_mode;
    }
    if (mode == 2) {
        goto saved_mode;
    }
    return;
low_mode:
    {
        SfAddress callback = menuQueryCallback;
        if (!callback) {
            return;
        }
        ((void (*)(int32_t))(uintptr_t)callback)(1);
        return;
    }
saved_mode:
    ((void (*)(int32_t))(uintptr_t)menuQueryCallback)(saved);
}
