#include "sf3/recovered.h"

/* Adapted from SF2 src/recovered/sf2_player_confirm_orders.c: SF3 player
 * records are 0x594 bytes with the camera at +0xf8; gPlayerRadioFlag uses an
 * incomplete type (absolute addressing). Names from the SF2 SYPHON.MAP. */

void PlayerConfirmOrders(void)
{
    extern void SysStopXA(void);
    extern unsigned char gPlayerRadioFlag[];
    extern struct { short *gobj; char pad[0xf4]; char *camera; char pad2[0x498]; } gPlayerInfo[];
    char *camera;
    SysStopXA();
    if (gPlayerRadioFlag[0]) {
        camera = gPlayerInfo[0].camera;
        SysPostMessage(42, 4, gPlayerInfo[0].gobj[1], gPlayerInfo[0].gobj[1], 0, 0, 0, 0);
        if (*(int *)(camera + 0x134) == 17) {
            short *gobj = GameCameraGetPrimaryGobj(camera);
            SysPostMessage(43, 4, gobj[1], gobj[1], 0, 0, 0, 0);
        }
    }
}
