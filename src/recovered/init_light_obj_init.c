/* SF3 retail BIN/INIT.OVL +0x7CE0..+0x7ED4: LIGHTObjInit (500 bytes); the assembler pads its .text to 512 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* LIGHTObjInit (SF2 twin): LIGHT object init (GOBJ type 4, path setup, boxes, blink setup). Renamed labels: D_8012C7D8->D_8012FB0C, func_8015BB50->func_80161B70. */
/* LIGHTObjInit: LIGHT object init: creates the GOBJ (type 4), flags the model master and animation, runs PathSetupEX, then per light type makes the maximum box and/or runs the blink setup (InitFunction_07D24) or marks the object, sets the target state, and makes the minimum box. */
void LIGHTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t pad00[8]; uint8_t f8; uint8_t f9; uint8_t fa; uint8_t fb; uint8_t pad0c[4]; struct Master { uint8_t pad00[0x28]; int32_t f28; } *master; uint8_t pad14[4]; int32_t f18; } *anim; uint8_t pad0c[4]; int32_t f10; uint8_t pad14[4]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; } *obj, int32_t type)
{
    extern uint8_t D_8012FB0C[];
    extern void func_80161B70(int16_t id, int32_t a);
    extern void PathSetupEX(struct Gobj *obj, int32_t a);
    extern void ObjectMakeMaximumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void ObjectMakeMinimumBox(struct Gobj *obj, int32_t x, int32_t y, int32_t z);
    extern void InitFunction_07D24(struct Gobj *obj);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    func_80161B70(obj->f2, 0);
    obj->f26 = 4;
    obj->f10 = 0;
    obj->anim->master->f28 |= 0x100000;
    obj->anim->f18 = 0;
    obj->anim->f9 = 0x17;
    obj->anim->fb |= 0x80;
    obj->f0 |= 0x12;
    obj->f0 &= 0x1E;
    obj->f1 &= 0x7F;
    PathSetupEX(obj, 0);
    obj->f24 &= 0x7F;
    if (type == 0x3F || type == 0x62 || type == 0x63 || type == 0x38 || type == 0x36 || type == 0x39) {
        obj->f24 |= 8;
        ObjectMakeMaximumBox(obj, 0x40, 0x40, 0x20);
        if (type == 0x38 || type == 0x39)
            InitFunction_07D24(obj);
    } else if (type == 0x37 || type == 0x80) {
        InitFunction_07D24(obj);
    } else if (type == 0x3B || type == 0x3C || type == 0x35) {
        obj->f24 |= 0x80;
    }
    if (type != 0x63 && type != 0x39 && type != 0x3E) {
        TargetInitGobj(obj, D_8012FB0C, 0);
    } else {
        obj->target->f8 = 0x7FFF;
        if (type == 0x3E) {
            obj->anim->f8 |= 8;
            obj->f0 &= 0xEF;
        }
    }
    ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x20);
}
