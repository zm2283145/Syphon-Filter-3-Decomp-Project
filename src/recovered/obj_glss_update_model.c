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
    GlassObject *object = glass;
    const GlassDamage *damage;
    int state;
    int maximum, two_thirds, one_third, current;
    unsigned flags;

    damage = object->damage;
    maximum = damage->maximum;
    two_thirds = (2 * maximum) / 3;
    one_third = maximum / 3;
    current = damage->current;

    if (current < one_third)
        state = 2;
    else
        state = current < two_thirds;
    flags = object->flags & 0xF00;
    if (state != (int)(flags >> 8))
        ObjectMultiStateSetModel(object, state);
}
