#include <stdint.h>

extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);

void SF3ObjVehClearPartDamage(uint8_t *part, void *arg)
{
    (void)arg;
    ObjectRemoveAndIgnoreBulletHoles(part);
}
