#include <stdint.h>

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} VehicleObject;

extern uint8_t *gameObjectsInfo;
extern VehicleObject **gGobjArray;
extern void ObjectForceAnimDisplayState(VehicleObject *, int32_t);
extern void DamageGOBJDestroy(VehicleObject *, VehicleObject *, int16_t);

void SF3ObjVehDestroy(VehicleObject *object, int32_t attackerId)
{
    VehicleObject *attacker;
    int32_t id = object->id;
    int32_t recordOffset;
    int32_t kind;
    int32_t argument = attackerId;
    int32_t source;
    int32_t otherKind;

    recordOffset = id * 19;
    kind = gameObjectsInfo[recordOffset * 4 + 0x2A];
    source = argument;
    if (kind != 58) {
        otherKind = 36;
        if (kind != otherKind)
            goto lookup;
    }
    ObjectForceAnimDisplayState(object, 0);
lookup:
    if (source != -1) {
        int32_t offset = source * 4;
        VehicleObject **slot;
        slot = (VehicleObject **)((uint32_t)offset + (uintptr_t)gGobjArray);
        attacker = *slot;
    } else {
        attacker = 0;
    }
    DamageGOBJDestroy(object, attacker, 16);
}
