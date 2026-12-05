/* SWITCHObjInit and TGTObjInit: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x9208/+0x93C8,
 * 448 + 488 bytes; SF2 main 7e9def8) onto SF3 INIT +0x9148/+0x9308; bodies unchanged. They share one .text. */
#include "sf2/recovered.h"

/* SWITCHObjInit: January SYPHON.MAP name. Sets object type 0xD and the switch mode bits by kind, then registers switch
 * targets and the minimum collision box when a model exists. */
void SWITCHObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t *gameObjectsModelInfo;
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
#define HASMODEL(o) (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)((o) + 2) * 0x4C) * 0x14 + 4) != 0)
    if (HASMODEL(obj)) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
    }
    obj[0x26] = 0xD;
    obj[0] &= 0x5B;
    obj[1] &= 0xF8;
    if (type == 0x56 || type == 0x57 || type == 0x59) {
        obj[1] |= 2;
    } else {
        obj[1] |= 3;
    }
    obj[0] &= 0xEF;
    if (HASMODEL(obj)) {
        if (type == 0x5A) {
            TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
        } else {
            if (type == 0x55 || type == 0x58 || type == 0x59) {
                TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
            }
            obj[0x24] |= 0x80;
            *(int16_t *)(*(uint8_t **)(obj + 0x18) + 6) = *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
        }
        ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x10);
    }
#undef HASMODEL
}

/* TGTObjInit: January SYPHON.MAP name. Sets object type 3, registers the target, and applies per-kind movement,
 * physics, collision and display flags. */
void TGTObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
    obj[0x26] = 3;
    TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(obj + 0x10) = 0;
    obj[0] &= 0x37;
    ObjectMakeMinimumBox(obj, 0x10, 0x10, 0x10);
    PathSetupEX(obj, 0);
    if (type == 0x7B) {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7C) {
        MovementGobjInit(obj, 0, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0xAAA, 1);
        CollisionGobjBasicInit(obj, *(int32_t *)(*(uint8_t **)(obj + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x20 || type == 0x21) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x4A) == 1) {
            (*(uint8_t **)(obj + 8))[8] |= 8;
        } else {
            (*(uint8_t **)(obj + 8))[9] = 0x40;
        }
        obj[0x24] |= 0x80;
    } else if (type == 0x1F) {
        obj[0] &= 0xFD;
        obj[1] &= 0x80;
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7D) {
        obj[1] |= 0x80;
    } else if (type == 0x5D) {
        (*(uint8_t **)(obj + 8))[8] |= 8;
        obj[1] &= 0x80;
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
        }
    } else {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    }
}
