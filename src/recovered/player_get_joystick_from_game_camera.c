/* PlayerGetJoystickFromGameCamera: name from the SF2 prototype SYPHON.MAP. PlayerResetWeaponMode (next routine,
 * no SF2 counterpart) is a GUESSED name. PlayerInfo layout is a guess (SF3 record is 1428 bytes). */
#include <stdint.h>
typedef struct { uint8_t *gobj; uint8_t pad4[240]; int32_t joystick; void *camera; uint8_t pad252[1176]; } PlayerInfo;
extern PlayerInfo gPlayerInfo[];
extern uint8_t gMultiPlayerFlag;
extern void SysSoundQueueXA(int xa, int arg);
extern void CASRequestAction(int id, int action);
extern void sf3_pause_object_mode(uint8_t *gobj, int on);
extern void StringContactMeiXingMsg(void);

int PlayerGetJoystickFromGameCamera(void *camera)
{
    int i;
    for (i = 0; i < 2; i++) {
        if (gPlayerInfo[i].camera == camera)
            return gPlayerInfo[i].joystick;
    }
    return 0;
}

void PlayerResetWeaponMode(void)
{
    if (!gMultiPlayerFlag) {
        sf3_pause_object_mode(gPlayerInfo[0].gobj, 0);
    }
}

