#include "sf3/recovered.h"

extern uint32_t sf3_registered_level_word;

void EGSDisplayRegisterLevel(uint32_t value)
{
    sf3_registered_level_word = value;
}
