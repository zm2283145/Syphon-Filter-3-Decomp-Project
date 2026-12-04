#include "sf3/recovered.h"

/* iInterfaceCountdownUpdate: SF2 SYPHON.MAP name (SF2 source sf2_i_interface_countdown_update.c, adapted: SF3 passes the
 * countdown record separately - SF2 iface+2948). When the countdown (+196) has run out (+200 >= +196) it fires the done
 * callback (+204) through the display interrupt queue and posts message 0x1B0000; otherwise it ticks the countdown down
 * (unless the interface mode +100 is one of 0,7..12) and redraws it. A newly created countdown string is placed. */
void iInterfaceCountdownUpdate(uint8_t *iface, uint8_t *cd)
{
    extern void iInterfaceCountdownDisplay(uint8_t *iface, uint8_t *cd);
    extern void iInterfaceCountdownPlace(uint8_t *iface, uint8_t *cd);
    int created = *(int32_t *)(cd + 192) != -1;

    if (*(uint32_t *)(cd + 200) >= *(uint32_t *)(cd + 196)) {
        if (*(SfAddress *)(cd + 204) != 0) {
            EGSDisplayQueueInterrupt(*(SfAddress *)(cd + 204), 1, 0);
            *(SfAddress *)(cd + 204) = 0;
        }
        *(int32_t *)(cd + 208) = 0;
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, 0x1B0000, 0, 0, 0);
    } else if (!((0x1F81 >> *(int32_t *)(iface + 100)) & 1)) {
        *(int32_t *)(cd + 196) = *(int32_t *)(cd + 196) - 1;
        iInterfaceCountdownDisplay(iface, cd);
    }
    if (!created && *(int32_t *)(cd + 192) != -1 && *(int32_t *)(iface + 40) >= 0)
        iInterfaceCountdownPlace(iface, cd);
}