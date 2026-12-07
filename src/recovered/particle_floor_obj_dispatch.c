#include "sf3/recovered.h"

/* ParticleFloorObjDispatch 0x800799A8 (324 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9), following VIRTUALObjDispatch. Handles messages 16/17 (sets/clears the
 * particle floor height from the object), 39, 40 and 2, then forwards to the object handler. Keys:
 * built with -G8; gameObjectsInfo is an unsized array alias so retail's lui addressing is kept. */
typedef struct {
    uint16_t type;
    uint16_t pad2;
    int32_t sender;
    int32_t id;
    int32_t data;
    uint8_t *gobj;
} PfoMsg;

extern int32_t gParticleFloorY;
extern uint8_t *objectsInfo[] __asm__("gameObjectsInfo");
extern void func_80168288(uint8_t *info, int32_t id, int32_t cls);

void ParticleFloorObjDispatch(PfoMsg *msg)
{
    uint8_t *base = objectsInfo[0];
    int16_t sid = msg->id;
    uint8_t *info = base + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = base[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (!(info[36] & 4)) {
            gParticleFloorY = *(int32_t *)(msg->gobj + 8) - (*(int32_t *)(msg->gobj + 56) >> 1);
            info[36] |= 4;
        }
    } else if (msg->type == 17) {
        if (info[36] & 4) {
            gParticleFloorY = 0x80000001;
            info[36] &= ~4;
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        int32_t v = *(int32_t *)msg->data;

        info[36] = v;
        if (v & 4)
            info[36] = v & ~4;
    } else if (msg->type == 2) {
        func_80168288(obj, id, cls);
    }
}
