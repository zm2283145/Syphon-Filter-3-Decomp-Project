#include <stdint.h>

extern uint8_t gNotKilledByMovingObject;
extern uint8_t playerOnFireFlag __asm__("D_801223DC");
extern void *gPlayerInfo;
extern void *gPlayer2Info;
extern void DamageGOBJDestroy(void *, void *, int16_t);

void SF3ObjVehDestroyContact(void *vehicle, void *target)
{
    if (gNotKilledByMovingObject) {
        if (target == gPlayerInfo || target == gPlayer2Info) {
            uint8_t on_fire = playerOnFireFlag;

            gNotKilledByMovingObject = 0;
            if (on_fire)
                playerOnFireFlag = 2;
        }
        DamageGOBJDestroy(target, vehicle, 18);
    }
}
