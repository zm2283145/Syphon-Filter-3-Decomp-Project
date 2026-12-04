#include <stdint.h>

/* iInterfaceCountdownSetup is an authored name. Initialize the countdown
 * fields used by the HUD before refreshing the display. Field names are inferred. */
extern void iInterfaceCountdownUpdate(uint8_t *iface, uint8_t *countdown);

void iInterfaceCountdownSetup(uint8_t *iface, uint8_t *countdown, int16_t x, int16_t y, int32_t time)
{
    struct { int32_t x, y, time, active, phase; } *state = (void *)(countdown + 196);

    state->x = x * 20 + 1;
    state->y = y * 20;
    state->phase = 3;
    state->active = 1;
    state->time = time;
    iInterfaceCountdownUpdate(iface, countdown);
}

