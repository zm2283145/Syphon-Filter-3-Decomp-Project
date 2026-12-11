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
    register int32_t id __asm__("$3") = object->id;
    register int32_t recordOffset __asm__("$2");
    register int32_t kind __asm__("$3");
    register int32_t argument __asm__("$5") = attackerId;
    register int32_t source __asm__("$17");
    register int32_t otherKind __asm__("$2");

    recordOffset = id * 19;
    __asm__ ("" : "=r"(recordOffset) : "0"(recordOffset));
    kind = gameObjectsInfo[recordOffset * 4 + 0x2A];
    __asm__ volatile ("" : "=r"(kind), "=r"(argument) : "0"(kind), "1"(argument) : "memory");
    source = argument;
    if (kind != 58) {
        otherKind = 36;
        __asm__ ("" : "=r"(otherKind) : "0"(otherKind));
        if (kind != otherKind)
            goto lookup;
    }
    ObjectForceAnimDisplayState(object, 0);
lookup:
    if (source != -1) {
        register int32_t offset __asm__("$2") = source * 4;
        register VehicleObject **slot __asm__("$2");
        __asm__ ("" : "=r"(offset) : "0"(offset));
        slot = (VehicleObject **)((uint32_t)offset + (uintptr_t)gGobjArray);
        __asm__ ("" : "=r"(slot) : "0"(slot));
        attacker = *slot;
    } else {
        attacker = 0;
    }
    DamageGOBJDestroy(object, attacker, 16);
}
