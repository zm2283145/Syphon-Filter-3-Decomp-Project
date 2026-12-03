#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/level_object_callback.c, SF2 retail 0x800AC6A4); names from the SF2 SYPHON.MAP. */

extern uint32_t sf_use_object_interaction_callback_word;

uint32_t UseSetLevSpecObjCallback(uint32_t callback_word)
{
    uint32_t previous = sf_use_object_interaction_callback_word;
    sf_use_object_interaction_callback_word = callback_word;
    return previous;
}
