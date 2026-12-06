#include "sf3/recovered.h"

/* SF3 MAIN 0x800493B4 (792 bytes). VIRTUALObjDispatch: SF2 prototype SYPHON.MAP name. Virtual-object message
 * dispatcher: by message type (16/17/39/40/2) and the target's class byte (0x5B/0x1E/0x17) it marks the target
 * record (+36 bit 0x20), arms a linked object whose tick is current, teleports or re-cameras the player, or calls
 * the virtual-object hooks. Fresh C from the disassembly. Keys: both dispatch levels are if/else chains; the target
 * record is indexed directly (gameObjectsInfo[id * 76 + n]) so retail's idx+base add order is kept; the alias obj
 * (= info) is the record passed to func_80168288 and reproduces retail's register copy of the record pointer.
 * Field names are guesses. Whole function rebuilds byte-exact. */

typedef struct { int32_t vx, vy, vz, pad; } VirtPos;
typedef struct {
    uint16_t type;
    uint16_t pad2;
    int32_t sender;
    int32_t id;
    int32_t data;
} VirtMsg;

extern uint8_t *gPlayerInfo;
extern uint32_t gExeTick;
extern void ObjectIDGetPosition(int16_t id, VirtPos *out);
extern void JoystickSetCamtrollerModeFixedPosition(uint8_t *joy, int32_t mode, VirtPos *pos, int32_t a, int32_t b);
extern void JoystickCameraRequestGetBehind(uint8_t *joy);
extern void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t a, int32_t b);
extern uint8_t func_8002E24C(int32_t a);
extern void func_80168288(uint8_t *info);

void VIRTUALObjDispatch(VirtMsg *msg)
{
    int16_t sid = msg->id;
    uint8_t *info = gameObjectsInfo + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = gameObjectsInfo[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (cls == 0x5B) {
            if (!(info[36] & 0x20)) {
                int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
                uint8_t *g;

                info[36] |= 0x20;
                g = (uint8_t *)gGobjArray[link];
                if (g != 0 && g[38] == 12) {
                    int32_t ok = *(uint32_t *)(g + 4) >= gExeTick;

                    if (ok) {
                        info[36] &= 0xDF;
                        ObjectTeleportPlayer((uint8_t *)gGobjArray[msg->sender], id, -1, 0);
                    }
                }
            }
        } else if (cls == 0x1E) {
            int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
            uint8_t *joy = (uint8_t *)gGobjArray[msg->data];
            VirtPos pos;

            ObjectIDGetPosition(sid, &pos);
            JoystickSetCamtrollerModeFixedPosition(joy, 1, &pos, 0, 1);
            if (link != -1) {
                if (gameObjectsInfo[link * 76 + 42] == 0x5B) {
                    int32_t next = *(int32_t *)&gameObjectsInfo[link * 76 + 48];
                    uint8_t ok = 1;

                    if (next != -1) {
                        uint8_t *g = (uint8_t *)gGobjArray[next];

                        if (g[38] == 12)
                            ok = *(uint32_t *)(g + 4) >= gExeTick;
                    }
                    if (ok)
                        ObjectTeleportPlayer(joy, link, -1, 0);
                }
            }
        } else if (cls == 0x17) {
            if (!(info[36] & 0x20) && func_8002E24C(0))
                info[36] |= 0x20;
        }
    } else if (msg->type == 17) {
        if (cls == 0x1E) {
            uint8_t *player = gPlayerInfo;
            VirtPos pos;

            ObjectIDGetPosition(sid, &pos);
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 32) + 248) + 308) == 6)
                JoystickCameraRequestGetBehind(player);
            JoystickSetCamtrollerModeFixedPosition(player, 0, &pos, 0, 1);
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        info[36] = *(int32_t *)msg->data;
    } else if (msg->type == 2) {
        func_80168288(obj);
    }
}