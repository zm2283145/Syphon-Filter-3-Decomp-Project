#include <stdint.h>

typedef struct {
    uint8_t reserved[8];
    uint8_t *detail;
    uint8_t reserved2[27];
    uint8_t flags;
} TargetObject;

extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
extern void EGSAnimShowDetailDef(uint8_t *);
extern void EGSDisplayRemoveDamage(uint8_t *);

void SF3ObjTgtRestoreDisplay(TargetObject *target)
{
    uint8_t *detail = target->detail;

    if (!(detail[10] & 8)) {
        target->flags |= 2;
        ObjectRemoveAndIgnoreBulletHoles((uint8_t *)target);
    } else {
        EGSAnimShowDetailDef(detail);
        EGSDisplayRemoveDamage((uint8_t *)target);
    }
}
