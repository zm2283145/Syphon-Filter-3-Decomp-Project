#include "sf3/recovered.h"

uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                         const uint32_t *normal,
                                         uint32_t *output)
{
    uint32_t scaled[3];
    uint32_t dot;
    register uint32_t first __asm__("$16");
    register int32_t axis __asm__("$4");
    register uint32_t coefficient __asm__("$5");
    uint32_t component;
    uint32_t second, third;
    first = (uint32_t)EGSMathFIXMul((int32_t)vector[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)vector[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)vector[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    axis = (int32_t)normal[0];
    __asm__("" : "=r"(first) : "0"(first), "r"(axis));
    coefficient = first;
    __asm__ volatile ("" : "=r"(first), "=r"(coefficient)
                          : "0"(first), "1"(coefficient), "r"(axis));
    dot = coefficient;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)coefficient);
    axis = (int32_t)normal[1];
    __asm__ volatile ("" : "=m"(dot), "=r"(component)
                          : "m"(dot), "1"(component), "r"(axis));
    scaled[0] = component;
    component = (uint32_t)EGSMathFIXMul(axis, (int32_t)dot);
    __asm__ volatile ("" : "=m"(dot) : "m"(dot), "r"(component));
    scaled[1] = component;
    scaled[2] = (uint32_t)EGSMathFIXMul((int32_t)normal[2], (int32_t)dot);
    output[0] = vector[0] - scaled[0];
    output[1] = vector[1] - scaled[1];
    output[2] = vector[2] - scaled[2];
    return 0;
}
