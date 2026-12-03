#include "sf3/recovered.h"

void iSaveCreateContinue(void);

uint32_t SaveCreateContinue(void)
{
    EGSDisplayQueueInterrupt((SfAddress)iSaveCreateContinue, 2, 0xe0c00000);
    return 1;
}
