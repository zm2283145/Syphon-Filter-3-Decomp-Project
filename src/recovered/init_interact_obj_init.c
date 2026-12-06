/* SF3 retail BIN/INIT.OVL +0x7930..+0x7BB0: INTERACTObjInit (640 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* INTERACTObjInit (SF2 twin, size differs): INTERACT object init per interact type. */
void INTERACTObjInit(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Anim { uint8_t f0[8]; uint8_t f8; uint8_t f9; } *anim; uint8_t pad0c[0xc]; struct Target { uint8_t pad00[8]; int16_t f8; } *target; uint8_t pad1c[8]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; } *obj, int32_t type)
{
    struct GOI { int32_t def; uint8_t pad04[0x48]; };
    struct GMI { int32_t f0; uint8_t *name; uint8_t pad08[0xc]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int16_t D_80121D5C;
    extern int16_t D_80121D68;
    extern uint8_t D_8012FB0C[];
    extern void func_80161B70(int16_t id, int32_t a);
    extern void TargetInitGobj(struct Gobj *obj, uint8_t *info, int32_t a);

    if (*gGMI[gGOI[obj->f2].def].name != 0)
        func_80161B70(obj->f2, 0);
    obj->f26 = 0x12;
    obj->f1 = 0;
    obj->f0 &= 0xC3;
    if (type == 0xB) {
        obj->anim->f9 = 0x40;
        obj->f1 = 0x21;
        if (D_80121D5C == -1)
            D_80121D5C = obj->f2;
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f27 |= 2;
    } else if (type == 0x6B) {
        obj->anim->f9 = 0x40;
        obj->f0 = 0xFF;
        obj->f1 = 0x24;
        if (D_80121D68 == -1) {
            D_80121D68 = obj->f2;
            SysPostMessage(27, 3, obj->f2, obj->f2, 0, 0, 0, 0);
        }
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f27 |= 2;
    } else if (type == 0xC) {
        TargetInitGobj(obj, D_8012FB0C, 0);
        obj->f24 |= 0x80;
    } else if (type == 0x6B) {
        obj->f1 = 0x24;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x77) {
        obj->f1 = 0x22;
        obj->f0 |= 0x10;
        obj->target->f8 = 0x7FFF;
    } else if (type == 0x67) {
        obj->f1 = 0x19;
        obj->target->f8 = 0x7FFF;
    } else {
        if (*gGMI[gGOI[obj->f2].def].name != 0)
            obj->anim->f9 = 0x40;
        obj->target->f8 = 0x7FFF;
    }
}
