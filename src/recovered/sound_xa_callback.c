#include "sf3/recovered.h"

extern uint32_t sf3_xa_callback_word;
extern uint32_t sf3_xa_callback_argument_word;
extern uint32_t sf3_xa_callback_context_word;

void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context)
{
    sf3_xa_callback_word = callback;
    sf3_xa_callback_argument_word = argument;
    sf3_xa_callback_context_word = context;
}
