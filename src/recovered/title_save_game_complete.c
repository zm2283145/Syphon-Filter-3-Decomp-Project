#include "sf3/recovered.h"

extern int32_t titleVerifyFileBuffers(void);
extern void titlePopMode(void);
extern void titleSaveCheats(int32_t enabled);

void iSaveGameComplete(void)
{
    if (titleVerifyFileBuffers()) {
        titlePopMode();
        titleSaveCheats(1);
    }
}
