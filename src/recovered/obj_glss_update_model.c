#include <stdint.h>

typedef struct {
    uint8_t reserved[6];
    int16_t maximum;
    int16_t current;
} GlassDamage;

typedef struct {
    uint8_t reserved[4];
    uint32_t flags;
    uint8_t reserved2[16];
    const GlassDamage *damage;
} GlassObject;

extern void ObjectMultiStateSetModel(GlassObject *, int);

void SF3ObjGlssUpdateModel(GlassObject *glass)
{
    register GlassObject *object __asm__("$7") = glass;
    register const GlassDamage *damage __asm__("$6");
    register int state __asm__("$5");
    int maximum, two_thirds, one_third, current;
    unsigned flags;

    __asm__ ("" : "=r"(object) : "0"(object));
    damage = object->damage;
    __asm__ ("" : "=r"(damage) : "0"(damage));
    maximum = damage->maximum;
    two_thirds = (2 * maximum) / 3;
    one_third = maximum / 3;
    current = damage->current;

    if (current < one_third)
        state = 2;
    else
        state = current < two_thirds;
    __asm__ ("" : "=r"(state) : "0"(state));
    flags = object->flags & 0xF00;
    __asm__ ("" : "=r"(flags) : "0"(flags));
    if (state != (int)(flags >> 8))
        ObjectMultiStateSetModel(object, state);
}
