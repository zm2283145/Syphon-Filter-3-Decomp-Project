/* NPCSwitch: names from the SF2 prototype SYPHON.MAP (0x80078A38). */
#include <stdint.h>
#include <stddef.h>

extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern void MovementGobjSetOrientationXZ(uint8_t *gobj, uint8_t *dir, int flags);
extern void CASRequestAction(short id, int action);
extern void SysPostMessage(int msg, int kind, short from, int to, int a, int b, int c, int d);

void NPCSwitch(uint8_t *gobj)
{
    int target = *(int32_t *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 48);
    uint8_t *other = gGobjArray[target];

    if (other != NULL && !(other[1] & 0x80)) {
        MovementGobjSetOrientationXZ(gobj, *(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 16, 0);
        CASRequestAction(*(short *)(gobj + 2), 47);
        SysPostMessage(18, 3, *(short *)(gobj + 2), target, 0, 0, 0, 0);
    }
}

