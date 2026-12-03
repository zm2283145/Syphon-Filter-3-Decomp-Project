#include "sf3/recovered.h"

extern uint8_t sf3_xa_frame_callback_entry[];

void SysXASetFrameCB(uint32_t argument)
{
    snd_SetXACallbackFunction((SfAddress)(uintptr_t)sf3_xa_frame_callback_entry,
                             argument, 0);
}
