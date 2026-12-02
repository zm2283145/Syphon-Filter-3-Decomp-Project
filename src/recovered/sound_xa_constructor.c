#include "sf3/recovered.h"

extern uint8_t sf3_xa_process_tick_entry[];
extern SfAddress sf3_xa_tick_handler_word;

void snd_XAFunctionsNeeded(void)
{
    sf3_xa_tick_handler_word = (SfAddress)(uintptr_t)sf3_xa_process_tick_entry;
}
