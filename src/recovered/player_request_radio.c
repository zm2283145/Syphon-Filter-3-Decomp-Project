/* PlayerRequestRadio: name by position from the SF2 prototype SYPHON.MAP; PlayerInfo layout is a guess
 * (SF3 record is 1428 bytes). sf3_pause_object_mode is the existing SF3 guessed name of 0x80066E58. */
#include <stdint.h>
typedef struct { uint8_t *gobj; uint8_t pad4[240]; int32_t joystick; void *camera; uint8_t pad252[1176]; } PlayerInfo;
extern PlayerInfo gPlayerInfo[];
extern uint8_t gMultiPlayerFlag;
extern void SysSoundQueueXA(int xa, int arg);
extern void CASRequestAction(int id, int action);
extern void sf3_pause_object_mode(uint8_t *gobj, int on);
extern void StringContactMeiXingMsg(void);

void PlayerRequestRadio(int xa, int mode, int arg)
{
    uint8_t *gobj = gPlayerInfo[0].gobj;

    SysSoundQueueXA(xa, arg);
    if (mode == 1) {
        CASRequestAction(*(int16_t *)(gobj + 2), 98);
        sf3_pause_object_mode(gobj, 0);
    } else if (mode == 0) {
        CASRequestAction(*(int16_t *)(gobj + 2), 92);
        sf3_pause_object_mode(gobj, 0);
    } else {
        StringContactMeiXingMsg();
    }
}
