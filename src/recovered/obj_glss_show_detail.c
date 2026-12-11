#include <stdint.h>

typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} GlassModel;

typedef struct {
    uint32_t reserved;
    uint32_t state;
    GlassModel *model;
    uint8_t padding[27];
    uint8_t flags;
} GlassObject;

extern void EGSAnimShowDetailDef(GlassModel *);

void SF3ObjGlssShowDetail(GlassObject *glass, int32_t message)
{
    if (message != 41) {
        GlassModel *model = glass->model;

        if (!(model->flags & 8))
            glass->flags |= 2;
        else
            EGSAnimShowDetailDef(model);
    } else {
        uint32_t state = glass->state & ~0xF00u;
        uint8_t flags = glass->flags;
        glass->state = state | 0x300u;
        glass->flags = flags | 2;
    }
}
