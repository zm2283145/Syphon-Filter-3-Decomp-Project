#include <stdint.h>

typedef struct {
    uint32_t v[4];
} ParaVector;

typedef struct {
    uint8_t pad00[0x124];
    int32_t field124;
    int32_t current;
    uint8_t pad12c[4];
    ParaVector position;
    int32_t minimum;
} ParaLink;

typedef struct {
    uint8_t pad00[12];
    ParaLink *link;
} ParaObject;

void SF3ObjParaCopyLinkVector(ParaObject *object, ParaVector *out)
{
    *out = object->link->position;
}

int32_t SF3ObjParaGetLinkField124(ParaObject *object)
{
    return object->link->field124;
}

int32_t SF3ObjParaMeetsLinkThreshold(ParaObject *object)
{
    ParaLink *link = object->link;
    return link->current >= link->minimum;
}
