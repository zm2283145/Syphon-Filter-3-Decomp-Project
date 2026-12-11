#include <stdint.h>
#include "sf3/scratchpad.h"

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} LightAnim;

typedef struct {
    uint8_t reserved[8];
    int16_t health;
} LightState;

typedef struct {
    uint8_t flags;
    uint8_t controls;
    int16_t id;
    uint8_t reserved1[4];
    LightAnim *anim;
    uint8_t reserved2[12];
    LightState *state;
} LightObject;

extern uint8_t *gameObjectsInfo;
extern void ObjectSetLightState(uint8_t *, int32_t);
extern void EGSAnimShowDetailDef(char *);
extern void EGSAnimHideDetailDef(char *);
extern void SF3ObjLitUpdateFlare(const uint8_t *, uint32_t, int32_t, uint32_t);
extern void SF3ObjLitUpdateLinked(const LightObject *, int32_t);

void SF3ObjLitCycle(LightObject *object, uint32_t model, int32_t kind)
{
    register uint32_t flags __asm__("$3") = object->flags;
    register uint32_t controls __asm__("$2");
    register uint32_t remaining __asm__("$3");
    register int32_t id __asm__("$3");
    register LightAnim *anim __asm__("$4");

    if (!(flags & 0x40))
        return;
    __asm__ ("" : "=r"(flags) : "0"(flags));
    controls = flags & 1;
    __asm__ ("" : "=r"(controls) : "0"(controls));
    if (!controls || object->state->health <= 0)
        return;
    controls = object->controls;
    remaining = (controls & 0x7F) - 1;
    controls &= 0x80;
    __asm__ ("" : "=r"(controls), "=r"(remaining) : "0"(controls), "1"(remaining));
    controls |= remaining & 0x7F;
    object->controls = controls;
    __asm__ ("" : "=r"(controls) : "0"(controls), "m"(object->controls));
    if (controls & 0x7F)
        return;

    ObjectSetLightState((uint8_t *)object, ((object->flags >> 1) ^ 1) & 1);
    controls = object->flags;
    id = object->id;
    anim = object->anim;
    __asm__ ("" : "=r"(controls), "=r"(id), "=r"(anim) : "0"(controls), "1"(id), "2"(anim));
    object->flags = controls | 0x10;
    __asm__ ("" : "=r"(id) : "0"(id), "m"(object->flags));
    object->controls = (object->controls & 0x80) | (gameObjectsInfo[76 * id + 0x4A] & 0x7F);
    if (anim->flags & 8) {
        if (!(object->flags & 2))
            EGSAnimShowDetailDef((char *)anim);
        else
            EGSAnimHideDetailDef((char *)anim);
    }

    SF_SCRATCHPAD_CALL(SF3ObjLitUpdateFlare((const uint8_t *)object, model, kind,
                                          (object->flags >> 1) & 1));
    if (kind == 128)
        SF3ObjLitUpdateLinked(object, object->flags & 2);
}
