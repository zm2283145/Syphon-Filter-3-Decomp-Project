#include <stdint.h>
/* Adapted from SF2 src/recovered/sf2_irmode_cb.c: SF3 player records are 0x594 bytes with the interface word at +0xf0. Names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void IRModeCB(int on)
{
    extern struct { char *gobj; char pad[0xec]; uint32_t interface; char pad2[0x4a0]; } gPlayerInfo[];
    extern void PlayerCleanupBeforeNastiness(char *);
    extern void ObjectNightVisionSetState(int);
    extern void InterfaceIRView(uint32_t, int);
    uint32_t interface = gPlayerInfo[0].interface;
    InterfaceForceOff(interface, 1);
    InterfaceSetMode(interface, 1);
    PlayerCleanupBeforeNastiness(gPlayerInfo[0].gobj);
    if (on) {
        ObjectNightVisionSetState(1);
        InterfaceIRView(interface, 3);
    } else {
        ObjectNightVisionSetState(0);
        InterfaceIRView(interface, 0);
    }
}
