#include "sf3/recovered.h"

uint32_t ssDATAIsEqual(uint16_t value)
{
    return sf3_script_data_word == value;
}

uint32_t ssTHISIsEqual(uint16_t value)
{
    return sf3_script_this_word == value;
}
