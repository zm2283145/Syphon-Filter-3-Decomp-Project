/* InterfaceCountdownGet: name by position from the SF2 prototype SYPHON.MAP; field names are guesses. */
#include <stdint.h>

int32_t InterfaceCountdownGet(uint8_t *iface, int32_t *minutes, int32_t *seconds)
{
    *minutes = *(int32_t *)(iface + 3148);
    *seconds = *(int32_t *)(iface + 3152);
    return *(int32_t *)(iface + 3160);
}

