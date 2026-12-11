#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uint32_t flags;
} ParaModel;

typedef struct {
    uint8_t reserved;
    uint8_t controls;
    int16_t id;
    uint32_t flags;
    ParaModel *model;
    uint8_t *motion;
} ParaObject;

extern void SF3ObjParaUpdateMode(uint8_t *, uint32_t);
extern int MovementGobjInit(uint8_t *, void *, void *, void *, uint8_t);
extern int32_t PhysicsGobjBasicInit(ParaObject *, uint32_t, uint32_t);
extern uint32_t EGSListAdd(uint32_t *, uint32_t);
extern uint32_t gCounterCallbackList;

void SF3ObjParaResetMotion(ParaObject *object)
{
    register ParaObject *para __asm__("$16") = object;
    uint32_t flags;

    __asm__ ("" : "=r"(para) : "0"(para));
    para->controls &= 0x7F;
    SF3ObjParaUpdateMode((uint8_t *)object, 0);
    flags = para->model->flags;
    para->motion = 0;
    para->flags = flags;
    MovementGobjInit((uint8_t *)para, 0, 0, 0, 0);
    PhysicsGobjBasicInit(para, 4096, 1);
    para->motion[0x102] = 0;
    EGSListAdd(&gCounterCallbackList, (uint32_t)(uintptr_t)para);
}
