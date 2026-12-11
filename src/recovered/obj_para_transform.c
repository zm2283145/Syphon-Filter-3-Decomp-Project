#include <stdint.h>

/* The native BNR dispatcher supplies the module base in S7. */
register const uint8_t *module __asm__("$23");

#include "sf3/recovered.h"

typedef struct {
    uint32_t v[3];
} ParaVector3;

typedef struct {
    ParaVector3 xyz;
    uint32_t pad;
} ParaVector;

typedef struct {
    uint8_t pad00[12];
    SfFrame *frame;
} ParaModel;

typedef struct ParaLink ParaLink;
typedef struct {
    uint8_t pad00[8];
    ParaModel *model;
    ParaLink *link;
} ParaObject;

struct ParaLink {
    uint8_t pad00[0x60];
    ParaVector output;
    uint8_t pad70[0x114];
    ParaObject *attached;
};

void SF3ObjParaTransform(ParaObject *object)
{
    ParaObject *attached = object->link->attached;
    register const uint8_t *cursor __asm__("$5");
    ParaVector vector;
    __asm__ volatile("" : : "r"(attached) : "memory");
    cursor = module;
    __asm__("" : "=r"(cursor) : "0"(cursor));
    cursor += 0x2aa8;
    __asm__("" : "=r"(cursor) : "0"(cursor));
    vector.xyz.v[0] = ((const ParaVector *)cursor)->xyz.v[0];
    vector.xyz.v[1] = ((const ParaVector *)cursor)->xyz.v[1];
    vector.xyz.v[2] = ((const ParaVector *)cursor)->xyz.v[2];
    __asm__ volatile("" : : : "memory");
    vector.pad = ((const volatile ParaVector *)cursor)->pad;
    __asm__ volatile("" : : "m"(vector));
    if (attached) {
        register uint32_t *position __asm__("$4") = vector.xyz.v;
        __asm__("" : : "r"(position));
        vector.xyz.v[2] = 0x226c0;
        vector.xyz.v[1] = -4096;
        EGSFrameTransformVector(position, attached->model->frame, 0, position);
        attached->link->output = vector;
    }
}
