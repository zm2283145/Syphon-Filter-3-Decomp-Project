#include "sf3/recovered.h"

/* The linker label names the first byte of the observed halfword. */
extern uint8_t sf3_callback_halfword_start;

uint32_t CheckCallback(void)
{
    return *(uint16_t *)&sf3_callback_halfword_start;
}
