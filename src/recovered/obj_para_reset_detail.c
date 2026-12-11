#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uint32_t flags;
} ParaModel;

typedef struct {
    uint32_t reserved;
    uint32_t flags;
    ParaModel *model;
} ParaObject;

extern void EGSAnimHideDetailDef(char *);
extern void SF3ObjParaUpdateMode(uint8_t *, uint32_t);

void SF3ObjParaResetDetail(ParaObject *object)
{
    register ParaObject *para __asm__("$16") = object;
    ParaModel *model;
    uint32_t flags;

    __asm__ ("" : "=r"(para) : "0"(para));
    model = para->model;
    flags = para->flags;
    model->flags = flags;
    EGSAnimHideDetailDef((char *)((volatile ParaObject *)para)->model);
    SF3ObjParaUpdateMode((uint8_t *)para, 0);
}
