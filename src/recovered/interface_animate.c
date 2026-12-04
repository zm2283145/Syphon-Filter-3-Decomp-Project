#include "sf3/recovered.h"

/* InterfaceAnimate: SF2 SYPHON.MAP name by position and size (SF2 0x80055644, 460 bytes in both). With a null interface it
 * animates both gInterface records and returns whether any is still busy. Otherwise, while a mode change is pending (+108),
 * it runs every other mode's animate routine (table at 0x8010D178, modes 1..12: iAnimateRegular, iAnimateScope...) with
 * 0 and the current mode (+100) with 1 (modes 11/12 always, others only once both +80 and +84 are negative); when nothing
 * is busy the change completes (+104 = mode, queued interrupt +112 fired once). In multiplayer it also redraws the score
 * (iInterfaceAnimateMP with the higher +40 of the two interfaces), then updates the bars (+32). The table symbol name is
 * an address-derived placeholder. */
uint8_t InterfaceAnimate(uint8_t *iface)
{
    extern uint8_t *gInterface[2];
    extern int32_t (*sf_interface_animate_table_8010d178[13])(uint8_t *iface, int32_t current);
    extern uint8_t gMultiPlayerFlag;
    extern void iInterfaceAnimateMP(int32_t score);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t mode = *(int32_t *)(iface + 100);
    uint8_t busy = 0;
    int32_t i;

    if (iface == 0) {
        int32_t any = 0;
        for (i = 0; i < 2; i++) {
            if (gInterface[i] != 0)
                any |= InterfaceAnimate(gInterface[i]);
        }
        return any;
    }
    if (*(int32_t *)(iface + 108) != 0) {
        for (i = 1; i < 13; i++) {
            if (i != mode)
                busy |= sf_interface_animate_table_8010d178[i](iface, 0);
        }
        if (mode == 11 || mode == 12 || (*(int32_t *)(iface + 84) < 0 && *(int32_t *)(iface + 80) < 0)) {
            if (mode != 0)
                busy |= sf_interface_animate_table_8010d178[mode](iface, 1);
        } else {
            busy = 1;
        }
        if (!busy) {
            *(int32_t *)(iface + 108) = 0;
            *(int32_t *)(iface + 104) = mode;
            if (*(SfAddress *)(iface + 112) != 0) {
                EGSDisplayQueueInterrupt(*(SfAddress *)(iface + 112), 1, 0);
                *(SfAddress *)(iface + 112) = 0;
            }
        }
        if (gMultiPlayerFlag) {
            int32_t a = *(int32_t *)(gInterface[0] + 40);
            int32_t b = *(int32_t *)(gInterface[1] + 40);
            if (a < b)
                a = b;
            iInterfaceAnimateMP(a);
        }
    }
    if (*(int32_t *)(iface + 32) != 0)
        iInterfaceUpdateBars(iface);
    return busy;
}
